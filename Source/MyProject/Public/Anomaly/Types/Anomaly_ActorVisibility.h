// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Anomaly/AnomalyBase.h"
#include "Anomaly_ActorVisibility.generated.h"

UENUM(BlueprintType)
enum class EAnomalyVisibilityMode : uint8
{
	/** Targets are normally there and disappear (missing prop). */
	HideWhenActive  UMETA(DisplayName = "Hide when active (something missing)"),
	/** Targets are normally hidden and appear (extra figure, new object). */
	ShowWhenActive  UMETA(DisplayName = "Show when active (something extra)")
};

/** Something is missing, or something is there that shouldn't be. */
UCLASS(meta = (DisplayName = "Anomaly: Missing or Extra Actors"))
class MYPROJECT_API AAnomaly_ActorVisibility : public AAnomalyBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Anomaly")
	TArray<TSoftObjectPtr<AActor>> Targets;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Anomaly")
	EAnomalyVisibilityMode Mode = EAnomalyVisibilityMode::HideWhenActive;

protected:
	virtual void NativeInitializeInactive() override;
	virtual void NativeActivate() override;
	virtual void NativeDeactivate() override;

private:
	void SetTargetsPresent(bool bPresent);
};
