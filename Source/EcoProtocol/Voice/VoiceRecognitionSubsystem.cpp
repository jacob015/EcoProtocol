// Copyright Epic Games, Inc. All Rights Reserved.

#include "Voice/VoiceRecognitionSubsystem.h"

#include "EcoProtocol.h"
#include "Modules/ModuleManager.h"
#include "Stats/Stats.h"

void UVoiceRecognitionSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	Snapshot.NoiseFloorDb = CalibrationSettings.NoiseFloorDb;
}

void UVoiceRecognitionSubsystem::Deinitialize()
{
	StopMicrophoneCapture();
	Super::Deinitialize();
}

void UVoiceRecognitionSubsystem::Tick(float DeltaTime)
{
	FVoiceInputSnapshot SnapshotCopy;
	bool bShouldBroadcast = false;

	{
		FScopeLock Lock(&SnapshotCriticalSection);

		if (bIsCalibratingNoiseFloor)
		{
			CalibrationElapsedSeconds += DeltaTime;
			if (CalibrationElapsedSeconds >= CalibrationDurationSeconds)
			{
				CompleteCalibrationLocked();
			}
		}

		BroadcastAccumulator += DeltaTime;
		if (BroadcastAccumulator >= SnapshotBroadcastInterval)
		{
			BroadcastAccumulator = 0.0f;
			SnapshotCopy = Snapshot;
			bShouldBroadcast = true;
		}
	}

	if (bShouldBroadcast)
	{
		OnInputSnapshotUpdated.Broadcast(SnapshotCopy);
	}
}

ETickableTickType UVoiceRecognitionSubsystem::GetTickableTickType() const
{
	return ETickableTickType::Conditional;
}

TStatId UVoiceRecognitionSubsystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(UVoiceRecognitionSubsystem, STATGROUP_Tickables);
}

bool UVoiceRecognitionSubsystem::IsTickable() const
{
	return !IsTemplate();
}

bool UVoiceRecognitionSubsystem::RefreshInputDevices(TArray<FVoiceInputDeviceInfo>& OutDevices)
{
	OutDevices.Reset();

	if (!EnsureCaptureImplementationLoaded())
	{
		return false;
	}

	Audio::FAudioCapture DeviceCapture;
	TArray<Audio::FCaptureDeviceInfo> NativeDevices;
	const int32 DeviceCount = DeviceCapture.GetCaptureDevicesAvailable(NativeDevices);

	for (const Audio::FCaptureDeviceInfo& NativeDevice : NativeDevices)
	{
		FVoiceInputDeviceInfo DeviceInfo;
		DeviceInfo.DeviceName = NativeDevice.DeviceName;
		DeviceInfo.DeviceId = NativeDevice.DeviceId;
		DeviceInfo.InputChannels = NativeDevice.InputChannels;
		DeviceInfo.PreferredSampleRate = NativeDevice.PreferredSampleRate;
		DeviceInfo.bSupportsHardwareAEC = NativeDevice.bSupportsHardwareAEC;
		OutDevices.Add(DeviceInfo);
	}

	return DeviceCount > 0;
}

