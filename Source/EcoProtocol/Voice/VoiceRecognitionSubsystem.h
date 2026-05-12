// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AudioCaptureCore.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Tickable.h"
#include "Voice/ForbiddenWordDataAsset.h"
#include "Voice/VoiceCommandDataAsset.h"
#include "Voice/VoiceKeywordDataAsset.h"
#include "Voice/VoiceTypes.h"
#include "VoiceRecognitionSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FVoiceInputSnapshotSignature, const FVoiceInputSnapshot&, Snapshot);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FVoiceTranscriptSignature, const FString&, Transcript);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FVoiceKeywordMatchSignature, const FVoiceKeywordMatch&, Match);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FVoiceCommandMatchSignature, const FVoiceCommandMatch&, Match);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FForbiddenWordDetectedSignature, const FForbiddenWordEntry&, ForbiddenWord);

UCLASS()
class UVoiceRecognitionSubsystem : public UGameInstanceSubsystem, public FTickableGameObject
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	virtual void Tick(float DeltaTime) override;
	virtual ETickableTickType GetTickableTickType() const override;
	virtual TStatId GetStatId() const override;
	virtual bool IsTickable() const override;

	UPROPERTY(BlueprintAssignable, Category = "Voice")
	FVoiceInputSnapshotSignature OnInputSnapshotUpdated;

	UPROPERTY(BlueprintAssignable, Category = "Voice")
	FVoiceTranscriptSignature OnTranscriptReceived;

	UPROPERTY(BlueprintAssignable, Category = "Voice")
	FVoiceKeywordMatchSignature OnKeywordMatched;

	UPROPERTY(BlueprintAssignable, Category = "Voice")
	FVoiceCommandMatchSignature OnCommandMatched;

	UPROPERTY(BlueprintAssignable, Category = "Voice")
	FForbiddenWordDetectedSignature OnForbiddenWordDetected;

	UFUNCTION(BlueprintCallable, Category = "Voice|Input")
	bool RefreshInputDevices(TArray<FVoiceInputDeviceInfo>& OutDevices);

	UFUNCTION(BlueprintCallable, Category = "Voice|Input")
	bool StartMicrophoneCapture(int32 DeviceIndex = -1, int32 DesiredSampleRate = -1, int32 DesiredInputChannels = -1);

	UFUNCTION(BlueprintCallable, Category = "Voice|Input")
	void StopMicrophoneCapture();

	UFUNCTION(BlueprintCallable, Category = "Voice|Input")
	bool IsCapturingMicrophone() const;

	UFUNCTION(BlueprintCallable, Category = "Voice|Input")
	void BeginNoiseFloorCalibration(float DurationSeconds = 2.0f);

	UFUNCTION(BlueprintCallable, Category = "Voice|Input")
	void ApplyManualNoiseFloor(float NoiseFloorDb);

	UFUNCTION(BlueprintCallable, Category = "Voice|Input")
	FVoiceInputSnapshot GetCurrentSnapshot() const;

	UFUNCTION(BlueprintCallable, Category = "Voice|Recognition")
	void SetKeywordDataAsset(UVoiceKeywordDataAsset* InKeywordDataAsset);

	UFUNCTION(BlueprintCallable, Category = "Voice|Recognition")
	void SetForbiddenWordDataAsset(UForbiddenWordDataAsset* InForbiddenWordDataAsset);

	UFUNCTION(BlueprintCallable, Category = "Voice|Recognition")
	void SetVoiceCommandDataAsset(UVoiceCommandDataAsset* InVoiceCommandDataAsset);

	UFUNCTION(BlueprintCallable, Category = "Voice|Recognition")
	void SubmitRecognizedText(const FString& Transcript);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Voice|Input")
	FVoiceCalibrationSettings CalibrationSettings;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Voice|Input", meta = (ClampMin = "0.02", ClampMax = "1.0"))
	float SnapshotBroadcastInterval = 0.1f;

private:
	bool EnsureCaptureImplementationLoaded();
	void HandleAudioCapture(const void* AudioData, int32 NumFrames, int32 NumChannels, int32 SampleRate, double StreamTime, bool bOverflow);
	void SetLastError(const FString& ErrorText);
	void EvaluateTranscript(const FString& Transcript);
	void CompleteCalibrationLocked();
	EVoiceVolumeState EvaluateVolumeState(float VolumeDb, float Peak) const;

	static float LinearToDb(float LinearValue);
	static bool DoesTextMatchPhrase(const FString& Transcript, const FString& Phrase, EVoiceKeywordMatchMode MatchMode, bool bCaseSensitive);

	TUniquePtr<Audio::FAudioCapture> MicrophoneCapture;

	UPROPERTY(Transient)
	TObjectPtr<UVoiceKeywordDataAsset> KeywordDataAsset;

	UPROPERTY(Transient)
	TObjectPtr<UForbiddenWordDataAsset> ForbiddenWordDataAsset;

	UPROPERTY(Transient)
	TObjectPtr<UVoiceCommandDataAsset> VoiceCommandDataAsset;

	mutable FCriticalSection SnapshotCriticalSection;
	FVoiceInputSnapshot Snapshot;

	bool bIsCalibratingNoiseFloor = false;
	float CalibrationElapsedSeconds = 0.0f;
	float CalibrationDurationSeconds = 0.0f;
	double CalibrationRmsSum = 0.0;
	int32 CalibrationRmsSampleCount = 0;
	float BroadcastAccumulator = 0.0f;
};
