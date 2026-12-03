// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "AnomalyConfig.generated.h"

class UAnomalyDefinition;

/**
 * The list of every anomaly the game can roll (DA_AnomalyConfig), referenced from
 * BP_LoopGameMode > AnomalyConfig. The chance of a clean loop is the "None" entry's
 * weight divided by the total weight of entries that can actually be shown.
 */
UCLASS(BlueprintType)
class MYPROJECT_API UAnomalyConfig : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Anomaly")
	TArray<TObjectPtr<UAnomalyDefinition>> Definitions;
};
