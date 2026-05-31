#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ObstaculoInterface.h"
#include "ObstaculoEspacial.generated.h"

UCLASS()
class NAVESUSFX2026_API AObstaculoEspacial : public AActor, public IObstaculoInterface
{
	GENERATED_BODY()

public:
	AObstaculoEspacial();

protected:
	virtual void BeginPlay() override;

	// Daño general que puede causar el obstáculo.
	UPROPERTY(EditAnywhere, Category = "Obstaculo")
	float Danio;

	// Sirve para activar o desactivar el obstáculo sin destruirlo.
	UPROPERTY(EditAnywhere, Category = "Obstaculo")
	bool bActivo;

public:
	// Funciones de la interfaz
	virtual void ActivarObstaculo() override;
	virtual void DesactivarObstaculo() override;
	virtual void AplicarDanio(AActor* ActorAfectado) override;
};