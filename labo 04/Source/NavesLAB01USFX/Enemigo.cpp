// NavesUSFX_012026 - Clase base Enemigo (Lab04: usa el contenedor TLista)

#include "Enemigo.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

AEnemigo::AEnemigo()
{
	PrimaryActorTick.bCanEverTick = true;

	MallaEnemigo = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaEnemigo"));
	RootComponent = MallaEnemigo;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaAsset(
		TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Torus.Shape_Torus'"));

	if (MallaAsset.Succeeded())
	{
		MallaEnemigo->SetStaticMesh(MallaAsset.Object);
	}
}

void AEnemigo::BeginPlay()
{
	Super::BeginPlay();

	// Si el GameMode aun no le dio un camino, genera uno propio
	if (Camino.EstaVacia())
	{
		CargarRuta();
	}
}

void AEnemigo::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	Mover(DeltaTime);
}

// El GameMode inyecta el camino construido a partir de los bloques
void AEnemigo::EstablecerCamino(const TLista<FVector>& NuevoCamino)
{
	Camino = NuevoCamino;        // usa el operator= de TLista
	IndicePuntoRutaActual = 0;
	bMovimientoAutonomo = true;
}

// Genera un camino propio (10 waypoints aleatorios) usando la LISTA
void AEnemigo::CargarRuta()
{
	PosicionInicial = GetActorLocation();
	Camino.Limpiar();

	Camino.Agregar(PosicionInicial);

	for (int32 i = 0; i < 10; i++)
	{
		float X = FMath::RandRange(WorldLimitesMin.X, WorldLimitesMax.X);
		float Y = FMath::RandRange(WorldLimitesMin.Y, WorldLimitesMax.Y);
		Camino.Agregar(FVector(X, Y, PosicionInicial.Z));
	}

	IndicePuntoRutaActual = 1;
}

// Movimiento: recorre el CAMINO guardado en la TLista
void AEnemigo::Mover(float DeltaTime)
{
	if (!bMovimientoAutonomo)
	{
		// Modo controlado por el GameMode: ir a un destino fijo
		FVector PosicionActual = GetActorLocation();
		float Distancia = FVector::Dist(PosicionActual, PosicionDestinoGameMode);

		if (Distancia <= Tolerancia)
		{
			return;
		}
		FVector Direccion = (PosicionDestinoGameMode - PosicionActual).GetSafeNormal();
		SetActorLocation(PosicionActual + Direccion * VelocidadMovimiento * DeltaTime);
	}
	else if (Camino.Tamano() > 1)
	{
		// Modo autonomo: recorrer la LISTA de waypoints en bucle
		FVector UbicacionActual = GetActorLocation();
		FVector UbicacionDestino = Camino.Obtener(IndicePuntoRutaActual);

		float Distancia = FVector::Dist(UbicacionActual, UbicacionDestino);

		if (Distancia <= Tolerancia)
		{
			IndicePuntoRutaActual++;
			if (IndicePuntoRutaActual >= Camino.Tamano())
			{
				IndicePuntoRutaActual = 0; // volver al inicio del camino
			}
		}
		else
		{
			FVector Direccion = (UbicacionDestino - UbicacionActual).GetSafeNormal();
			SetActorLocation(UbicacionActual + Direccion * VelocidadMovimiento * DeltaTime);
		}
	}
}
