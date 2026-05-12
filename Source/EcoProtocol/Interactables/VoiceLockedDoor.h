// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Voice/VoiceTypes.h"
#include "VoiceLockedDoor.generated.h"

class UStaticMeshComponent;
class UVoiceRecognitionSubsystem;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FVoiceLockedDoorSignature, AActor*, Door);

UCLASS()
class AVoiceLockedDoor : public AActor
{
	GENERATED_BODY()

public:
	AVoiceLockedDoor();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> DoorMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Voice Door")
	FString RequiredPhrase;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Voice Door")
	FName RequiredCommandId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Voice Door")
	bool bCaseSensitive = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Voice Door")
	FVector OpenOffset = FVector(0.0f, 0.0f, 240.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Voice Door", meta = (ClampMin = "0.01"))
	float OpenDuration = 1.0f;

	UPROPERTY(BlueprintAssignable, Category = "Voice Door")
	FVoiceLockedDoorSignature OnDoorOpened;

	UFUNCTION(BlueprintCallable, Category = "Voice Door")
	void OpenDoor();

	UFUNCTION(BlueprintCallable, Category = "Voice Door")
	bool IsOpen() const { return bIsOpen; }

private:
	UFUNCTION()
	void HandleTranscriptReceived(const FString& Transcript);

	UFUNCTION()
	void HandleCommandMatched(const FVoiceCommandMatch& Match);

	UVoiceRecognitionSubsystem* GetVoiceSubsystem() const;
	bool DoesTranscriptUnlockDoor(const FString& Transcript) const;

	FVector ClosedRelativeLocation = FVector::ZeroVector;
	float OpenAlpha = 0.0f;
	bool bIsOpen = false;
	bool bIsOpening = false;
};