bool UVoiceRecognitionSubsystem::StartMicrophoneCapture(int32 DeviceIndex, int32 DesiredSampleRate, int32 DesiredInputChannels)
{
	if (!EnsureCaptureImplementationLoaded())
	{
		return false;
	}

	if (MicrophoneCapture.IsValid() && MicrophoneCapture->IsCapturing())
	{
		return true;
	}

	StopMicrophoneCapture();

	Audio::FAudioCaptureDeviceParams Params;
	Params.DeviceIndex = DeviceIndex;
	Params.SampleRate = DesiredSampleRate;
	Params.NumInputChannels = DesiredInputChannels;
	Params.PCMAudioEncoding = Audio::EPCMAudioEncoding::FLOATING_POINT_32;

	Audio::FOnAudioCaptureFunction OnCapture = [WeakThis = TWeakObjectPtr<UVoiceRecognitionSubsystem>(this)](
		const void* AudioData,
		int32 NumFrames,
		int32 NumChannels,
		int32 SampleRate,
		double StreamTime,
		bool bOverflow)
	{
		if (UVoiceRecognitionSubsystem* Subsystem = WeakThis.Get())
		{
			Subsystem->HandleAudioCapture(AudioData, NumFrames, NumChannels, SampleRate, StreamTime, bOverflow);
		}
	};

	if (!MicrophoneCapture->OpenAudioCaptureStream(Params, MoveTemp(OnCapture), 1024))
	{
		SetLastError(TEXT("Failed to open microphone capture stream."));
		return false;
	}

	Audio::FCaptureDeviceInfo ActiveDeviceInfo;
	MicrophoneCapture->GetCaptureDeviceInfo(ActiveDeviceInfo, DeviceIndex);

	if (!MicrophoneCapture->StartStream())
	{
		MicrophoneCapture->CloseStream();
		SetLastError(TEXT("Failed to start microphone capture stream."));
		return false;
	}

	{
		FScopeLock Lock(&SnapshotCriticalSection);
		Snapshot.bIsCapturing = true;
		Snapshot.ActiveDeviceName = ActiveDeviceInfo.DeviceName;
		Snapshot.SampleRate = ActiveDeviceInfo.PreferredSampleRate > 0 ? ActiveDeviceInfo.PreferredSampleRate : MicrophoneCapture->GetSampleRate();
		Snapshot.NumChannels = ActiveDeviceInfo.InputChannels;
		Snapshot.NoiseFloorDb = CalibrationSettings.NoiseFloorDb;
		Snapshot.LastError.Reset();
	}

	UE_LOG(LogEcoProtocol, Log, TEXT("Microphone capture started. Device='%s' SampleRate=%d Channels=%d"),
		*ActiveDeviceInfo.DeviceName,
		ActiveDeviceInfo.PreferredSampleRate,
		ActiveDeviceInfo.InputChannels);

	return true;
}

void UVoiceRecognitionSubsystem::StopMicrophoneCapture()
{
	if (MicrophoneCapture.IsValid())
	{
		if (MicrophoneCapture->IsCapturing())
		{
			MicrophoneCapture->StopStream();
		}

		if (MicrophoneCapture->IsStreamOpen())
		{
			MicrophoneCapture->CloseStream();
		}
	}

	FScopeLock Lock(&SnapshotCriticalSection);
	Snapshot.bIsCapturing = false;
	Snapshot.bIsCalibrating = false;
	bIsCalibratingNoiseFloor = false;
}

bool UVoiceRecognitionSubsystem::IsCapturingMicrophone() const
{
	FScopeLock Lock(&SnapshotCriticalSection);
	return Snapshot.bIsCapturing;
}

void UVoiceRecognitionSubsystem::BeginNoiseFloorCalibration(float DurationSeconds)
{
	FScopeLock Lock(&SnapshotCriticalSection);
	CalibrationDurationSeconds = FMath::Max(0.1f, DurationSeconds);
	CalibrationElapsedSeconds = 0.0f;
	CalibrationRmsSum = 0.0;
	CalibrationRmsSampleCount = 0;
	bIsCalibratingNoiseFloor = true;
	Snapshot.bIsCalibrating = true;
	Snapshot.LastError.Reset();
}

void UVoiceRecognitionSubsystem::ApplyManualNoiseFloor(float NoiseFloorDb)
{
	FScopeLock Lock(&SnapshotCriticalSection);
	CalibrationSettings.NoiseFloorDb = FMath::Clamp(NoiseFloorDb, -120.0f, 0.0f);
	Snapshot.NoiseFloorDb = CalibrationSettings.NoiseFloorDb;
	Snapshot.bIsCalibrating = false;
	bIsCalibratingNoiseFloor = false;
}

FVoiceInputSnapshot UVoiceRecognitionSubsystem::GetCurrentSnapshot() const
{
	FScopeLock Lock(&SnapshotCriticalSection);
	return Snapshot;
}

void UVoiceRecognitionSubsystem::SetKeywordDataAsset(UVoiceKeywordDataAsset* InKeywordDataAsset)
{
	KeywordDataAsset = InKeywordDataAsset;
}

