#pragma once

#include "CoreMinimal.h"
#include "ObstaculoEspacial.h"
#include "ObstaculoMina.generated.h"

class UStaticMeshComponent;
class USphereComponent;

UCLASS()
class NAVESUSFX2026_API AObstaculoMina : public AObstaculoEspacial
{
	GENERATED_BODY()

public:
	AObstaculoMina();

protected:
	virtual void BeginPlay() override;

	// Malla visible de la mina.
	UPROPERTY(VisibleAnywhere, Category = "Mina")
	UStaticMeshComponent* MeshMina;

	// Área que detecta si la nave se acerca o toca la mina.
	UPROPERTY(VisibleAnywhere, Category = "Mina")
	USphereComponent* ZonaExplosion;

	// Se ejecuta cuando la nave entra en la zona de la mina.
	UFUNCTION()
	void OnMinaOverlap(AActor* OverlappedActor, AActor* OtherActor);
};