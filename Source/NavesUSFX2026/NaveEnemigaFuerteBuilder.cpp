#include "NaveEnemigaFuerteBuilder.h"
#include "NaveEnemiga.h"

void UNaveEnemigaFuerteBuilder::ConstruirVida()
{
	if (!NaveEnemigaConstruida)
	{
		return;
	}

	// Nave mas resistente que la basica.
	NaveEnemigaConstruida->ConfigurarVida(200.0f);
}

void UNaveEnemigaFuerteBuilder::ConstruirVelocidad()
{
	if (!NaveEnemigaConstruida)
	{
		return;
	}

	// Es más pesada, por eso se mueve más lento.
	NaveEnemigaConstruida->ConfigurarVelocidad(300.0f);
}

void UNaveEnemigaFuerteBuilder::ConstruirArma()
{
	if (!NaveEnemigaConstruida)
	{
		return;
	}

	// Arma fuerte: mas danio, un poco más de rango, pero ataca más lento.
	NaveEnemigaConstruida->ConfigurarArma(25.0f, 550.0f, 1.5f);

	// Visualmente usa el arma fuerte.
	NaveEnemigaConstruida->ConfigurarArmaVisual(ETipoArmaVisualEnemiga::ArmaFuerte);
}

void UNaveEnemigaFuerteBuilder::ConstruirEscudo()
{
	if (!NaveEnemigaConstruida)
	{
		return;
	}

	// Escudo alto para que resista más antes de perder vida.
	NaveEnemigaConstruida->ConfigurarEscudo(80.0f);
}

void UNaveEnemigaFuerteBuilder::ConstruirComportamientoAtaque()
{
	if (!NaveEnemigaConstruida)
	{
		return;
	}

	// Comportamiento fuerte: misma lógica base, pero con valores más agresivos.
	NaveEnemigaConstruida->ConfigurarComportamientoAtaque(
		ETipoAtaqueEnemigo::AtaqueFuerte
	);
}