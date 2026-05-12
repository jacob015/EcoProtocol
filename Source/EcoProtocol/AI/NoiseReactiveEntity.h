// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Voice/VoiceTypes.h"
#include "NoiseReactiveEntity.generated.h"

class UVoiceRecognitionSubsystem;

UENUM(BlueprintType)
enum class ENoiseReactiveEntityState : uint8
{
	Idle UMETA(DisplayName = "Idle"),
	Investigating UMETA(DisplayName = "Investigating"),
	Chasing UMETA(DisplayName = "Chasing"),
	Attacking UMETA(DisplayName = "Attacking")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FNoiseReactiveEntityStateSignature, ENoiseReactiveEntityState, NewState, FVector, LastHeardLocation);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FNoiseReactiveEntityPlayerCaughtSignature, AActor*, PlayerActor);

UCLASS()
class ANoiseReactiveEntity : public ACharacter
{
	GENERATED_BODY()

public:
	ANoiseReactiveEntity();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Noise Entity")
	float InvestigateDuration = 4.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Noise Entity")
	float ChaseDurationAfterSilence = 6.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Noise Entity")
	float AttackDistance = 120.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Noise Entity")
	float TurnSpeed = 6.0f;

	UPROPERTY(BlueprintAssignable, Category = "Noise Entity")
	FNoiseReactiveEntityStateSignature OnEntityStateChanged;

	UPROPERTY(BlueprintAssignable, Category = "Noise Entity")
	FNoiseReactiveEntityPlayerCaughtSignature OnPlayerCaught;

	UFUNCTION(BlueprintCallable, Category = "Noise Entity")
	ENoiseReactiveEntityState GetNoiseState() const { return NoiseState; }

private:
	UFUNCTION()
	void HandleVoiceInputSnapshot(const FVoiceInputSnapshot& Snapshot);

	UVoiceRecognitionSubsystem* GetVoiceSubsystem() const;
	void SetNoiseState(ENoiseReactiveEntityState NewState);
	void MoveTowardPlayer(float DeltaTime);

	ENoiseReactiveEntityState NoiseState = ENoiseReactiveEntityState::Idle;
	FVector LastHeardLocation = FVector::ZeroVector;
	float LastHeardTime = -1000.0f;
};
