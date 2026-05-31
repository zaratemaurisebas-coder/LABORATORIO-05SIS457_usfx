
#include "ObstaculoAsteroide.h"
#include "UObject/ConstructorHelpers.h"


AObstaculoAsteroide::AObstaculoAsteroide()
{
	// El asteroide si usa Tick para su movimiento y rotacion
	PrimaryActorTick.bCanEverTick = true;

	MeshAsteroide = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshAsteroide"));
	RootComponent = MeshAsteroide;


	static ConstructorHelpers::FObjectFinder<UStaticMesh> AsteroideMesh(
		TEXT("/Game/StarterContent/Props/SM_Rock.SM_Rock")
	);

	if (AsteroideMesh.Succeeded())
	{
		MeshAsteroide->SetStaticMesh(AsteroideMesh.Object);
	}

	MeshAsteroide->SetGenerateOverlapEvents(true);
	MeshAsteroide->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

	VelocidadCaida = 600.0f;
	VelocidadRotacion = FRotator(0.0f, 90.0f, 45.0f);
}

void AObstaculoAsteroide::BeginPlay()
{
	Super::BeginPlay();

	OnActorBeginOverlap.AddDynamic(this, &AObstaculoAsteroide::OnAsteroideOverlap);
}

void AObstaculoAsteroide::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bActivo)
	{
		return;
	}

	FVector NuevaUbicacion = GetActorLocation();
	NuevaUbicacion.Z -= VelocidadCaida * DeltaTime;
	SetActorLocation(NuevaUbicacion);

	FRotator NuevaRotacion = GetActorRotation();
	NuevaRotacion += VelocidadRotacion * DeltaTime;
	SetActorRotation(NuevaRotacion);
}

void AObstaculoAsteroide::OnAsteroideOverlap(AActor* OverlappedActor, AActor* OtherActor)
{
	if (!OtherActor || OtherActor == this || !bActivo)
	{
		return;
	}

	AplicarDanio(OtherActor);

	DesactivarObstaculo();
}