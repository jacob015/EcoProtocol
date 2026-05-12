// Copyright Epic Games, Inc. All Rights Reserved.

#include "Voice/VoiceInputComponent.h"

#include "Engine/GameInstance.h"
#include "Voice/VoiceRecognitionSubsystem.h"

UVoiceInputComponent::UVoiceInputComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UVoiceInputComponent::BeginPlay()
{
	Super::BeginPlay();

	if (UVoiceRecognitionSubsystem* VoiceSubsystem = GetVoiceSubsystem())
	{
		VoiceSubsystem->OnInputSnapshotUpdated.AddDynamic(this, &UVoiceInputComponent::HandleInputSnapshotUpdated);

		if (bAutoStartCapture)
		{
			VoiceSubsystem->StartMicrophoneCapture();
		}

		if (bAutoCalibrateOnBeginPlay)
		{
			VoiceSubsystem->BeginNoiseFloorCalibration(AutoCalibrationSeconds);
		}
	}
}

void UVoiceInputComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UVoiceRecognitionSubsystem* VoiceSubsystem = GetVoiceSubsystem())
	{
		VoiceSubsystem->OnInputSnapshotUpdated.RemoveDynamic(this, &UVoiceInputComponent::HandleInputSnapshotUpdated);
	}

	Super::EndPlay(EndPlayReason);
}

bool UVoiceInputComponent::StartVoiceCapture()
{
	if (UVoiceRecognitionSubsystem* VoiceSubsystem = GetVoiceSubsystem())
	{
		return VoiceSubsystem->StartMicrophoneCapture();
	}

	return false;
}

void UVoiceInputComponent::StopVoiceCapture()
{
	if (UVoiceRecognitionSubsystem* VoiceSubsystem = GetVoiceSubsystem())
	{
		VoiceSubsystem->StopMicrophoneCapture();
	}
}

void UVoiceInputComponent::CalibrateNoiseFloor(float DurationSeconds)
{
	if (UVoiceRecognitionSubsystem* VoiceSubsystem = GetVoiceSubsystem())
	{
		VoiceSubsystem->BeginNoiseFloorCalibration(DurationSeconds);
	}
}

FVoiceInputSnapshot UVoiceInputComponent::GetCurrentVoiceSnapshot() const
{
	if (UVoiceRecognitionSubsystem* VoiceSubsystem = GetVoiceSubsystem())
	{
		return VoiceSubsystem->GetCurrentSnapshot();
	}

	return FVoiceInputSnapshot();
}

void UVoiceInputComponent::HandleInputSnapshotUpdated(const FVoiceInputSnapshot& Snapshot)
{
	if (Snapshot.VolumeState != LastVolumeState)
	{
		LastVolumeState = Snapshot.VolumeState;
		OnVolumeStateChanged.Broadcast(Snapshot.VolumeState, Snapshot);
	}

	if (Snapshot.VolumeState != EVoiceVolumeState::Loud && Snapshot.VolumeState != EVoiceVolumeState::Clipped)
	{
		return;
	}

	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	const float Now = World->GetTimeSeconds();
	if (Now - LastLoudNoiseEventTime < LoudNoiseEventMinInterval)
	{
		return;
	}

	LastLoudNoiseEventTime = Now;
	OnLoudNoiseEmitted.Broadcast(GetOwner() ? GetOwner()->GetActorLocation() : FVector::ZeroVector, Snapshot);
}

UVoiceRecognitionSubsystem* UVoiceInputComponent::GetVoiceSubsystem() const
{
	const UWorld* World = GetWorld();
	const UGameInstance* GameInstance = World ? World->GetGameInstance() : nullptr;
	return GameInstance ? GameInstance->GetSubsystem<UVoiceRecognitionSubsystem>() : nullptr;
}
