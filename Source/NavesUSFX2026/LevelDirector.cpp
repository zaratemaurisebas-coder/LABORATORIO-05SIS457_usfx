#include "LevelDirector.h"

#include "NavesUSFX2026Pawn.h"

#include "ObstaculoAsteroideFactory.h"
#include "ObstaculoLaserFactory.h"
#include "ObstaculoMinaFactory.h"

#include "NaveEnemigaDirector.h"
#include "NaveEnemigaBasicaBuilder.h"
#include "NaveEnemigaFuerteBuilder.h"

#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "Engine/World.h"

ALevelDirector::ALevelDirector()
{
	// No necesitamos Tick porque el spawneo se controla con timers.
	PrimaryActorTick.bCanEverTick = false;

	NaveJugador = nullptr;

	// Factories de obstáculos.
	AsteroideFactory = nullptr;
	LaserFactory = nullptr;
	MinaFactory = nullptr;

	// Builder de naves enemigas.
	NaveEnemigaDirector = nullptr;
	NaveBasicaBuilder = nullptr;
	NaveFuerteBuilder = nullptr;

	// Cada cuánto caen asteroides.
	TiempoEntreAsteroides = 2.5f;

	// Cada cuánto aparece un nuevo láser en el mapa.
	TiempoEntreLasers = 6.0f;

	// Las minas se colocan una vez al iniciar.
	CantidadMinasIniciales = 5;

	// Evita llenar el mapa con láseres infinitos.
	CantidadMaximaLasers = 4;
	LasersCreados = 0;

	// Rango cercano a la nave.
	// No es demasiado grande para que los obstáculos y enemigos aparezcan cerca de la acción.
	RadioSpawn = 650.0f;

	// Altura desde donde caen los asteroides.
	AlturaSpawnAsteroide = 900.0f;
}

void ALevelDirector::BeginPlay()
{
	Super::BeginPlay();

	InicializarFactories();
	InicializarBuilderNaves();

	BuscarNaveJugador();

	IniciarSpawneo();

	// Creamos una nave básica y una fuerte al inicio para demostrar el patrón Builder.
	SpawnearNavesEnemigasIniciales();
}

void ALevelDirector::InicializarFactories()
{
	// Creamos las factories por código.
	// El LevelDirector las usa para crear obstáculos sin depender directamente de cada clase concreta.
	AsteroideFactory = NewObject<UObstaculoAsteroideFactory>(this);
	LaserFactory = NewObject<UObstaculoLaserFactory>(this);
	MinaFactory = NewObject<UObstaculoMinaFactory>(this);
}

void ALevelDirector::InicializarBuilderNaves()
{
	// Este director no decide valores.
	// Solo ordena los pasos de construcción de la nave enemiga.
	NaveEnemigaDirector = NewObject<UNaveEnemigaDirector>(this);

	// Estos builders no aparecen en el mapa.
	// Solo sirven para construir/configurar naves enemigas.
	NaveBasicaBuilder = NewObject<UNaveEnemigaBasicaBuilder>(this);
	NaveFuerteBuilder = NewObject<UNaveEnemigaFuerteBuilder>(this);
}

void ALevelDirector::BuscarNaveJugador()
{
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	NaveJugador = Cast<ANavesUSFX2026Pawn>(PlayerPawn);
}

void ALevelDirector::IniciarSpawneo()
{
	if (!NaveJugador || !AsteroideFactory || !LaserFactory || !MinaFactory)
	{
		return;
	}

	// Las minas se colocan una sola vez al iniciar la partida.
	SpawnearMinasIniciales();

	// Los asteroides caen constantemente durante la partida.
	GetWorldTimerManager().SetTimer(
		TimerHandle_SpawnAsteroide,
		this,
		&ALevelDirector::SpawnearAsteroide,
		TiempoEntreAsteroides,
		true,
		1.0f
	);

	// Los láseres aparecen cada cierto tiempo.
	// Cada láser creado luego maneja su propio timer interno para prenderse y apagarse.
	GetWorldTimerManager().SetTimer(
		TimerHandle_SpawnLaser,
		this,
		&ALevelDirector::SpawnearLaser,
		TiempoEntreLasers,
		true,
		2.0f
	);
}

