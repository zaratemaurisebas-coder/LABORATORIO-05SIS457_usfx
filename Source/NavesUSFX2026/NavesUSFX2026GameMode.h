// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "NavesUSFX2026GameMode.generated.h"

class UNavesUSFXGameModeFacade;

// Esto lo dejamos comentado porque no pertenece a la logica actual de obstaculos.
// class ABonus;
// class AGeneradorLaberinto;

UCLASS(MinimalAPI)
class ANavesUSFX2026GameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ANavesUSFX2026GameMode();

protected:
	virtual void BeginPlay() override;

	// El GameMode solo usa la Facade para arrancar el juego.
	UPROPERTY()
	UNavesUSFXGameModeFacade* GameModeFacade;

	// AGeneradorLaberinto* GeneradorLaberintoInstancia;
	// ABonus* BonusInstancia;

	// No usamos Tick en el GameMode para esta logica.
	// El spawneo se controla con timers dentro del LevelDirector.
	// virtual void Tick(float DeltaTime) override;
};
