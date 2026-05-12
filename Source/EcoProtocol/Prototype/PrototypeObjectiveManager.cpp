// Copyright Epic Games, Inc. All Rights Reserved.

#include "Prototype/PrototypeObjectiveManager.h"

APrototypeObjectiveManager::APrototypeObjectiveManager()
{
	PrimaryActorTick.bCanEverTick = false;
}

void APrototypeObjectiveManager::MarkArtifactCollected(AActor* InstigatorActor)
{
	if (bPrototypeCompleted || bPrototypeFailed)
	{
		return;
	}

	bArtifactCollected = true;
}

bool APrototypeObjectiveManager::TryCompleteExtraction(AActor* InstigatorActor)
{
	if (bPrototypeCompleted || bPrototypeFailed || !bArtifactCollected)
	{
		return false;
	}

	bPrototypeCompleted = true;
	OnPrototypeSucceeded.Broadcast(InstigatorActor);
	return true;
}

void APrototypeObjectiveManager::FailPrototype(AActor* InstigatorActor)
{
	if (bPrototypeCompleted || bPrototypeFailed)
	{
		return;
	}

	bPrototypeFailed = true;
	OnPrototypeFailed.Broadcast(InstigatorActor);
}

void APrototypeObjectiveManager::ResetPrototypeState()
{
	bArtifactCollected = false;
	bPrototypeCompleted = false;
	bPrototypeFailed = false;
}
