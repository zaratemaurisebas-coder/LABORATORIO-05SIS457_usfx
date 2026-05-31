#include "NaveEnemigaBuilder.h"
#include "NaveEnemiga.h"
#include "Engine/World.h"

void UNaveEnemigaBuilder::Reset(UWorld* World, const FVector& Ubicacion, const FRotator& Rotacion)
{
	NaveEnemigaConstruida = nullptr;

	if (!World)
	{
		return;
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	// Creamos una nave enemiga base.
	// Luego el builder concreto le configura vida, velocidad, arma, escudo y ataque.
	NaveEnemigaConstruida = World->SpawnActor<ANaveEnemiga>(
		ANaveEnemiga::StaticClass(),
		Ubicacion,
		Rotacion,
		SpawnParams
	);
}

ANaveEnemiga* UNaveEnemigaBuilder::ObtenerResultado() const
{
	return NaveEnemigaConstruida;
}