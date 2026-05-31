#pragma once

#include "CoreMinimal.h"
#include "ObstaculoEspacial.h"
#include "ObstaculoAsteroide.generated.h"

UCLASS()
class NAVESUSFX2026_API AObstaculoAsteroide : public AObstaculoEspacial
{
	GENERATED_BODY()

public:
	AObstaculoAsteroide();

protected:
	virtual void BeginPlay() override;

	// Malla propia del asteroide.
	UPROPERTY(VisibleAnywhere, Category = "Asteroide")
	UStaticMeshComponent* MeshAsteroide;

	// Velocidad con la que cae el asteroide.
	UPROPERTY(EditAnywhere, Category = "Asteroide")
	float VelocidadCaida;

	// Rotación para que no caiga estático.
	UPROPERTY(EditAnywhere, Category = "Asteroide")
	FRotator VelocidadRotacion;

	// Detecta el choque con el jugador u otros actores.
	UFUNCTION()
	void OnAsteroideOverlap(AActor* OverlappedActor, AActor* OtherActor);

public:
	virtual void Tick(float DeltaTime) override;
};