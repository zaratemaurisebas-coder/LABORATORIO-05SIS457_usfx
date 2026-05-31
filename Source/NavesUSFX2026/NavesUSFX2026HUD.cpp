// Fill out your copyright notice in the Description page of Project Settings.

#include "NavesUSFX2026HUD.h"
#include "NavesUSFX2026Pawn.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/PlayerController.h"
#include "UObject/ConstructorHelpers.h"

ANavesUSFX2026HUD::ANavesUSFX2026HUD()
{
	// Debe heredar de UNaveWidget y tener un ProgressBar llamado BarraVidaNave.
	static ConstructorHelpers::FClassFinder<UNaveWidget> NaveWidgetBPClass(TEXT("/Game/MisCosas/WBP_NaveWidget.WBP_NaveWidget_C"));
	if (NaveWidgetBPClass.Succeeded())
	{
		NaveWidgetClass = NaveWidgetBPClass.Class;
	}
}

void ANavesUSFX2026HUD::BeginPlay()
{
	Super::BeginPlay();

	if (!NaveWidgetClass)
	{
		return;
	}

	APlayerController* Controlador = GetOwningPlayerController();
	if (!Controlador)
	{
		return;
	}

	// Creamos el widget desde el Blueprint y lo mostramos en pantalla
	NaveWidget = CreateWidget<UNaveWidget>(Controlador, NaveWidgetClass);
	if (NaveWidget)
	{
		NaveWidget->AddToViewport();

		// Si el Pawn ya existía, pintamos su vida al crear el widget
		if (ANavesUSFX2026Pawn* NaveJugador = Cast<ANavesUSFX2026Pawn>(Controlador->GetPawn()))
		{
			ActualizarVidaNave(NaveJugador->VidaActual, NaveJugador->VidaMaxima);
		}
	}
}

void ANavesUSFX2026HUD::ActualizarVidaNave(float VidaActual, float VidaMaxima)
{
	if (NaveWidget)
	{
		NaveWidget->SetVidaNave(VidaActual, VidaMaxima);
	}
}
