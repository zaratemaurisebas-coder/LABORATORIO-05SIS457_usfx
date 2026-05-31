// Fill out your copyright notice in the Description page of Project Settings.


#include "ObstaculoMinaFactory.h"
#include "ObstaculoMina.h"

AObstaculoEspacial* UObstaculoMinaFactory::CrearObstaculo(UWorld* World, const FVector& Ubicacion, const FRotator& Rotacion)
{
    if (!World)
    {
		return nullptr;
    }

	return World->SpawnActor<AObstaculoMina>(Ubicacion, Rotacion);
}
