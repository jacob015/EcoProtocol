// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PrototypeObjectiveManager.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPrototypeResultSignature, AActor*, InstigatorActor);

UCLASS()
class APrototypeObjectiveManager : public AActor
{
	GENERATED_BODY()

public:
	APrototypeObjectiveManager();

	UPROPERTY(BlueprintReadOnly, Category = "Prototype")
	bool bArtifactCollected = false;

	UPROPERTY(BlueprintReadOnly, Category = "Prototype")
	bool bPrototypeCompleted = false;

	UPROPERTY(BlueprintReadOnly, Category = "Prototype")
	bool bPrototypeFailed = false;

	UPROPERTY(BlueprintAssignable, Category = "Prototype")
	FPrototypeResultSignature OnPrototypeSucceeded;

	UPROPERTY(BlueprintAssignable, Category = "Prototype")
	FPrototypeResultSignature OnPrototypeFailed;

	UFUNCTION(BlueprintCallable, Category = "Prototype")
	void MarkArtifactCollected(AActor* InstigatorActor);

	UFUNCTION(BlueprintCallable, Category = "Prototype")
	bool TryCompleteExtraction(AActor* InstigatorActor);

	UFUNCTION(BlueprintCallable, Category = "Prototype")
	void FailPrototype(AActor* InstigatorActor);

	UFUNCTION(BlueprintCallable, Category = "Prototype")
	void ResetPrototypeState();
};
