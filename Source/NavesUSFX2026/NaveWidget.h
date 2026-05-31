// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "NaveWidget.generated.h"

class UProgressBar;

/**
 * Widget base del HUD de la nave.
 * Solo se encarga de mostrar la vida en pantalla; los valores reales viven en el Pawn.
 */
UCLASS()
class NAVESUSFX2026_API UNaveWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	// Actualiza la barra según la vida actual y máxima de la nave
	void SetVidaNave(float VidaActual, float VidaMaxima);

protected:
	// Nombre debe coincidir con el ProgressBar del Widget Blueprint
	UPROPERTY(meta = (BindWidgetOptional))
	UProgressBar* BarraVidaNave;
};
