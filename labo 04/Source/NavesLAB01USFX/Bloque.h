// NavesUSFX_012026 - Laboratorio 04
// Bloque: pieza del escenario (cubo) que forma el camino transitable.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Bloque.generated.h"

class UStaticMeshComponent;

UCLASS()
class NAVESUSFX_012026_API ABloque : public AActor
{
	GENERATED_BODY()

public:
	ABloque();

	UStaticMeshComponent* MallaBloque;
};
