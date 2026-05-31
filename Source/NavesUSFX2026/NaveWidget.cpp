// Fill out your copyright notice in the Description page of Project Settings.

#include "NaveWidget.h"
#include "Components/ProgressBar.h"

void UNaveWidget::SetVidaNave(float VidaActual, float VidaMaxima)
{
	// Si el Blueprint aún no tiene la barra, no hacemos nada
	if (!BarraVidaNave)
	{
		return;
	}

	float PorcentajeVida = 0.0f;
	if (VidaMaxima > 0.0f)
	{
		PorcentajeVida = VidaActual / VidaMaxima;
	}

	PorcentajeVida = FMath::Clamp(PorcentajeVida, 0.0f, 1.0f);
	BarraVidaNave->SetPercent(PorcentajeVida);
}
