#pragma once

#include "CoreMinimal.h"
#include "ObstaculoEspacialFactory.h"
#include "ObstaculoAsteroideFactory.generated.h"

UCLASS()
class NAVESUSFX2026_API UObstaculoAsteroideFactory : public UObstaculoEspacialFactory
{
	GENERATED_BODY()

public:

	virtual AObstaculoEspacial* CrearObstaculo(UWorld* World,const FVector& Ubicacion,const FRotator& Rotacion) override;
};