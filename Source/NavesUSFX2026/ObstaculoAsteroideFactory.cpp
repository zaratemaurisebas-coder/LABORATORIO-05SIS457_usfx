#include "ObstaculoAsteroideFactory.h"
#include "ObstaculoAsteroide.h"

AObstaculoEspacial* UObstaculoAsteroideFactory::CrearObstaculo(UWorld* World,const FVector& Ubicacion,const FRotator& Rotacion)
{
	if (!World)
	{
		return nullptr;
	}

	return World->SpawnActor<AObstaculoAsteroide>(Ubicacion, Rotacion);
}