// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "AnomalyDefinition.generated.h"

/**
 * One "thing that can be wrong", as a data asset (DA_Anomaly_*). The "no anomaly"
 * entry is a definition with bIsNullAnomaly = true.
 *
 * Adding an anomaly:
 *   1. Create a DA_Anomaly_* data asset of this class and set its Weight.
 *   2. Add it to DA_AnomalyConfig > Definitions.
 *   3. Place an anomaly actor in the level (one of the Anomaly_* C++ types, or a BP
 *      child of AnomalyBase) and set its Definition to the new asset.
 */
UCLASS(BlueprintType)
class MYPROJECT_API UAnomalyDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	/**
	 * Legacy name match. Prefer setting Definition on the actor instead; this is only
	 * used for actors that leave Definition empty (e.g. BP_Anomaly_MissingProp today).
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Anomaly")
	FName AnomalyId;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Anomaly")
	FText DisplayName;

	/** Higher = picked more often. 0 = never picked. 1 is the baseline. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Anomaly", meta = (ClampMin = "0.0"))
	float Weight = 1.0f;

	/** True for the "nothing is wrong" entry. No actor is activated when it is picked. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Anomaly")
	bool bIsNullAnomaly = false;
};
