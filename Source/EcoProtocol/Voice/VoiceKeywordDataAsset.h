// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Voice/VoiceTypes.h"
#include "VoiceKeywordDataAsset.generated.h"

USTRUCT(BlueprintType)
struct FVoiceKeywordEntry
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Voice")
	FName KeywordId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Voice")
	TArray<FString> Keywords;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Voice")
	FName EventTag = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Voice")
	EVoiceKeywordMatchMode MatchMode = EVoiceKeywordMatchMode::Contains;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Voice")
	bool bCaseSensitive = false;
};

UCLASS(BlueprintType)
class UVoiceKeywordDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Voice")
	TArray<FVoiceKeywordEntry> Keywords;
};
