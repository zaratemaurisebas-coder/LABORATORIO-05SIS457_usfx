// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "NaveWidget.h"
#include "NavesUSFX2026HUD.generated.h"

/**
 * HUD del juego: carga el Widget Blueprint y hace de puente entre la nave y la UI.
 * La nave le pide actualizar la vida; este HUD se lo pasa al widget visual.
 */
UCLASS()
class NAVESUSFX2026_API ANavesUSFX2026HUD : public AHUD
{
	GENERATED_BODY()

public:
	ANavesUSFX2026HUD();

	virtual void BeginPlay() override;

	// La nave llama aquí cuando cambia su vida
	void ActualizarVidaNave(float VidaActual, float VidaMaxima);

protected:
	UPROPERTY()
	UNaveWidget* NaveWidget;

	UPROPERTY()
	TSubclassOf<UNaveWidget> NaveWidgetClass;
};
