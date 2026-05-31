// Copyright Epic Games, Inc. All Rights Reserved.



#include "NavesUSFX2026GameMode.h"

#include "NavesUSFX2026Pawn.h"

#include "NavesUSFX2026HUD.h"

#include "NavesUSFXGameModeFacade.h"



// Estas clases las dejamos comentadas porque no pertenecen a la logica actual

// del Factory Method de obstaculos espaciales.

// #include "GeneradorLaberinto.h"

// #include "Bloque.h"

// #include "Bonus.h"

// #include "EnemigoAnimal.h"



ANavesUSFX2026GameMode::ANavesUSFX2026GameMode()

{

	// Definimos la nave principal que controlara el jugador.

	DefaultPawnClass = ANavesUSFX2026Pawn::StaticClass();



	// HUD que carga el Widget Blueprint de vida

	HUDClass = ANavesUSFX2026HUD::StaticClass();



	// El GameMode no necesita Tick para esta logica.

	// El spawneo lo maneja el LevelDirector con timers.

	PrimaryActorTick.bCanEverTick = false;



	GameModeFacade = nullptr;



	// Logica anterior comentada porque no pertenece a los obstaculos espaciales.

	// GeneradorLaberintoInstancia = nullptr;

	// BonusInstancia = nullptr;

}



void ANavesUSFX2026GameMode::BeginPlay()

{

	Super::BeginPlay();



	GameModeFacade = NewObject<UNavesUSFXGameModeFacade>(this);



	if (GameModeFacade)

	{

		GameModeFacade->InicializarJuego(GetWorld());

	}

}



// Si comentaste Tick en el .h, tambien borra esta funcion.

// Si todavia lo tienes declarado en el .h, puedes dejarlo vacio por ahora.

/*

void ANavesUSFX2026GameMode::Tick(float DeltaTime)

{

	Super::Tick(DeltaTime);

}

*/

