// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Anomaly/AnomalyBase.h"
#include "Anomaly_SwapMaterial.generated.h"

class UMaterialInterface;
class UMeshComponent;

/** Wrong colour or texture: a sign, a car, a poster. */
UCLASS(meta = (DisplayName = "Anomaly: Swap Material"))
class MYPROJECT_API AAnomaly_SwapMaterial : public AAnomalyBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Anomaly")
	TArray<TSoftObjectPtr<AActor>> Targets;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Anomaly")
	TObjectPtr<UMaterialInterface> AnomalyMaterial;

	/** Material slot to replace on every mesh of the targets. -1 = all slots. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Anomaly", meta = (ClampMin = "-1"))
	int32 MaterialSlot = -1;

protected:
	virtual void NativeActivate() override;
	virtual void NativeDeactivate() override;

private:
	/** Per mesh: the material each slot showed before the swap. */
	TMap<TWeakObjectPtr<UMeshComponent>, TArray<TWeakObjectPtr<UMaterialInterface>>> Originals;
};