void UVoiceRecognitionSubsystem::SetForbiddenWordDataAsset(UForbiddenWordDataAsset* InForbiddenWordDataAsset)
{
	ForbiddenWordDataAsset = InForbiddenWordDataAsset;
}

void UVoiceRecognitionSubsystem::SetVoiceCommandDataAsset(UVoiceCommandDataAsset* InVoiceCommandDataAsset)
{
	VoiceCommandDataAsset = InVoiceCommandDataAsset;
}

void UVoiceRecognitionSubsystem::SubmitRecognizedText(const FString& Transcript)
{
	const FString CleanTranscript = Transcript.TrimStartAndEnd();
	if (CleanTranscript.IsEmpty())
	{
		return;
	}

	{
		FScopeLock Lock(&SnapshotCriticalSection);
		Snapshot.LastTranscript = CleanTranscript;
	}

	OnTranscriptReceived.Broadcast(CleanTranscript);
	EvaluateTranscript(CleanTranscript);
}

bool UVoiceRecognitionSubsystem::EnsureCaptureImplementationLoaded()
{
#if PLATFORM_WINDOWS
	if (!FModuleManager::Get().IsModuleLoaded(TEXT("AudioCaptureWasapi")))
	{
		if (!FModuleManager::Get().LoadModule(TEXT("AudioCaptureWasapi")))
		{
			SetLastError(TEXT("Failed to load AudioCaptureWasapi module."));
			return false;
		}
	}
#endif

	if (!MicrophoneCapture.IsValid())
	{
		MicrophoneCapture = MakeUnique<Audio::FAudioCapture>();
	}

	return MicrophoneCapture.IsValid();
}

void UVoiceRecognitionSubsystem::HandleAudioCapture(const void* AudioData, int32 NumFrames, int32 NumChannels, int32 SampleRate, double StreamTime, bool bOverflow)
{
	if (!AudioData || NumFrames <= 0 || NumChannels <= 0)
	{
		return;
	}

	const int32 NumSamples = NumFrames * NumChannels;
	const float* Samples = static_cast<const float*>(AudioData);

	double SumSquares = 0.0;
	float Peak = 0.0f;

	for (int32 SampleIndex = 0; SampleIndex < NumSamples; ++SampleIndex)
	{
		const float AbsSample = FMath::Abs(Samples[SampleIndex]);
		SumSquares += static_cast<double>(Samples[SampleIndex]) * static_cast<double>(Samples[SampleIndex]);
		Peak = FMath::Max(Peak, AbsSample);
	}

	const float Rms = FMath::Sqrt(static_cast<float>(SumSquares / static_cast<double>(NumSamples)));
	const float VolumeDb = LinearToDb(Rms);

	FScopeLock Lock(&SnapshotCriticalSection);

	Snapshot.Rms = Rms;
	Snapshot.Peak = Peak;
	Snapshot.VolumeDb = VolumeDb;
	Snapshot.SampleRate = SampleRate;
	Snapshot.NumChannels = NumChannels;
	Snapshot.bHadCaptureOverflow = Snapshot.bHadCaptureOverflow || bOverflow;
	Snapshot.VolumeState = EvaluateVolumeState(VolumeDb, Peak);

	const float LoudThresholdDb = Snapshot.NoiseFloorDb + CalibrationSettings.LoudThresholdOffsetDb;
	Snapshot.NormalizedLoudness = FMath::Clamp((VolumeDb - Snapshot.NoiseFloorDb) / FMath::Max(1.0f, LoudThresholdDb - Snapshot.NoiseFloorDb), 0.0f, 1.0f);

	if (bIsCalibratingNoiseFloor)
	{
		CalibrationRmsSum += Rms;
		++CalibrationRmsSampleCount;
	}
}

void UVoiceRecognitionSubsystem::SetLastError(const FString& ErrorText)
{
	{
		FScopeLock Lock(&SnapshotCriticalSection);
		Snapshot.LastError = ErrorText;
	}

	UE_LOG(LogEcoProtocol, Warning, TEXT("%s"), *ErrorText);
}

