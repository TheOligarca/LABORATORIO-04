// Copyright Epic Games, Inc. All Rights Reserved.

#include "NavesUSFX_012026GameMode.h"
#include "Enemigo.h"
#include "Bloque.h"
#include "UObject/ConstructorHelpers.h"
#include "Kismet/GameplayStatics.h"

ANavesUSFX_012026GameMode::ANavesUSFX_012026GameMode()
{
	// Personaje de la plantilla (ruta de UE 4.27). Si no existe, se usa el pawn por defecto.
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(
		TEXT("/Game/ThirdPersonCPP/Blueprints/ThirdPersonCharacter"));

	if (PlayerPawnBPClass.Class != nullptr)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}

void ANavesUSFX_012026GameMode::BeginPlay()
{
	Super::BeginPlay();

	UWorld* World = GetWorld();
	if (!World) return;

	// 1) Construir el escenario con bloques y generar el camino (usa TLista)
	ConstruirEscenarioYCamino();

	// 2) Spawnear enemigos y darles el camino generado a partir de los bloques
	for (int32 i = 0; i < 5; i++)
	{
		// Aparecen sobre el primer bloque del camino
		FVector UbicacionSpawn = Camino.EstaVacia()
			? FVector(0, 0, 200)
			: Camino.Obtener(0) + FVector(0, i * 60, 0);

		AEnemigo* NuevoEnemigo = World->SpawnActor<AEnemigo>(
			AEnemigo::StaticClass(), UbicacionSpawn, FRotator::ZeroRotator);

		if (NuevoEnemigo)
		{
			NuevoEnemigo->EstablecerCamino(Camino); // recorre el camino de la Lista
			ListaEnemigos.Agregar(NuevoEnemigo);
			UE_LOG(LogTemp, Warning, TEXT("Enemigo %d sigue el camino de los bloques"), i);
		}
	}

	UE_LOG(LogTemp, Warning, TEXT("Bloques: %d | Waypoints del camino: %d"),
		ListaBloques.Tamano(), Camino.Tamano());
}

// Coloca bloques formando un camino y guarda todo en las TLista
void ANavesUSFX_012026GameMode::ConstruirEscenarioYCamino()
{
	UWorld* World = GetWorld();
	if (!World) return;

	ListaBloques.Limpiar();
	Camino.Limpiar();

	// Definimos un camino en forma de "L": primero en X, luego gira en Y
	TLista<FVector> Posiciones;
	for (int32 x = 0; x < 10; x++)
	{
		Posiciones.Agregar(FVector(x * TamanoBloque, 0, 0));
	}
	for (int32 y = 1; y < 8; y++)
	{
		Posiciones.Agregar(FVector(9 * TamanoBloque, y * TamanoBloque, 0));
	}

	// Spawnear un bloque por cada posicion del camino
	for (int32 i = 0; i < Posiciones.Tamano(); i++)
	{
		FVector Pos = Posiciones.Obtener(i);

		ABloque* NuevoBloque = World->SpawnActor<ABloque>(
			ABloque::StaticClass(), Pos, FRotator::ZeroRotator);

		if (NuevoBloque)
		{
			ListaBloques.Agregar(NuevoBloque); // guardar el bloque en la Lista

			// El camino son los centros de los bloques, elevados para que el
			// enemigo "vuele" justo encima del bloque
			Camino.Agregar(Pos + FVector(0, 0, 150));
		}
	}
}
