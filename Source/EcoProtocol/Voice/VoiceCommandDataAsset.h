// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Voice/VoiceTypes.h"
#include "VoiceCommandDataAsset.generated.h"

USTRUCT(BlueprintType)
struct FVoiceCommandEntry
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Voice")
	FName CommandId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Voice")
	TArray<FString> AcceptedPhrases;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Voice")
	FName EventTag = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Voice")
	EVoiceKeywordMatchMode MatchMode = EVoiceKeywordMatchMode::Contains;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Voice")
	bool bCaseSensitive = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Voice")
	int32 MaxFailedAttempts = 3;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Voice")
	bool bTriggerForbiddenEventOnFailure = false;
};

UCLASS(BlueprintType)
class UVoiceCommandDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Voice")
	TArray<FVoiceCommandEntry> Commands;
};
