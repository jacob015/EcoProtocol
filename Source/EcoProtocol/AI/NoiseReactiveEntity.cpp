// Copyright Epic Games, Inc. All Rights Reserved.

#include "AI/NoiseReactiveEntity.h"

#include "Engine/GameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "Voice/VoiceRecognitionSubsystem.h"

ANoiseReactiveEntity::ANoiseReactiveEntity()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ANoiseReactiveEntity::BeginPlay()
{
	Super::BeginPlay();

	if (UVoiceRecognitionSubsystem* VoiceSubsystem = GetVoiceSubsystem())
	{
		VoiceSubsystem->OnInputSnapshotUpdated.AddDynamic(this, &ANoiseReactiveEntity::HandleVoiceInputSnapshot);
	}
}

void ANoiseReactiveEntity::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UVoiceRecognitionSubsystem* VoiceSubsystem = GetVoiceSubsystem())
	{
		VoiceSubsystem->OnInputSnapshotUpdated.RemoveDynamic(this, &ANoiseReactiveEntity::HandleVoiceInputSnapshot);
	}

	Super::EndPlay(EndPlayReason);
}

void ANoiseReactiveEntity::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	const float TimeSinceNoise = World->GetTimeSeconds() - LastHeardTime;

	if (NoiseState == ENoiseReactiveEntityState::Chasing)
	{
		MoveTowardPlayer(DeltaTime);

		if (TimeSinceNoise > ChaseDurationAfterSilence)
		{
			SetNoiseState(ENoiseReactiveEntityState::Investigating);
		}
	}
	else if (NoiseState == ENoiseReactiveEntityState::Investigating && TimeSinceNoise > InvestigateDuration)
	{
		SetNoiseState(ENoiseReactiveEntityState::Idle);
	}
}

void ANoiseReactiveEntity::HandleVoiceInputSnapshot(const FVoiceInputSnapshot& Snapshot)
{
	if (Snapshot.VolumeState != EVoiceVolumeState::NormalSpeech && Snapshot.VolumeState != EVoiceVolumeState::Loud && Snapshot.VolumeState != EVoiceVolumeState::Clipped)
	{
		return;
	}

	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
	if (!PlayerPawn)
	{
		return;
	}

	LastHeardLocation = PlayerPawn->GetActorLocation();
	LastHeardTime = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.0f;

	if (Snapshot.VolumeState == EVoiceVolumeState::Loud || Snapshot.VolumeState == EVoiceVolumeState::Clipped)
	{
		SetNoiseState(ENoiseReactiveEntityState::Chasing);
	}
	else if (NoiseState == ENoiseReactiveEntityState::Idle)
	{
		SetNoiseState(ENoiseReactiveEntityState::Investigating);
	}
}

UVoiceRecognitionSubsystem* ANoiseReactiveEntity::GetVoiceSubsystem() const
{
	const UWorld* World = GetWorld();
	const UGameInstance* GameInstance = World ? World->GetGameInstance() : nullptr;
	return GameInstance ? GameInstance->GetSubsystem<UVoiceRecognitionSubsystem>() : nullptr;
}

void ANoiseReactiveEntity::SetNoiseState(ENoiseReactiveEntityState NewState)
{
	if (NoiseState == NewState)
	{
		return;
	}

	NoiseState = NewState;
	OnEntityStateChanged.Broadcast(NoiseState, LastHeardLocation);
}

void ANoiseReactiveEntity::MoveTowardPlayer(float DeltaTime)
{
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
	if (!PlayerPawn)
	{
		return;
	}

	const FVector ToPlayer = PlayerPawn->GetActorLocation() - GetActorLocation();
	const float DistanceToPlayer = ToPlayer.Size();

	if (DistanceToPlayer <= AttackDistance)
	{
		SetNoiseState(ENoiseReactiveEntityState::Attacking);
		OnPlayerCaught.Broadcast(PlayerPawn);
		return;
	}

	const FVector Direction = ToPlayer.GetSafeNormal();
	if (!Direction.IsNearlyZero())
	{
		const FRotator TargetRotation = Direction.Rotation();
		SetActorRotation(FMath::RInterpTo(GetActorRotation(), TargetRotation, DeltaTime, TurnSpeed));
		AddMovementInput(Direction, 1.0f);
	}
}
