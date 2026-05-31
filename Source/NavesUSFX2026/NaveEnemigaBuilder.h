#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "NaveEnemigaBuilder.generated.h"

class ANaveEnemiga;

UCLASS(Abstract)
class NAVESUSFX2026_API UNaveEnemigaBuilder : public UObject
{
	GENERATED_BODY()

public:

	// Crea la nave enemiga base
	// Luego los builders concretos le van configurando sus atributos.
	virtual void Reset(UWorld* World, const FVector& Ubicacion, const FRotator& Rotacion);

	// Pasos del Builder.
	// Las clases hijas estan obligadas a definir estos valores.
	virtual void ConstruirVida() PURE_VIRTUAL(UNaveEnemigaBuilder::ConstruirVida, );
	virtual void ConstruirVelocidad() PURE_VIRTUAL(UNaveEnemigaBuilder::ConstruirVelocidad, );
	virtual void ConstruirArma() PURE_VIRTUAL(UNaveEnemigaBuilder::ConstruirArma, );
	virtual void ConstruirEscudo() PURE_VIRTUAL(UNaveEnemigaBuilder::ConstruirEscudo, );
	virtual void ConstruirComportamientoAtaque() PURE_VIRTUAL(UNaveEnemigaBuilder::ConstruirComportamientoAtaque, );

	// Devuelve la nave ya construida.
	virtual ANaveEnemiga* ObtenerResultado() const;

protected:

	// Producto que se esta construyendo
	// Los builders concretos modifican esta nave paso a paso
	UPROPERTY()
	ANaveEnemiga* NaveEnemigaConstruida;
};