// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Anomaly/AnomalyBase.h"
#include "Anomaly_SwapMesh.generated.h"

class UStaticMesh;
class UStaticMeshComponent;

/** An object is replaced by a different one (a different can, a different car). */
UCLASS(meta = (DisplayName = "Anomaly: Swap Mesh"))
class MYPROJECT_API AAnomaly_SwapMesh : public AAnomalyBase
{
	GENERATED_BODY()

public:
	/** Static mesh actors (or any actor with static mesh components). */
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Anomaly")
	TArray<TSoftObjectPtr<AActor>> Targets;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Anomaly")
	TObjectPtr<UStaticMesh> AnomalyMesh;

protected:
	virtual void NativeActivate() override;
	virtual void NativeDeactivate() override;

private:
	TMap<TWeakObjectPtr<UStaticMeshComponent>, TWeakObjectPtr<UStaticMesh>> Originals;
};
