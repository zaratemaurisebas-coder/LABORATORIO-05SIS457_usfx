#pragma once

#include "CoreMinimal.h"
#include "NaveEnemigaBuilder.h"
#include "NaveEnemigaFuerteBuilder.generated.h"

UCLASS()
class NAVESUSFX2026_API UNaveEnemigaFuerteBuilder : public UNaveEnemigaBuilder
{
	GENERATED_BODY()

public:
	virtual void ConstruirVida() override;
	virtual void ConstruirVelocidad() override;
	virtual void ConstruirArma() override;
	virtual void ConstruirEscudo() override;
	virtual void ConstruirComportamientoAtaque() override;
};