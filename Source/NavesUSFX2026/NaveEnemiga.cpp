#include "NaveEnemiga.h"
#include "NavesUSFX2026Pawn.h"

#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "Kismet/GameplayStatics.h"

ANaveEnemiga::ANaveEnemiga()
{
	// La nave enemiga usa Tick porque necesita moverse y revisar si puede atacar.
	PrimaryActorTick.bCanEverTick = true;

	// Mesh principal de la nave enemiga.
	MeshNave = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshNave"));
	RootComponent = MeshNave;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> NaveMesh(
		TEXT("/Game/StarterContent/Shapes/Shape_NarrowCapsule.Shape_NarrowCapsule")
	);

	if (NaveMesh.Succeeded())
	{
		MeshNave->SetStaticMesh(NaveMesh.Object);
	}

	MeshNave->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	MeshNave->SetGenerateOverlapEvents(true);

	// Mesh visual del arma.
	// Va atachado a la nave para que se mueva y rote junto con ella.
	MeshArma = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshArma"));
	MeshArma->SetupAttachment(MeshNave);

	// La colocamos un poco al frente para que se note que es el arma.
	MeshArma->SetRelativeLocation(FVector(90.0f, 0.0f, 0.0f));
	MeshArma->SetRelativeRotation(FRotator::ZeroRotator);
	MeshArma->SetRelativeScale3D(FVector(0.35f, 0.15f, 0.15f));

	// El arma por ahora es solo visual.
	// No debe bloquear ni generar colisiones.
	MeshArma->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	MeshArmaBasica = nullptr;
	MeshArmaFuerte = nullptr;

	// Asset visual para el arma basica.
	static ConstructorHelpers::FObjectFinder<UStaticMesh> ArmaBasicaAsset(
		TEXT("/Game/StarterContent/Props/SM_PillarFrame.SM_PillarFrame")
	);

	if (ArmaBasicaAsset.Succeeded())
	{
		MeshArmaBasica = ArmaBasicaAsset.Object;
	}

	// Asset visual para el arma fuerte.
	static ConstructorHelpers::FObjectFinder<UStaticMesh> ArmaFuerteAsset(
		TEXT("/Game/StarterContent/Props/SM_Lamp_Ceiling.SM_Lamp_Ceiling")
	);

	if (ArmaFuerteAsset.Succeeded())
	{
		MeshArmaFuerte = ArmaFuerteAsset.Object;
	}

	// Por defecto usamos el arma basica.
	// Luego el Builder puede cambiarla por el arma fuerte.
	if (MeshArmaBasica)
	{
		MeshArma->SetStaticMesh(MeshArmaBasica);
	}

	NaveJugador = nullptr;

	// Valores base por seguridad.
	// Luego el Builder los cambia segun si la nave es basica o fuerte.
	VidaMaxima = 100.0f;
	VidaActual = VidaMaxima;

	EscudoMaximo = 25.0f;
	EscudoActual = EscudoMaximo;

	VelocidadMovimiento = 500.0f;

	DanioArma = 10.0f;
	RangoAtaque = 500.0f;
	TiempoEntreAtaques = 1.0f;
	TiempoUltimoAtaque = 0.0f;

	TipoAtaque = ETipoAtaqueEnemigo::PerseguirYDisparar;
}

void ANaveEnemiga::BeginPlay()
{
	Super::BeginPlay();

	BuscarNaveJugador();
}

void ANaveEnemiga::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	EjecutarComportamiento(DeltaTime);
}

void ANaveEnemiga::BuscarNaveJugador()
{
	// Buscamos la nave del jugador una vez al iniciar
	// Esta referencia se usa para moverse hacia ella y atacarla.
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	NaveJugador = Cast<ANavesUSFX2026Pawn>(PlayerPawn);
}

void ANaveEnemiga::EjecutarComportamiento(float DeltaTime)
{
	if (!NaveJugador || VidaActual <= 0.0f)
	{
		return;
	}

	switch (TipoAtaque)
	{
	case ETipoAtaqueEnemigo::PerseguirYDisparar:
		// Nave basica: persigue directamente al jugador y ataca cuando esta en rango.
		MoverHaciaJugador(DeltaTime);
		IntentarAtacarJugador();
		break;

	case ETipoAtaqueEnemigo::AtaqueFuerte:
		// Nave fuerte: no se pega tanto al jugador.
		// Se acerca solo si esta lejos y luego intenta atacar desde distancia.
		EjecutarAtaqueFuerte(DeltaTime);
		break;

	default:
		break;
	}
}


void ANaveEnemiga::EjecutarAtaqueFuerte(float DeltaTime)
{
	if (!NaveJugador)
	{
		return;
	}

	float Distancia = FVector::Dist2D(
		GetActorLocation(),
		NaveJugador->GetActorLocation()
	);

	// Si esta fuera de rango, se acerca.
	if (Distancia > RangoAtaque)
	{
		MoverHaciaJugador(DeltaTime);
	}

	// Si ya esta en rango, deja de acercarse y solo intenta atacar.
	IntentarAtacarJugador();
}

