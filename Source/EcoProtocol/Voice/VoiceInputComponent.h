// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Voice/VoiceTypes.h"
#include "VoiceInputComponent.generated.h"

class UVoiceRecognitionSubsystem;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FVoiceLocalNoiseSignature, FVector, WorldLocation, const FVoiceInputSnapshot&, Snapshot);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FVoiceVolumeStateChangedSignature, EVoiceVolumeState, NewState, const FVoiceInputSnapshot&, Snapshot);

UCLASS(ClassGroup = (Voice), meta = (BlueprintSpawnableComponent))
class UVoiceInputComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UVoiceInputComponent();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Voice")
	bool bAutoStartCapture = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Voice")
	bool bAutoCalibrateOnBeginPlay = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Voice", meta = (ClampMin = "0.1", ClampMax = "10.0"))
	float AutoCalibrationSeconds = 2.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Voice", meta = (ClampMin = "0.05", ClampMax = "10.0"))
	float LoudNoiseEventMinInterval = 0.5f;

	UPROPERTY(BlueprintAssignable, Category = "Voice")
	FVoiceLocalNoiseSignature OnLoudNoiseEmitted;

	UPROPERTY(BlueprintAssignable, Category = "Voice")
	FVoiceVolumeStateChangedSignature OnVolumeStateChanged;

	UFUNCTION(BlueprintCallable, Category = "Voice")
	bool StartVoiceCapture();

	UFUNCTION(BlueprintCallable, Category = "Voice")
	void StopVoiceCapture();

	UFUNCTION(BlueprintCallable, Category = "Voice")
	void CalibrateNoiseFloor(float DurationSeconds = 2.0f);

	UFUNCTION(BlueprintCallable, Category = "Voice")
	FVoiceInputSnapshot GetCurrentVoiceSnapshot() const;

private:
	UFUNCTION()
	void HandleInputSnapshotUpdated(const FVoiceInputSnapshot& Snapshot);

	UVoiceRecognitionSubsystem* GetVoiceSubsystem() const;

	EVoiceVolumeState LastVolumeState = EVoiceVolumeState::Silent;
	float LastLoudNoiseEventTime = -1000.0f;
};
