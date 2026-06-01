// NavesUSFX_012026 - Enemigo Aereo (ruta en zigzag)

#pragma once

#include "CoreMinimal.h"
#include "Enemigo.h"
#include "EnemigoAereo.generated.h"

UCLASS()
class NAVESUSFX_012026_API AEnemigoAereo : public AEnemigo
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

	// Sobrescribe la ruta para hacer un patron en zigzag
	void CargarRuta() override;
};
