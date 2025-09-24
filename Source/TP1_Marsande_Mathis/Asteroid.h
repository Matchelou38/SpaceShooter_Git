#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "Asteroid.generated.h"

UCLASS()
class TP1_MARSANDE_MATHIS_API AAsteroid : public AActor
{
	GENERATED_BODY()

public:
	AAsteroid();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Asteroid")
	float Speed;

	FVector Direction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Asteroid")
	int32 HitsRequired;

	void TakeHit();

	UFUNCTION()
	void OnOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
				   UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
				   bool bFromSweep, const FHitResult &SweepResult);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Collision")
	UBoxComponent* CollisionBox;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Mesh")
	UStaticMeshComponent* AsteroidMesh;
};
