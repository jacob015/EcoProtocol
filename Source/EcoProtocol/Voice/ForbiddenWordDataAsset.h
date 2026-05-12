// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Voice/VoiceTypes.h"
#include "ForbiddenWordDataAsset.generated.h"

USTRUCT(BlueprintType)
struct FForbiddenWordEntry
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Voice")
	FName ForbiddenId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Voice")
	TArray<FString> Words;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Voice")
	FName EventTag = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Voice")
	FString ConsequenceDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Voice")
	EVoiceKeywordMatchMode MatchMode = EVoiceKeywordMatchMode::Contains;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Voice")
	bool bCaseSensitive = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Voice")
	bool bFailImmediately = false;
};

UCLASS(BlueprintType)
class UForbiddenWordDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Voice")
	TArray<FForbiddenWordEntry> ForbiddenWords;
};