void UVoiceRecognitionSubsystem::EvaluateTranscript(const FString& Transcript)
{
	if (KeywordDataAsset)
	{
		for (const FVoiceKeywordEntry& Entry : KeywordDataAsset->Keywords)
		{
			for (const FString& Keyword : Entry.Keywords)
			{
				if (DoesTextMatchPhrase(Transcript, Keyword, Entry.MatchMode, Entry.bCaseSensitive))
				{
					FVoiceKeywordMatch Match;
					Match.KeywordId = Entry.KeywordId;
					Match.MatchedText = Keyword;
					Match.EventTag = Entry.EventTag;
					Match.Transcript = Transcript;
					OnKeywordMatched.Broadcast(Match);
				}
			}
		}
	}

	if (VoiceCommandDataAsset)
	{
		for (const FVoiceCommandEntry& Entry : VoiceCommandDataAsset->Commands)
		{
			for (const FString& Phrase : Entry.AcceptedPhrases)
			{
				if (DoesTextMatchPhrase(Transcript, Phrase, Entry.MatchMode, Entry.bCaseSensitive))
				{
					FVoiceCommandMatch Match;
					Match.CommandId = Entry.CommandId;
					Match.MatchedPhrase = Phrase;
					Match.EventTag = Entry.EventTag;
					Match.Transcript = Transcript;
					OnCommandMatched.Broadcast(Match);
				}
			}
		}
	}

	if (ForbiddenWordDataAsset)
	{
		for (const FForbiddenWordEntry& Entry : ForbiddenWordDataAsset->ForbiddenWords)
		{
			for (const FString& Word : Entry.Words)
			{
				if (DoesTextMatchPhrase(Transcript, Word, Entry.MatchMode, Entry.bCaseSensitive))
				{
					OnForbiddenWordDetected.Broadcast(Entry);
					break;
				}
			}
		}
	}
}

void UVoiceRecognitionSubsystem::CompleteCalibrationLocked()
{
	if (CalibrationRmsSampleCount > 0)
	{
		const float AverageRms = static_cast<float>(CalibrationRmsSum / static_cast<double>(CalibrationRmsSampleCount));
		CalibrationSettings.NoiseFloorDb = LinearToDb(AverageRms);
		Snapshot.NoiseFloorDb = CalibrationSettings.NoiseFloorDb;
	}

	Snapshot.bIsCalibrating = false;
	bIsCalibratingNoiseFloor = false;
}

EVoiceVolumeState UVoiceRecognitionSubsystem::EvaluateVolumeState(float VolumeDb, float Peak) const
{
	if (Peak >= CalibrationSettings.ClippingPeak)
	{
		return EVoiceVolumeState::Clipped;
	}

	if (VolumeDb >= Snapshot.NoiseFloorDb + CalibrationSettings.LoudThresholdOffsetDb)
	{
		return EVoiceVolumeState::Loud;
	}

	if (VolumeDb >= Snapshot.NoiseFloorDb + CalibrationSettings.SpeechThresholdOffsetDb)
	{
		return EVoiceVolumeState::NormalSpeech;
	}

	return EVoiceVolumeState::Silent;
}

float UVoiceRecognitionSubsystem::LinearToDb(float LinearValue)
{
	return 20.0f * FMath::LogX(10.0f, FMath::Max(LinearValue, 0.000001f));
}

bool UVoiceRecognitionSubsystem::DoesTextMatchPhrase(const FString& Transcript, const FString& Phrase, EVoiceKeywordMatchMode MatchMode, bool bCaseSensitive)
{
	if (Phrase.IsEmpty())
	{
		return false;
	}

	const ESearchCase::Type SearchCase = bCaseSensitive ? ESearchCase::CaseSensitive : ESearchCase::IgnoreCase;

	if (MatchMode == EVoiceKeywordMatchMode::Exact)
	{
		return Transcript.TrimStartAndEnd().Equals(Phrase.TrimStartAndEnd(), SearchCase);
	}

	return Transcript.Contains(Phrase, SearchCase);
}
