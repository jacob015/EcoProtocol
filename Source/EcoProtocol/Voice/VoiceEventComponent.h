// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Voice/ForbiddenWordDataAsset.h"
#include "Voice/VoiceCommandDataAsset.h"
#include "Voice/VoiceKeywordDataAsset.h"
#include "VoiceEventComponent.generated.h"

class UVoiceRecognitionSubsystem;

UCLASS(ClassGroup = (Voice), meta = (BlueprintSpawnableComponent))
class UVoiceEventComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UVoiceEventComponent();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Voice")
	TObjectPtr<UVoiceKeywordDataAsset> KeywordDataAsset;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Voice")
	TObjectPtr<UForbiddenWordDataAsset> ForbiddenWordDataAsset;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Voice")
	TObjectPtr<UVoiceCommandDataAsset> VoiceCommandDataAsset;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Voice")
	bool bRegisterDataAssetsOnBeginPlay = true;

	UFUNCTION(BlueprintCallable, Category = "Voice")
	void SubmitDebugTranscript(const FString& Transcript);

protected:
	UFUNCTION(BlueprintImplementableEvent, Category = "Voice")
	void OnVoiceKeywordMatched(const FVoiceKeywordMatch& Match);

	UFUNCTION(BlueprintImplementableEvent, Category = "Voice")
	void OnVoiceCommandMatched(const FVoiceCommandMatch& Match);

	UFUNCTION(BlueprintImplementableEvent, Category = "Voice")
	void OnForbiddenWordTriggered(const FForbiddenWordEntry& ForbiddenWord);

private:
	UFUNCTION()
	void HandleKeywordMatched(const FVoiceKeywordMatch& Match);

	UFUNCTION()
	void HandleCommandMatched(const FVoiceCommandMatch& Match);

	UFUNCTION()
	void HandleForbiddenWordDetected(const FForbiddenWordEntry& ForbiddenWord);

	UVoiceRecognitionSubsystem* GetVoiceSubsystem() const;
};
