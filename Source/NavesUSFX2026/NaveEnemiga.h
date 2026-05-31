#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NaveEnemiga.generated.h"

class UStaticMeshComponent;
class UStaticMesh;
class ANavesUSFX2026Pawn;

UENUM()
enum class ETipoAtaqueEnemigo : uint8
{
	PerseguirYDisparar,
	AtaqueFuerte
};

UENUM()
enum class ETipoArmaVisualEnemiga : uint8
{
	ArmaBasica,
	ArmaFuerte
};

UCLASS()
class NAVESUSFX2026_API ANaveEnemiga : public AActor
{
	GENERATED_BODY()

public:
	ANaveEnemiga();

protected:
	virtual void BeginPlay() override;

	// Malla visual de la nave enemiga.
	// El asset se carga por codigo en el constructor.
	UPROPERTY(VisibleAnywhere, Category = "Nave Enemiga")
	UStaticMeshComponent* MeshNave;

	// Mesh visual del arma.
    // Va atachado a la nave para que se mueva junto con ella
	UPROPERTY(VisibleAnywhere, Category = "Nave Enemiga")
	UStaticMeshComponent* MeshArma;

	UPROPERTY()
	UStaticMesh* MeshArmaBasica;

	UPROPERTY()
	UStaticMesh* MeshArmaFuerte;

	// Referencia a la nave del jugador
	// La usamos para movernos hacia ella y atacarla
	UPROPERTY()
	ANavesUSFX2026Pawn* NaveJugador;

	// Vida de la nave enemiga.
	UPROPERTY(VisibleAnywhere, Category = "Atributos")
	float VidaMaxima;

	UPROPERTY(VisibleAnywhere, Category = "Atributos")
	float VidaActual;

	// Escudo de la nave enemiga.
	// El danio primero baja el escudo y luego la vida.
	UPROPERTY(VisibleAnywhere, Category = "Atributos")
	float EscudoMaximo;

	UPROPERTY(VisibleAnywhere, Category = "Atributos")
	float EscudoActual;

	// Velocidad que usara la nave para moverse hacia el jugador.
	UPROPERTY(VisibleAnywhere, Category = "Atributos")
	float VelocidadMovimiento;

	// Danio que hara su arma.
	UPROPERTY(VisibleAnywhere, Category = "Atributos")
	float DanioArma;

	// Distancia maxima desde la que puede atacar al jugador.
	UPROPERTY(VisibleAnywhere, Category = "Atributos")
	float RangoAtaque;

	// Tiempo que debe esperar entre un ataque y otro.
	UPROPERTY(VisibleAnywhere, Category = "Atributos")
	float TiempoEntreAtaques;

	// Sirve para controlar la cadencia de ataque.
	float TiempoUltimoAtaque;

	// Comportamiento de ataque configurado por el Builder.
	UPROPERTY(VisibleAnywhere, Category = "Atributos")
	ETipoAtaqueEnemigo TipoAtaque;

	// Busca la nave del jugador al iniciar.
	void BuscarNaveJugador();

	// Ejecuta el comportamiento configurado por el Builder.
	void EjecutarComportamiento(float DeltaTime);

	// Movimiento basico hacia la nave del jugador.
	void MoverHaciaJugador(float DeltaTime);

	// Intenta atacar si el jugador esta en rango y ya paso el tiempo necesario.
	void IntentarAtacarJugador();

public:
	virtual void Tick(float DeltaTime) override;

	// Estas funciones las usaran los builders para configurar la nave paso a paso.
	void ConfigurarVida(float NuevaVidaMaxima);
	void ConfigurarVelocidad(float NuevaVelocidad);

	// Configura el arma de forma simple: danio, rango y tiempo entre ataques.
	void ConfigurarArma(float NuevoDanioArma, float NuevoRangoAtaque, float NuevoTiempoEntreAtaques);

	void ConfigurarArmaVisual(ETipoArmaVisualEnemiga TipoArmaVisual);

	void ConfigurarEscudo(float NuevoEscudoMaximo);
	void ConfigurarComportamientoAtaque(ETipoAtaqueEnemigo NuevoTipoAtaque);

	// Funcion para que la nave enemiga pueda recibir danio.
	void RecibirDanio(float CantidadDanio);

	//Definimos porque en nave enemiga no smovemos
	void EjecutarAtaqueFuerte(float DeltaTime);

	// Getters simples para mostrar vida/escudo en HUD o debug.
	float GetVidaActual() const;
	float GetVidaMaxima() const;
	float GetEscudoActual() const;
	float GetEscudoMaximo() const;
};