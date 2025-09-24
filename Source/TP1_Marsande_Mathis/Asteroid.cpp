#include "Asteroid.h"
#include "Projectile.h"
#include "PlayerShip.h"
#include "Kismet/GameplayStatics.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"

AAsteroid::AAsteroid()
{
    PrimaryActorTick.bCanEverTick = true;
    CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
    RootComponent = CollisionBox;
    CollisionBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    CollisionBox->SetCollisionObjectType(ECC_WorldDynamic);
    CollisionBox->SetCollisionResponseToAllChannels(ECR_Overlap);
    CollisionBox->SetGenerateOverlapEvents(true);
    AsteroidMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("AsteroidMesh"));
    AsteroidMesh->SetupAttachment(RootComponent);
    CollisionBox->OnComponentBeginOverlap.AddDynamic(this, &AAsteroid::OnOverlap);
}

void AAsteroid::BeginPlay()
{
    Super::BeginPlay();
    HitsRequired = FMath::RandRange(1, 3);
    Speed = FMath::RandRange(100.f, 300.f);
    float Angle = FMath::RandRange(-PI, PI);
    Direction = FVector(FMath::Cos(Angle), FMath::Sin(Angle), 0.f);
    Direction.Normalize();
}

void AAsteroid::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    SetActorLocation(GetActorLocation() + Direction * Speed * DeltaTime);
}

void AAsteroid::TakeHit()
{
    HitsRequired--;
    if (HitsRequired <= 0)
    {
        APlayerShip* PlayerShip = Cast<APlayerShip>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
        if (PlayerShip)
        {
            PlayerShip->CallFunctionByNameWithArguments(TEXT("AddScore 1"), *GLog, nullptr, true);
        }
        Destroy();
    }
}

void AAsteroid::OnOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
                          UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
                          bool bFromSweep, const FHitResult &SweepResult)
{
    if (AProjectile* Projectile = Cast<AProjectile>(OtherActor))
    {
        TakeHit();  
        Projectile->Destroy();
    }
    else if (APlayerShip* PlayerShip = Cast<APlayerShip>(OtherActor))
    {
        PlayerShip->CallFunctionByNameWithArguments(TEXT("LoseLife"), *GLog, nullptr, true);

        Destroy();

    }
}