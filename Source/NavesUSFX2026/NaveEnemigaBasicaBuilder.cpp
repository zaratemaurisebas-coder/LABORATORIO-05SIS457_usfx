#include "NaveEnemigaBasicaBuilder.h"
#include "NaveEnemiga.h"

void UNaveEnemigaBasicaBuilder::ConstruirVida()
{
	if (!NaveEnemigaConstruida)
	{
		return;
	}

	// Nave normal, no tan resistente
	NaveEnemigaConstruida->ConfigurarVida(100.0f);
}

void UNaveEnemigaBasicaBuilder::ConstruirVelocidad()
{
	if (!NaveEnemigaConstruida)
	{
		return;
	}

	// Velocidad equilibrada para perseguir al jugador
	NaveEnemigaConstruida->ConfigurarVelocidad(500.0f);
}

void UNaveEnemigaBasicaBuilder::ConstruirArma()
{
	if (!NaveEnemigaConstruida)
	{
		return;
	}

	// Arma simple: poco daño, rango normal y ataque rápido.
	NaveEnemigaConstruida->ConfigurarArma(10.0f, 500.0f, 1.0f);

	// Visualmente usa el arma básica.
	NaveEnemigaConstruida->ConfigurarArmaVisual(ETipoArmaVisualEnemiga::ArmaBasica);
}

void UNaveEnemigaBasicaBuilder::ConstruirEscudo()
{
	if (!NaveEnemigaConstruida)
	{
		return;
	}

	// Escudo bajo para que sea fácil de destruir
	NaveEnemigaConstruida->ConfigurarEscudo(25.0f);
}

void UNaveEnemigaBasicaBuilder::ConstruirComportamientoAtaque()
{
	if (!NaveEnemigaConstruida)
	{
		return;
	}

	// Comportamiento normal: perseguir y atacar al jugador
	NaveEnemigaConstruida->ConfigurarComportamientoAtaque(
		ETipoAtaqueEnemigo::PerseguirYDisparar
	);
}