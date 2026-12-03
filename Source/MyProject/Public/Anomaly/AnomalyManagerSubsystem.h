// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "AnomalyManagerSubsystem.generated.h"

class UAnomalyConfig;
class UAnomalyDefinition;
class AAnomalyBase;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAnomalyChosen, UAnomalyDefinition*, Definition);

/**
 * One per game world, rebuilt by every level reload, so each loop starts clean.
 *
 * Anomaly actors register here in BeginPlay. ALoopGameMode calls RollAnomaly one tick
 * after BeginPlay; only definitions with at least one registered actor (plus the
 * "no anomaly" entry) can be rolled, so the player never gets an anomaly loop with
 * nothing to find. Actors that register after the roll are activated if they match.
 */
UCLASS()
class MYPROJECT_API UAnomalyManagerSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable, Category = "Anomaly")
	FOnAnomalyChosen OnAnomalyChosen;

	/**
	 * Weighted pick from Config. Exclude (may be null) is skipped if anything else can
	 * be picked. Returns the chosen definition, or null if nothing could be picked.
	 */
	UFUNCTION(BlueprintCallable, Category = "Anomaly")
	UAnomalyDefinition* RollAnomaly(UAnomalyConfig* Config, UAnomalyDefinition* Exclude);

	UFUNCTION(BlueprintPure, Category = "Anomaly")
	UAnomalyDefinition* GetActiveDefinition() const { return ActiveDefinition; }

	/** True if a real (non-null) anomaly was rolled this loop. */
	UFUNCTION(BlueprintPure, Category = "Anomaly")
	bool IsAnomalyActive() const;

	void RegisterAnomalyActor(AAnomalyBase* Actor);
	void UnregisterAnomalyActor(AAnomalyBase* Actor);

protected:
	virtual bool DoesSupportWorldType(const EWorldType::Type WorldType) const override;

private:
	UPROPERTY()
	TObjectPtr<UAnomalyDefinition> ActiveDefinition;

	UPROPERTY()
	TArray<TObjectPtr<AAnomalyBase>> RegisteredActors;

	bool bRolled = false;

	bool HasActorFor(const UAnomalyDefinition* Definition) const;
};
