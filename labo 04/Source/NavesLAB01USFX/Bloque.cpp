// NavesUSFX_012026 - Laboratorio 04

#include "Bloque.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

ABloque::ABloque()
{
	PrimaryActorTick.bCanEverTick = false;

	MallaBloque = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaBloque"));
	RootComponent = MallaBloque;

	// Cubo del Starter Content (requiere Starter Content en el proyecto)
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaAsset(
		TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Cube.Shape_Cube'"));

	if (MallaAsset.Succeeded())
	{
		MallaBloque->SetStaticMesh(MallaAsset.Object);
	}

	// Colision activada: el jugador puede caminar encima del bloque
	MallaBloque->SetCollisionProfileName(TEXT("BlockAll"));
}
