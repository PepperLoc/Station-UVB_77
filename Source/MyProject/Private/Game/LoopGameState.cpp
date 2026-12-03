// Copyright Epic Games, Inc. All Rights Reserved.

#include "Game/LoopGameState.h"

void ALoopGameState::SetMachineFuelled(bool bFuelled)
{
	if (bMachineFuelled == bFuelled)
	{
		return;
	}
	bMachineFuelled = bFuelled;
	OnMachineFuelChanged.Broadcast(bMachineFuelled);
}
