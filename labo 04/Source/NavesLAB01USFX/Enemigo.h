// NavesUSFX_012026 - Clase base Enemigo
// Lab04: la ruta del enemigo ahora se guarda en el contenedor propio TLista.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TLista.h"          // contenedor Lista con templates (Lab04)
#include "Enemigo.generated.h"

class UStaticMeshComponent;

UCLASS()
class NAVESUSFX_012026_API AEnemigo : public AActor
{
	GENERATED_BODY()

public:
	AEnemigo();

	UStaticMeshComponent* MallaEnemigo;

	float VelocidadMovimiento = 100.0f;

	FVector WorldLimitesMin = FVector(-1000, -1000, 0);
	FVector WorldLimitesMax = FVector(1000, 1000, 0);

public:
	// CAMINO almacenado en nuestra LISTA propia (no en TArray)
	TLista<FVector> Camino;

	int32 IndicePuntoRutaActual = 0;

	FVector PosicionInicial;
	float Tolerancia = 50.0f;

	float TiempoAcumulado = 0.0f;

public:
	bool bMovimientoAutonomo = false;
	FVector PosicionDestinoGameMode;

	// El GameMode usa esto para inyectar el camino generado con los bloques
	void EstablecerCamino(const TLista<FVector>& NuevoCamino);

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

	void Mover(float DeltaTime);

	virtual void CargarRuta();
};
