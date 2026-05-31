// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "ObstaculoInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UObstaculoInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class NAVESUSFX2026_API IObstaculoInterface
{
	GENERATED_BODY()

public:

	virtual void ActivarObstaculo() = 0;

	virtual void DesactivarObstaculo() = 0;

	virtual void AplicarDanio(AActor* ActorAfectado) = 0;
};
