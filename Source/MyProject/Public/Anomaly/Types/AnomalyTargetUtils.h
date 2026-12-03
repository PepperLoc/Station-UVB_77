// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

/** Shared helpers for the C++ anomaly types. */
namespace AnomalyTargetUtils
{
	/**
	 * Resolves soft actor references placed in the level. Logs each one that is set but
	 * not loaded (e.g. streamed out by World Partition) so a broken anomaly is visible.
	 */
	MYPROJECT_API TArray<AActor*> Resolve(const AActor* Owner, const TArray<TSoftObjectPtr<AActor>>& Targets);

	/**
	 * Static components cannot be moved or have their mesh changed at runtime. Makes the
	 * actor's components Movable (logs once per actor when it had to).
	 */
	MYPROJECT_API void MakeMovable(const AActor* Owner, AActor* Target);
}
