// NavesUSFX_012026 - Enemigo Aereo (ruta zigzag usando TLista)

#include "EnemigoAereo.h"

void AEnemigoAereo::BeginPlay()
{
	Super::BeginPlay();
	CargarRuta();
	bMovimientoAutonomo = true;
}

void AEnemigoAereo::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AEnemigoAereo::CargarRuta()
{
	PosicionInicial = GetActorLocation();
	Camino.Limpiar();

	const float XIzquierda = WorldLimitesMin.X;
	const float XDerecha   = WorldLimitesMax.X;
	const float YInicio    = WorldLimitesMax.Y;

	Camino.Agregar(FVector(YInicio,           XIzquierda, 200.0f));
	Camino.Agregar(FVector(YInicio,           XDerecha,   200.0f));
	Camino.Agregar(FVector(YInicio - 200.0f,  XIzquierda, 200.0f));
	Camino.Agregar(FVector(YInicio - 400.0f,  XDerecha,   200.0f));
	Camino.Agregar(FVector(YInicio - 600.0f,  XIzquierda, 200.0f));
	Camino.Agregar(FVector(YInicio - 800.0f,  XDerecha,   200.0f));
	Camino.Agregar(FVector(YInicio - 1000.0f, XIzquierda, 200.0f));

	IndicePuntoRutaActual = 1;
}
