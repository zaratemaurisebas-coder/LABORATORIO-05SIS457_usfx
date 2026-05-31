#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "NaveEnemigaDirector.generated.h"

class UNaveEnemigaBuilder;
class ANaveEnemiga;

UCLASS()
class NAVESUSFX2026_API UNaveEnemigaDirector : public UObject
{
	GENERATED_BODY()

public:

	// Construye una nave enemiga usando el builder que se le pase
	// El director no decide valores, solo ordena los pasos
	ANaveEnemiga* ConstruirNave(
		UNaveEnemigaBuilder* Builder,
		UWorld* World,
		const FVector& Ubicacion,
		const FRotator& Rotacion
	);
};