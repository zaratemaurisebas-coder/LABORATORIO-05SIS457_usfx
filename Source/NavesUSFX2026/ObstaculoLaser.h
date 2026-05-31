#pragma once

#include "CoreMinimal.h"
#include "ObstaculoEspacial.h"
#include "ObstaculoLaser.generated.h"

class UBoxComponent;
class UStaticMeshComponent;

UCLASS()
class NAVESUSFX2026_API AObstaculoLaser : public AObstaculoEspacial
{
	GENERATED_BODY()

public:
	AObstaculoLaser();

protected:
	virtual void BeginPlay() override;

	// Zona alargada que representa el area peligrosa del laser
	UPROPERTY(VisibleAnywhere, Category = "Laser")
	UBoxComponent* ZonaLaser;

	UPROPERTY(VisibleAnywhere, Category = "Laser")
	UStaticMeshComponent* MeshLaser;

	FTimerHandle TimerHandle_CambiarEstadoLaser;

	UPROPERTY(EditAnywhere, Category = "Laser")
	float TiempoActivo;

	UPROPERTY(EditAnywhere, Category = "Laser")
	float TiempoInactivo;

	void CambiarEstadoLaser();

	// Se ejecuta cuando algo entra en contacto con el laser
	UFUNCTION()
	void OnLaserOverlap(AActor* OverlappedActor, AActor* OtherActor);
};