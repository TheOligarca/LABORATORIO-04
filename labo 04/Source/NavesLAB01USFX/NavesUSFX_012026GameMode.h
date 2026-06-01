// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TLista.h"       // contenedor Lista (Lab04)
#include "NavesUSFX_012026GameMode.generated.h"

class AEnemigo;
class ABloque;
class APawn;

UCLASS(MinimalAPI)
class ANavesUSFX_012026GameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ANavesUSFX_012026GameMode();

	virtual void BeginPlay() override;

	// --- Lab04: contenedores propios (TLista) ---
	TLista<ABloque*> ListaBloques;   // bloques que forman el escenario
	TLista<FVector>  Camino;         // waypoints generados a partir de los bloques

	void ConstruirEscenarioYCamino();

	TLista<AEnemigo*> ListaEnemigos;

	float TamanoBloque = 100.0f; // separacion entre bloques
};
