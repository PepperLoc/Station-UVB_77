// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Engine/EngineTypes.h"

/**
 * Collision channels owned by this project.
 *
 * "Interaction" is declared in Config/DefaultEngine.ini as
 *   +DefaultChannelResponses=(Channel=ECC_GameTraceChannel2, Name="Interaction", DefaultResponse=ECR_Ignore, bTraceType=True, ...)
 * Its default response is Ignore, so only UInteractableComponent (which blocks it explicitly) is ever hit.
 * If you add another custom channel in Project Settings, make sure it does not take GameTraceChannel2.
 */
namespace StationCollision
{
	inline constexpr ECollisionChannel Interaction = ECC_GameTraceChannel2;
}
