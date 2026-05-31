
#include "ObstaculoEspacial.h"
#include "NavesUSFX2026Pawn.h"

AObstaculoEspacial::AObstaculoEspacial()
{
	// Cada hijo lo activa si necesita movimiento o logica constante
	PrimaryActorTick.bCanEverTick = false;

	Danio = 10.0f;
	bActivo = true;
}

void AObstaculoEspacial::BeginPlay()
{
	Super::BeginPlay();
}

void AObstaculoEspacial::ActivarObstaculo()
{
	bActivo = true;
	SetActorEnableCollision(true);
	SetActorHiddenInGame(false);
}

void AObstaculoEspacial::DesactivarObstaculo()
{
	bActivo = false;
	SetActorEnableCollision(false);
	SetActorHiddenInGame(true);
}

void AObstaculoEspacial::AplicarDanio(AActor* ActorAfectado)
{
	if (!bActivo || !ActorAfectado)
	{
		return;
	}

	ANavesUSFX2026Pawn* NaveJugador = Cast<ANavesUSFX2026Pawn>(ActorAfectado);

	if (NaveJugador)
	{
		NaveJugador->RecibirDanio(Danio);
	}
}