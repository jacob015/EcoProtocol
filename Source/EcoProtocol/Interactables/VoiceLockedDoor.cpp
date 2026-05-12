// Copyright Epic Games, Inc. All Rights Reserved.

#include "Interactables/VoiceLockedDoor.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/GameInstance.h"
#include "Voice/VoiceRecognitionSubsystem.h"

AVoiceLockedDoor::AVoiceLockedDoor()
{
	PrimaryActorTick.bCanEverTick = true;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("Scene Root"));
	SetRootComponent(SceneRoot);

	DoorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Door Mesh"));
	DoorMesh->SetupAttachment(SceneRoot);
}

void AVoiceLockedDoor::BeginPlay()
{
	Super::BeginPlay();

	ClosedRelativeLocation = DoorMesh->GetRelativeLocation();

	if (UVoiceRecognitionSubsystem* VoiceSubsystem = GetVoiceSubsystem())
	{
		VoiceSubsystem->OnTranscriptReceived.AddDynamic(this, &AVoiceLockedDoor::HandleTranscriptReceived);
		VoiceSubsystem->OnCommandMatched.AddDynamic(this, &AVoiceLockedDoor::HandleCommandMatched);
	}
}

void AVoiceLockedDoor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UVoiceRecognitionSubsystem* VoiceSubsystem = GetVoiceSubsystem())
	{
		VoiceSubsystem->OnTranscriptReceived.RemoveDynamic(this, &AVoiceLockedDoor::HandleTranscriptReceived);
		VoiceSubsystem->OnCommandMatched.RemoveDynamic(this, &AVoiceLockedDoor::HandleCommandMatched);
	}

	Super::EndPlay(EndPlayReason);
}

void AVoiceLockedDoor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bIsOpening || !DoorMesh)
	{
		return;
	}

	OpenAlpha = FMath::Clamp(OpenAlpha + (DeltaTime / FMath::Max(0.01f, OpenDuration)), 0.0f, 1.0f);
	DoorMesh->SetRelativeLocation(FMath::Lerp(ClosedRelativeLocation, ClosedRelativeLocation + OpenOffset, OpenAlpha));

	if (OpenAlpha >= 1.0f)
	{
		bIsOpening = false;
	}
}

void AVoiceLockedDoor::OpenDoor()
{
	if (bIsOpen)
	{
		return;
	}

	bIsOpen = true;
	bIsOpening = true;
	OpenAlpha = 0.0f;
	OnDoorOpened.Broadcast(this);
}

void AVoiceLockedDoor::HandleTranscriptReceived(const FString& Transcript)
{
	if (!bIsOpen && DoesTranscriptUnlockDoor(Transcript))
	{
		OpenDoor();
	}
}

void AVoiceLockedDoor::HandleCommandMatched(const FVoiceCommandMatch& Match)
{
	if (!bIsOpen && RequiredCommandId != NAME_None && Match.CommandId == RequiredCommandId)
	{
		OpenDoor();
	}
}

UVoiceRecognitionSubsystem* AVoiceLockedDoor::GetVoiceSubsystem() const
{
	const UWorld* World = GetWorld();
	const UGameInstance* GameInstance = World ? World->GetGameInstance() : nullptr;
	return GameInstance ? GameInstance->GetSubsystem<UVoiceRecognitionSubsystem>() : nullptr;
}

bool AVoiceLockedDoor::DoesTranscriptUnlockDoor(const FString& Transcript) const
{
	if (RequiredPhrase.IsEmpty())
	{
		return false;
	}

	const ESearchCase::Type SearchCase = bCaseSensitive ? ESearchCase::CaseSensitive : ESearchCase::IgnoreCase;
	return Transcript.Contains(RequiredPhrase, SearchCase);
}
