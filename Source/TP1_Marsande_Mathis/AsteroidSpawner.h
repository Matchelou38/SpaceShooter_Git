#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Asteroid.h"
#include "AsteroidSpawner.generated.h"

UCLASS()
class TP1_MARSANDE_MATHIS_API AAsteroidSpawner : public AActor
{
	GENERATED_BODY()

public:
	AAsteroidSpawner();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, Category = "Spawning")
	TSubclassOf<AAsteroid> AsteroidClass;

	UPROPERTY(EditAnywhere, Category = "Spawning")
	float SpawnIntervalMin;

	UPROPERTY(EditAnywhere, Category = "Spawning")
	float SpawnIntervalMax;

	// Nouvelle propriété pour la distance de spawn autour du joueur
	UPROPERTY(EditAnywhere, Category = "Spawning")
	float SpawnDistance;

private:
	float TimeToNextSpawn;
    
	// Fonction pour le spawn
	void SpawnAsteroid();

	// Fonction d'aide pour générer une position de spawn aléatoire
	FVector GenerateRandomSpawnLocation() const;
};
