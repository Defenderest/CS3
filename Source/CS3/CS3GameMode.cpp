// Copyright Epic Games, Inc. All Rights Reserved.

#include "CS3GameMode.h"
#include "CS3Character.h"
#include "UObject/ConstructorHelpers.h"

ACS3GameMode::ACS3GameMode()
	: Super()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnClassFinder(TEXT("/Game/FirstPerson/Blueprints/BP_FirstPersonCharacter"));
	DefaultPawnClass = PlayerPawnClassFinder.Class;

}
