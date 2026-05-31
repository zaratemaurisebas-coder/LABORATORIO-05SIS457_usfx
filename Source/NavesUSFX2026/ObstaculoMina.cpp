#include "ObstaculoMina.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"
#include "UObject/ConstructorHelpers.h"

AObstaculoMina::AObstaculoMina()
{
	PrimaryActorTick.bCanEverTick = false;

	ZonaExplosion = CreateDefaultSubobject<USphereComponent>(TEXT("ZonaExplosion"));
	RootComponent = ZonaExplosion;

	// Radio de detección de la mina.
	ZonaExplosion->SetSphereRadius(180.0f);
	ZonaExplosion->SetGenerateOverlapEvents(true);
	ZonaExplosion->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	ZonaExplosion->SetCollisionResponseToAllChannels(ECR_Overlap);

	MeshMina = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshMina"));
	MeshMina->SetupAttachment(RootComponent);
	MeshMina->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> MinaMesh(
		TEXT("/Game/StarterContent/Shapes/Shape_Sphere.Shape_Sphere")
	);

	if (MinaMesh.Succeeded())
	{
		MeshMina->SetStaticMesh(MinaMesh.Object);
	}

	MeshMina->SetRelativeScale3D(FVector(0.8f, 0.8f, 0.8f));

	Danio = 25.0f;
}

void AObstaculoMina::BeginPlay()
{
	Super::BeginPlay();

	OnActorBeginOverlap.AddDynamic(this, &AObstaculoMina::OnMinaOverlap);
}

void AObstaculoMina::OnMinaOverlap(AActor* OverlappedActor, AActor* OtherActor)
{
	if (!bActivo || !OtherActor || OtherActor == this)
	{
		return;
	}

	AplicarDanio(OtherActor);

	// La mina es de un solo uso explota y queda desactivada
	DesactivarObstaculo();
}