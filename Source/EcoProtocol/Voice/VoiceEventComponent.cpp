// Copyright Epic Games, Inc. All Rights Reserved.

#include "Voice/VoiceEventComponent.h"

#include "Engine/GameInstance.h"
#include "Voice/VoiceRecognitionSubsystem.h"

UVoiceEventComponent::UVoiceEventComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UVoiceEventComponent::BeginPlay()
{
	Super::BeginPlay();

	if (UVoiceRecognitionSubsystem* VoiceSubsystem = GetVoiceSubsystem())
	{
		if (bRegisterDataAssetsOnBeginPlay)
		{
			if (KeywordDataAsset)
			{
				VoiceSubsystem->SetKeywordDataAsset(KeywordDataAsset);
			}

			if (ForbiddenWordDataAsset)
			{
				VoiceSubsystem->SetForbiddenWordDataAsset(ForbiddenWordDataAsset);
			}

			if (VoiceCommandDataAsset)
			{
				VoiceSubsystem->SetVoiceCommandDataAsset(VoiceCommandDataAsset);
			}
		}

		VoiceSubsystem->OnKeywordMatched.AddDynamic(this, &UVoiceEventComponent::HandleKeywordMatched);
		VoiceSubsystem->OnCommandMatched.AddDynamic(this, &UVoiceEventComponent::HandleCommandMatched);
		VoiceSubsystem->OnForbiddenWordDetected.AddDynamic(this, &UVoiceEventComponent::HandleForbiddenWordDetected);
	}
}

void UVoiceEventComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UVoiceRecognitionSubsystem* VoiceSubsystem = GetVoiceSubsystem())
	{
		VoiceSubsystem->OnKeywordMatched.RemoveDynamic(this, &UVoiceEventComponent::HandleKeywordMatched);
		VoiceSubsystem->OnCommandMatched.RemoveDynamic(this, &UVoiceEventComponent::HandleCommandMatched);
		VoiceSubsystem->OnForbiddenWordDetected.RemoveDynamic(this, &UVoiceEventComponent::HandleForbiddenWordDetected);
	}

	Super::EndPlay(EndPlayReason);
}

void UVoiceEventComponent::SubmitDebugTranscript(const FString& Transcript)
{
	if (UVoiceRecognitionSubsystem* VoiceSubsystem = GetVoiceSubsystem())
	{
		VoiceSubsystem->SubmitRecognizedText(Transcript);
	}
}

void UVoiceEventComponent::HandleKeywordMatched(const FVoiceKeywordMatch& Match)
{
	OnVoiceKeywordMatched(Match);
}

void UVoiceEventComponent::HandleCommandMatched(const FVoiceCommandMatch& Match)
{
	OnVoiceCommandMatched(Match);
}

void UVoiceEventComponent::HandleForbiddenWordDetected(const FForbiddenWordEntry& ForbiddenWord)
{
	OnForbiddenWordTriggered(ForbiddenWord);
}

UVoiceRecognitionSubsystem* UVoiceEventComponent::GetVoiceSubsystem() const
{
	const UWorld* World = GetWorld();
	const UGameInstance* GameInstance = World ? World->GetGameInstance() : nullptr;
	return GameInstance ? GameInstance->GetSubsystem<UVoiceRecognitionSubsystem>() : nullptr;
}
