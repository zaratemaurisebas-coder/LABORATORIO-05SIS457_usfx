// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ObstaculoEspacialFactory.h"
#include "ObstaculoMinaFactory.generated.h"

/**
 * 
 */
UCLASS()
class NAVESUSFX2026_API UObstaculoMinaFactory : public UObstaculoEspacialFactory
{
	GENERATED_BODY()

public:
	virtual AObstaculoEspacial* CrearObstaculo(UWorld* World, const FVector& Ubicacion, const FRotator& Rotacion) override;
	
};