void ANaveEnemiga::MoverHaciaJugador(float DeltaTime)
{
	if (!NaveJugador)
	{
		return;
	}

	FVector Direccion = NaveJugador->GetActorLocation() - GetActorLocation();
	Direccion.Z = 0.0f;

	float Distancia = Direccion.Size();

	// Si ya esta en rango, no necesita seguir acercandose.
	if (Distancia <= RangoAtaque)
	{
		return;
	}

	FVector DireccionNormalizada = Direccion.GetSafeNormal();

	AddActorWorldOffset(
		DireccionNormalizada * VelocidadMovimiento * DeltaTime,
		true
	);

	// La nave mira hacia donde se esta moviendo.
	if (!DireccionNormalizada.IsNearlyZero())
	{
		SetActorRotation(DireccionNormalizada.Rotation());
	}
}

void ANaveEnemiga::IntentarAtacarJugador()
{
	if (!NaveJugador)
	{
		return;
	}

	float Distancia = FVector::Dist2D(
		GetActorLocation(),
		NaveJugador->GetActorLocation()
	);

	if (Distancia > RangoAtaque)
	{
		return;
	}

	float TiempoActual = GetWorld()->GetTimeSeconds();

	if (TiempoActual - TiempoUltimoAtaque < TiempoEntreAtaques)
	{
		return;
	}

	TiempoUltimoAtaque = TiempoActual;

	// Por ahora el ataque es directo cuando la nave esta en rango.
	// Luego se puede cambiar por LineTrace, proyectil o animacion.
	NaveJugador->RecibirDanio(DanioArma);
}

void ANaveEnemiga::ConfigurarVida(float NuevaVidaMaxima)
{
	VidaMaxima = NuevaVidaMaxima;
	VidaActual = VidaMaxima;
}

void ANaveEnemiga::ConfigurarVelocidad(float NuevaVelocidad)
{
	VelocidadMovimiento = NuevaVelocidad;
}

void ANaveEnemiga::ConfigurarArma(float NuevoDanioArma, float NuevoRangoAtaque, float NuevoTiempoEntreAtaques)
{
	DanioArma = NuevoDanioArma;
	RangoAtaque = NuevoRangoAtaque;
	TiempoEntreAtaques = NuevoTiempoEntreAtaques;
}

void ANaveEnemiga::ConfigurarEscudo(float NuevoEscudoMaximo)
{
	EscudoMaximo = NuevoEscudoMaximo;
	EscudoActual = EscudoMaximo;
}

void ANaveEnemiga::ConfigurarComportamientoAtaque(ETipoAtaqueEnemigo NuevoTipoAtaque)
{
	TipoAtaque = NuevoTipoAtaque;
}

void ANaveEnemiga::RecibirDanio(float CantidadDanio)
{
	if (CantidadDanio <= 0.0f || VidaActual <= 0.0f)
	{
		return;
	}

	// Primero el danio baja el escudo.
	if (EscudoActual > 0.0f)
	{
		float DanioAbsorbido = FMath::Min(EscudoActual, CantidadDanio);

		EscudoActual -= DanioAbsorbido;
		CantidadDanio -= DanioAbsorbido;
	}

	// Si sobra danio, recien baja la vida.
	if (CantidadDanio > 0.0f)
	{
		VidaActual -= CantidadDanio;
	}

	if (VidaActual <= 0.0f)
	{
		VidaActual = 0.0f;

		// Por ahora no destruimos la nave.
		// La ocultamos y desactivamos para mantenerlo simple.
		SetActorHiddenInGame(true);
		SetActorEnableCollision(false);
		SetActorTickEnabled(false);
	}
}

void ANaveEnemiga::ConfigurarArmaVisual(ETipoArmaVisualEnemiga TipoArmaVisual)
{
	if (!MeshArma)
	{
		return;
	}

	switch (TipoArmaVisual)
	{
	case ETipoArmaVisualEnemiga::ArmaBasica:
		if (MeshArmaBasica)
		{
			MeshArma->SetStaticMesh(MeshArmaBasica);
			MeshArma->SetRelativeScale3D(FVector(0.35f, 0.15f, 0.15f));
		}
		break;

	case ETipoArmaVisualEnemiga::ArmaFuerte:
		if (MeshArmaFuerte)
		{
			MeshArma->SetStaticMesh(MeshArmaFuerte);
			MeshArma->SetRelativeScale3D(FVector(0.35f, 0.35f, 0.35f));
		}
		break;

	default:
		break;
	}
}

float ANaveEnemiga::GetVidaActual() const
{
	return VidaActual;
}

float ANaveEnemiga::GetVidaMaxima() const
{
	return VidaMaxima;
}

float ANaveEnemiga::GetEscudoActual() const
{
	return EscudoActual;
}

float ANaveEnemiga::GetEscudoMaximo() const
{
	return EscudoMaximo;
}