#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TimerManager.h"
#include "LevelDirector.generated.h"

class ANavesUSFX2026Pawn;

class UObstaculoAsteroideFactory;
class UObstaculoLaserFactory;
class UObstaculoMinaFactory;

class UNaveEnemigaDirector;
class UNaveEnemigaBasicaBuilder;
class UNaveEnemigaFuerteBuilder;

UCLASS()
class NAVESUSFX2026_API ALevelDirector : public AActor
{
	GENERATED_BODY()

public:
	ALevelDirector();

protected:
	virtual void BeginPlay() override;

	// Referencia a la nave del jugador.
	// La usamos como punto central para spawnear obstaculos y enemigos cerca de la accion.
	UPROPERTY()
	ANavesUSFX2026Pawn* NaveJugador;

	// =========================
	// FACTORY METHOD - Obstaculos
	// =========================

	// Factories encargadas de crear los obstaculos concretos.
	// El LevelDirector solo decide cuando y donde aparecen.
	UPROPERTY()
	UObstaculoAsteroideFactory* AsteroideFactory;

	UPROPERTY()
	UObstaculoLaserFactory* LaserFactory;

	UPROPERTY()
	UObstaculoMinaFactory* MinaFactory;

	// Timer para que los asteroides caigan cada cierto tiempo.
	FTimerHandle TimerHandle_SpawnAsteroide;

	// Timer para que aparezcan lasers durante la partida.
	FTimerHandle TimerHandle_SpawnLaser;

	// Cada cuanto caen asteroides.
	UPROPERTY(EditAnywhere, Category = "Spawneo Obstaculos")
	float TiempoEntreAsteroides;

	// Cada cuanto aparece un nuevo laser.
	UPROPERTY(EditAnywhere, Category = "Spawneo Obstaculos")
	float TiempoEntreLasers;

	// Minas que aparecen una sola vez al iniciar el nivel.
	UPROPERTY(EditAnywhere, Category = "Spawneo Obstaculos")
	int32 CantidadMinasIniciales;

	// Limite para no llenar el mapa de lasers.
	UPROPERTY(EditAnywhere, Category = "Spawneo Obstaculos")
	int32 CantidadMaximaLasers;

	// Cuenta cuantos lasers ya fueron creados.
	int32 LasersCreados;

	// Radio cercano a la nave donde aparecen obstaculos y enemigos.
	UPROPERTY(EditAnywhere, Category = "Spawneo")
	float RadioSpawn;

	// Altura desde donde caen los asteroides.
	UPROPERTY(EditAnywhere, Category = "Spawneo Obstaculos")
	float AlturaSpawnAsteroide;

	// Crea las factories de obstaculos.
	void InicializarFactories();

	// Busca la nave del jugador.
	void BuscarNaveJugador();

	// Inicia el spawneo de obstaculos.
	void IniciarSpawneo();

	// Crea un asteroide arriba y cerca de la nave.
	void SpawnearAsteroide();

	// Crea un laser cerca de la nave.
	void SpawnearLaser();

	// Coloca minas al inicio del nivel.
	void SpawnearMinasIniciales();

	// =========================
	// BUILDER - Naves enemigas
	// =========================

	// Director del patron Builder.
	// Solo ordena los pasos de construccion.
	UPROPERTY()
	UNaveEnemigaDirector* NaveEnemigaDirector;

	// Builder para construir una nave enemiga basica.
	UPROPERTY()
	UNaveEnemigaBasicaBuilder* NaveBasicaBuilder;

	// Builder para construir una nave enemiga fuerte.
	UPROPERTY()
	UNaveEnemigaFuerteBuilder* NaveFuerteBuilder;

	// Crea el director y los builders de naves enemigas.
	void InicializarBuilderNaves();

	// Crea una nave basica y una fuerte al iniciar el nivel.
	void SpawnearNavesEnemigasIniciales();

	// Crea una nave enemiga usando el builder basico.
	void SpawnearNaveEnemigaBasica();

	// Crea una nave enemiga usando el builder fuerte.
	void SpawnearNaveEnemigaFuerte();

	// =========================
	// Funciones comunes
	// =========================

	// Devuelve una ubicacion aleatoria cerca de la nave.
	// AlturaExtra sirve para que los asteroides aparezcan arriba y luego caigan.
	FVector ObtenerUbicacionAleatoriaCercaDeLaNave(float AlturaExtra = 0.0f) const;
};