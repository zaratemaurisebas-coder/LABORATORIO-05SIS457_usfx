#include "ObstaculoLaser.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "TimerManager.h"

AObstaculoLaser::AObstaculoLaser()
{
	//no necesita Tick porque el laser no rota, no cae
	PrimaryActorTick.bCanEverTick = false;

	ZonaLaser = CreateDefaultSubobject<UBoxComponent>(TEXT("ZonaLaser"));
	RootComponent = ZonaLaser;

	// Define el tamanio de la zona invisible del laser
	// Esta caja es la que realmente detecta si la nave entra al area peligrosa
	ZonaLaser->SetBoxExtent(FVector(600.0f, 40.0f, 80.0f));

	// Permite que esta caja pueda lanzar eventos para saber si detecto la nave, sin esto no se detectaria el contacto
	ZonaLaser->SetGenerateOverlapEvents(true);

	// La caja solo se usa para detectar, no para bloquear fisicamente
	// O sea la nave no se choca como contra una pared, solo se detecta el contacto.
	ZonaLaser->SetCollisionEnabled(ECollisionEnabled::QueryOnly);

	// Hace que cualquier actor que toque la caja genere overlap (superposicion o contacto detectado)
	// //ECR_Overlap = Engine Collision Responde : Overlap, o sea que se detecta el contacto pero no se bloquea ni se ignora, se puede usar para detectar la nave sin bloquear su movimiento
	// en el codigo filtramos si realmente es la nave
	ZonaLaser->SetCollisionResponseToAllChannels(ECR_Overlap);

	MeshLaser = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshLaser"));
	MeshLaser->SetupAttachment(RootComponent);
	//El asset no tiene colison
	MeshLaser->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> LaserMesh(
		TEXT("/Game/StarterContent/Shapes/Shape_Cube.Shape_Cube")
	);

	if (LaserMesh.Succeeded())
	{
		MeshLaser->SetStaticMesh(LaserMesh.Object);
	}

	//Esto solo es visual, la caja es la que realmente detecta las colisiones, el mesh es solo para mostrar el laser, por eso se escala para que sea mas alargado y delgado
	MeshLaser->SetRelativeScale3D(FVector(12.0f, 0.8f, 0.4f));

	TiempoActivo = 3.0f;
	TiempoInactivo = 2.0f;
}

void AObstaculoLaser::BeginPlay()
{
	Super::BeginPlay();

	//funcion propia de unreal que significa usa este objeto actual
	OnActorBeginOverlap.AddDynamic(this, &AObstaculoLaser::OnLaserOverlap);

	GetWorldTimerManager().SetTimer(TimerHandle_CambiarEstadoLaser,this,&AObstaculoLaser::CambiarEstadoLaser,TiempoActivo,false);
}

//Esta funcion detecta si la nave entro en su area
void AObstaculoLaser::OnLaserOverlap(AActor* OverlappedActor, AActor* OtherActor)
{
	if (!bActivo || !OtherActor || OtherActor == this)
	{
		return;
	}

	AplicarDanio(OtherActor);

	//no se desactiva el laser al colisionar, solo se aplica el daño, el laser se activa y desactiva con su timer
	//el asteroide se activa porque choca
}


// Controla el comportamiento interno del laser, no es para que aparezca en el mapa cada cierto tiempo y en x posicion
void AObstaculoLaser::CambiarEstadoLaser()
{
	if (bActivo)
	{
		DesactivarObstaculo();

		GetWorldTimerManager().SetTimer(TimerHandle_CambiarEstadoLaser,this,&AObstaculoLaser::CambiarEstadoLaser,TiempoInactivo,false);
	}
	else
	{
		ActivarObstaculo();

		GetWorldTimerManager().SetTimer(TimerHandle_CambiarEstadoLaser,this,&AObstaculoLaser::CambiarEstadoLaser,TiempoActivo,false);
	}
}