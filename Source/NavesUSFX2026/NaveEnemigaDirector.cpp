#include "NaveEnemigaDirector.h"
#include "NaveEnemigaBuilder.h"
#include "NaveEnemiga.h"

ANaveEnemiga* UNaveEnemigaDirector::ConstruirNave(UNaveEnemigaBuilder* Builder,UWorld* World,const FVector& Ubicacion,const FRotator& Rotacion)
{
	if (!Builder || !World)
	{
		return nullptr;
	}

	// Primero se crea la nave base.
	Builder->Reset(World, Ubicacion, Rotacion);

	// Luego se configura paso a paso.
	// El orden lo controla el Director.
	Builder->ConstruirVida();
	Builder->ConstruirVelocidad();
	Builder->ConstruirArma();
	Builder->ConstruirEscudo();
	Builder->ConstruirComportamientoAtaque();

	// Finalmente devolvemos la nave ya configurada.
	return Builder->ObtenerResultado();
}