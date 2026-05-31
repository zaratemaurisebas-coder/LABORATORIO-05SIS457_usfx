#include "NavesUSFXGameModeFacade.h"
#include "LevelDirector.h"
#include "Engine/World.h"

void UNavesUSFXGameModeFacade::InicializarJuego(UWorld* World)
{
	if (!World)
	{
		return;
	}

	LevelDirectorInstancia = CrearLevelDirector(World);

	if (LevelDirectorInstancia)
	{
		UE_LOG(LogTemp, Warning, TEXT("GameModeFacade: LevelDirector creado correctamente."));
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("GameModeFacade: No se pudo crear el LevelDirector."));
	}
}

ALevelDirector* UNavesUSFXGameModeFacade::CrearLevelDirector(UWorld* World)
{
	if (!World)
	{
		return nullptr;
	}

	return World->SpawnActor<ALevelDirector>(
		ALevelDirector::StaticClass(),
		FVector::ZeroVector,
		FRotator::ZeroRotator
	);
}
