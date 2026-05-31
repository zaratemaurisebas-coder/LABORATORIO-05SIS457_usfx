// Fill out your copyright notice in the Description page of Project Settings.

#include "ObstaculoLaserFactory.h"
#include "ObstaculoLaser.h"

AObstaculoEspacial* UObstaculoLaserFactory::CrearObstaculo(UWorld* World, const FVector& Ubicacion, const FRotator& Rotacion)
{
	if (!World)
	{
		return nullptr;
	}

	return World->SpawnActor<AObstaculoLaser>(Ubicacion, Rotacion);
}
