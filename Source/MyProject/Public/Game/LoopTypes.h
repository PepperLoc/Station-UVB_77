// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "LoopTypes.generated.h"

/** Which button the player pressed on the machine. */
UENUM(BlueprintType)
enum class ERoundAnswer : uint8
{
	Anomaly     UMETA(DisplayName = "Anomaly"),
	NoAnomaly   UMETA(DisplayName = "No Anomaly")
};

/** What pressing an answer button does while the machine has no fuel. */
UENUM(BlueprintType)
enum class EUnfueledAnswerRule : uint8
{
	/** The press is refused and the player is told the machine needs fuel. Nothing is scored. */
	Block         UMETA(DisplayName = "Block (needs fuel)"),
	/** The press counts as a wrong answer. */
	CountAsWrong  UMETA(DisplayName = "Count as wrong"),
	/** Fuel does not matter for this button. */
	Allow         UMETA(DisplayName = "Allow")
};

/** How a round ended. */
UENUM(BlueprintType)
enum class ERoundOutcome : uint8
{
	Correct  UMETA(DisplayName = "Correct (next loop)"),
	Wrong    UMETA(DisplayName = "Wrong (back to loop 0)"),
	Won      UMETA(DisplayName = "Won (escaped)")
};
