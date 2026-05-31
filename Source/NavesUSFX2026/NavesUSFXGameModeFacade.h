#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "NavesUSFXGameModeFacade.generated.h"

class ALevelDirector;

// Facade: el GameMode solo habla con esta clase para arrancar el nivel.
UCLASS()
class NAVESUSFX2026_API UNavesUSFXGameModeFacade : public UObject
{
	GENERATED_BODY()

public:

	// Crea el LevelDirector y deja que el arranque del juego siga su flujo normal.
	void InicializarJuego(UWorld* World);

private:

	// Encapsula el spawn del director en el origen del mundo.
	ALevelDirector* CrearLevelDirector(UWorld* World);

	UPROPERTY()
	ALevelDirector* LevelDirectorInstancia;
};
