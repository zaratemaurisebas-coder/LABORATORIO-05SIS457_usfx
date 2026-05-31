#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "ObstaculoEspacialFactory.generated.h"

class AObstaculoEspacial;

UCLASS(Abstract)
class NAVESUSFX2026_API UObstaculoEspacialFactory : public UObject
{
	GENERATED_BODY()

public:

	// Factory Method base
	// Las factories hijas estan obligadas a definir que obstaculo crean.
	virtual AObstaculoEspacial* CrearObstaculo(
		UWorld* World,
		const FVector& Ubicacion,
		const FRotator& Rotacion
	) PURE_VIRTUAL(UObstaculoEspacialFactory::CrearObstaculo, return nullptr;);
};