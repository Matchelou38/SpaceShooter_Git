#include "AsteroidSpawner.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "PlayerShip.h"

AAsteroidSpawner::AAsteroidSpawner()
{
    PrimaryActorTick.bCanEverTick = true;
    // Diminuez les valeurs ici pour un spawn plus rapide
    SpawnIntervalMin = 0.5f; 
    SpawnIntervalMax = 1.5f; 
    // Définir une distance de spawn par défaut
    SpawnDistance = 1500.f;
}

void AAsteroidSpawner::BeginPlay()
{
    Super::BeginPlay();
    // Utiliser un timer pour une meilleure gestion du spawn
    TimeToNextSpawn = FMath::RandRange(SpawnIntervalMin, SpawnIntervalMax);
}

void AAsteroidSpawner::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    TimeToNextSpawn -= DeltaTime;
    if (TimeToNextSpawn <= 0.f)
    {
        SpawnAsteroid();
        TimeToNextSpawn = FMath::RandRange(SpawnIntervalMin, SpawnIntervalMax);
    }
}

void AAsteroidSpawner::SpawnAsteroid()
{
    if (!AsteroidClass) return;

    // On s'assure que le joueur existe
    APlayerShip* PlayerShip = Cast<APlayerShip>(UGameplayStatics::GetPlayerPawn(this, 0));
    if (!PlayerShip) return;

    // Générer une position de spawn aléatoire
    FVector SpawnLocation = GenerateRandomSpawnLocation();
    
    // Assurer que le spawn se fait sur le même plan que le joueur (Z=0)
    SpawnLocation.Z = PlayerShip->GetActorLocation().Z;

    // Spawn de l'astéroïde
    FRotator SpawnRotation = FRotator::ZeroRotator;
    AAsteroid* NewAsteroid = GetWorld()->SpawnActor<AAsteroid>(AsteroidClass, SpawnLocation, SpawnRotation);

    if (NewAsteroid)
    {
        // On définit la direction de l'astéroïde vers la position du joueur
        NewAsteroid->Direction = (PlayerShip->GetActorLocation() - SpawnLocation).GetSafeNormal();
    }
}

FVector AAsteroidSpawner::GenerateRandomSpawnLocation() const
{
    // On récupère la position du joueur pour s'y centrer
    APlayerShip* PlayerShip = Cast<APlayerShip>(UGameplayStatics::GetPlayerPawn(this, 0));
    FVector PlayerLocation = PlayerShip ? PlayerShip->GetActorLocation() : FVector::ZeroVector;

    // On génère un angle aléatoire entre 0 et 360 degrés
    float Angle = FMath::RandRange(0.f, 360.f);
    float AngleRadians = FMath::DegreesToRadians(Angle);

    // On calcule la position sur un cercle autour du joueur
    float X = PlayerLocation.X + FMath::Cos(AngleRadians) * SpawnDistance;
    float Y = PlayerLocation.Y + FMath::Sin(AngleRadians) * SpawnDistance;
    
    return FVector(X, Y, PlayerLocation.Z);
}