void ALevelDirector::SpawnearAsteroide()
{
	if (!NaveJugador || !AsteroideFactory)
	{
		return;
	}

	FVector UbicacionSpawn = ObtenerUbicacionAleatoriaCercaDeLaNave(AlturaSpawnAsteroide);

	FRotator RotacionSpawn = FRotator(
		FMath::FRandRange(0.0f, 360.0f),
		FMath::FRandRange(0.0f, 360.0f),
		FMath::FRandRange(0.0f, 360.0f)
	);

	AsteroideFactory->CrearObstaculo(GetWorld(), UbicacionSpawn, RotacionSpawn);
}

void ALevelDirector::SpawnearLaser()
{
	if (!NaveJugador || !LaserFactory)
	{
		return;
	}

	if (LasersCreados >= CantidadMaximaLasers)
	{
		GetWorldTimerManager().ClearTimer(TimerHandle_SpawnLaser);
		return;
	}

	FVector UbicacionSpawn = ObtenerUbicacionAleatoriaCercaDeLaNave(0.0f);

	// Para que el láser aparezca horizontal o vertical en el mapa.
	float YawLaser = FMath::RandBool() ? 0.0f : 90.0f;
	FRotator RotacionSpawn = FRotator(0.0f, YawLaser, 0.0f);

	LaserFactory->CrearObstaculo(GetWorld(), UbicacionSpawn, RotacionSpawn);

	LasersCreados++;
}

void ALevelDirector::SpawnearMinasIniciales()
{
	if (!NaveJugador || !MinaFactory)
	{
		return;
	}

	for (int32 i = 0; i < CantidadMinasIniciales; i++)
	{
		FVector UbicacionSpawn = ObtenerUbicacionAleatoriaCercaDeLaNave(0.0f);
		FRotator RotacionSpawn = FRotator::ZeroRotator;

		MinaFactory->CrearObstaculo(GetWorld(), UbicacionSpawn, RotacionSpawn);
	}
}

void ALevelDirector::SpawnearNavesEnemigasIniciales()
{
	if (!NaveJugador || !NaveEnemigaDirector || !NaveBasicaBuilder || !NaveFuerteBuilder)
	{
		return;
	}

	SpawnearNaveEnemigaBasica();
	SpawnearNaveEnemigaFuerte();
}

void ALevelDirector::SpawnearNaveEnemigaBasica()
{
	if (!NaveEnemigaDirector || !NaveBasicaBuilder)
	{
		return;
	}

	FVector UbicacionSpawn = ObtenerUbicacionAleatoriaCercaDeLaNave(0.0f);
	FRotator RotacionSpawn = FRotator::ZeroRotator;

	// El LevelDirector no configura vida, velocidad, arma ni escudo.
	// Solo usa el builder básico para construir la nave.
	NaveEnemigaDirector->ConstruirNave(
		NaveBasicaBuilder,
		GetWorld(),
		UbicacionSpawn,
		RotacionSpawn
	);
}

void ALevelDirector::SpawnearNaveEnemigaFuerte()
{
	if (!NaveEnemigaDirector || !NaveFuerteBuilder)
	{
		return;
	}

	FVector UbicacionSpawn = ObtenerUbicacionAleatoriaCercaDeLaNave(0.0f);

	// Pequeño desplazamiento para que no aparezca exactamente encima de la nave básica.
	UbicacionSpawn += FVector(250.0f, 0.0f, 0.0f);

	FRotator RotacionSpawn = FRotator::ZeroRotator;

	// El builder fuerte construye la misma clase ANaveEnemiga,
	// pero con valores diferentes.
	NaveEnemigaDirector->ConstruirNave(
		NaveFuerteBuilder,
		GetWorld(),
		UbicacionSpawn,
		RotacionSpawn
	);
}

FVector ALevelDirector::ObtenerUbicacionAleatoriaCercaDeLaNave(float AlturaExtra) const
{
	if (!NaveJugador)
	{
		return GetActorLocation();
	}

	FVector UbicacionNave = NaveJugador->GetActorLocation();

	// Usamos un ángulo y una distancia aleatoria para generar un punto alrededor de la nave.
	float Angulo = FMath::FRandRange(0.0f, 2.0f * PI);

	// No lo ponemos demasiado cerca para evitar que aparezca encima del jugador.
	// Tampoco demasiado lejos porque queremos que afecte la partida.
	float Distancia = FMath::FRandRange(RadioSpawn * 0.35f, RadioSpawn);

	FVector Offset = FVector(
		FMath::Cos(Angulo) * Distancia,
		FMath::Sin(Angulo) * Distancia,
		AlturaExtra
	);

	return UbicacionNave + Offset;
}