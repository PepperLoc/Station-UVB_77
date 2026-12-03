// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AnomalyBase.generated.h"

class UAnomalyDefinition;

/**
 * Base for every anomaly placed in the level.
 *
 * On BeginPlay the actor puts itself in its normal (inactive) state and registers with
 * UAnomalyManagerSubsystem. If its definition is the one rolled for this loop, the
 * manager activates it, whether it registered before or after the roll.
 *
 * C++ types (Anomaly_ActorVisibility, Anomaly_MoveActors, ...) do their work in
 * NativeActivate / NativeDeactivate. Blueprint children can instead (or also) use the
 * OnAnomalyActivated / OnAnomalyDeactivated events.
 */
UCLASS(Abstract, Blueprintable, BlueprintType)
class MYPROJECT_API AAnomalyBase : public AActor
{
	GENERATED_BODY()

public:
	AAnomalyBase();

	/** The data asset this actor shows. Several actors may share one definition. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Anomaly")
	TObjectPtr<UAnomalyDefinition> Definition;

	/** Legacy: used only when Definition is empty, matched against UAnomalyDefinition::AnomalyId. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Anomaly", AdvancedDisplay)
	FName AnomalyId;

	UFUNCTION(BlueprintCallable, Category = "Anomaly")
	void Activate();

	UFUNCTION(BlueprintCallable, Category = "Anomaly")
	void Deactivate();

	UFUNCTION(BlueprintPure, Category = "Anomaly")
	bool IsActive() const { return bActive; }

	/** True if this actor shows the given definition. */
	bool Represents(const UAnomalyDefinition* InDefinition) const;

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	/** C++ subclasses: put the world in its normal state. Called once before registering. */
	virtual void NativeInitializeInactive() {}
	/** C++ subclasses: change the world. */
	virtual void NativeActivate() {}
	/** C++ subclasses: undo NativeActivate. */
	virtual void NativeDeactivate() {}

	/** Blueprint: change the world. */
	UFUNCTION(BlueprintImplementableEvent, Category = "Anomaly")
	void OnAnomalyActivated();

	/** Blueprint: undo the change. Rarely needed because the level reloads every loop. */
	UFUNCTION(BlueprintImplementableEvent, Category = "Anomaly")
	void OnAnomalyDeactivated();

private:
	bool bActive = false;
};
