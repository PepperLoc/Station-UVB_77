// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Anomaly/AnomalyBase.h"
#include "Anomaly_MoveActors.generated.h"

/** A prop is in the wrong place or turned the wrong way. */
UCLASS(meta = (DisplayName = "Anomaly: Moved Actors"))
class MYPROJECT_API AAnomaly_MoveActors : public AAnomalyBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Anomaly")
	TArray<TSoftObjectPtr<AActor>> Targets;

	/** World-space offset added to each target. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Anomaly", meta = (Units = "cm"))
	FVector LocationOffset = FVector(0.f, 0.f, 0.f);

	/** Rotation added to each target. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Anomaly")
	FRotator RotationOffset = FRotator(0.f, 90.f, 0.f);

protected:
	virtual void NativeActivate() override;
	virtual void NativeDeactivate() override;

private:
	TMap<TWeakObjectPtr<AActor>, FTransform> Originals;
};
