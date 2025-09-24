#include "PlayerShip.h"
#include "GameFramework/PlayerController.h"
#include "Projectile.h"
#include "Engine/World.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Camera/CameraComponent.h"
#include "Camera/CameraActor.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"

APlayerShip::APlayerShip()
{
    PrimaryActorTick.bCanEverTick = true;
    Speed = 600.f;
    // Les variables Lives et Score ne sont plus dans le code C++.
}

void APlayerShip::BeginPlay()
{
    Super::BeginPlay();
    
    // Ajoute le contexte de mapping d'entrée au joueur au début du jeu
    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
        {
            Subsystem->AddMappingContext(IMC_Player, 0);
        }
    }
    
    // Crée et affiche le HUD si la classe est définie dans l'éditeur
    if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
    {
        if (PlayerHUDClass)
        {
            PlayerHUDInstance = CreateWidget<UUserWidget>(PlayerController, PlayerHUDClass);
            if (PlayerHUDInstance)
            {
                PlayerHUDInstance->AddToViewport();
                // La mise à jour du HUD se fera via la logique Blueprint.
            }
        }
    }
}

void APlayerShip::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    
    if(!CurrentVelocity.IsZero())
    {
        FVector NewLocation = GetActorLocation() + (CurrentVelocity * DeltaTime);

        APlayerController* PC = Cast<APlayerController>(GetController());
        if (PC)
        {
            ACameraActor* CameraActor = Cast<ACameraActor>(PC->GetViewTarget());
            if (CameraActor && CameraActor->GetCameraComponent()->ProjectionMode == ECameraProjectionMode::Type::Orthographic)
            {
                float OrthoWidth = CameraActor->GetCameraComponent()->OrthoWidth;
                float AspectRatio = CameraActor->GetCameraComponent()->AspectRatio;

                float CameraHalfWidth = OrthoWidth / 2.0f;
                float CameraHalfHeight = (OrthoWidth / AspectRatio) / 2.0f;

                FVector CameraLocation = CameraActor->GetActorLocation();
                FVector ActorOrigin;
                FVector ActorBoxExtent;
                
                GetActorBounds(true, ActorOrigin, ActorBoxExtent);

                float HalfPlayerWidth = ActorBoxExtent.Y;
                float HalfPlayerHeight = ActorBoxExtent.X;

                float MinX = CameraLocation.X - CameraHalfHeight + HalfPlayerHeight;
                float MaxX = CameraLocation.X + CameraHalfHeight - HalfPlayerHeight;
                float MinY = CameraLocation.Y - CameraHalfWidth + HalfPlayerWidth;
                float MaxY = CameraLocation.Y + CameraHalfWidth - HalfPlayerWidth;

                NewLocation.X = FMath::Clamp(NewLocation.X, MinX, MaxX);
                NewLocation.Y = FMath::Clamp(NewLocation.Y, MinY, MaxY);
            }
        }
        
        SetActorLocation(NewLocation);
    }
}

void APlayerShip::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    
    if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        if (MoveAction)
        {
            EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &APlayerShip::Move);
        }

        if (FireAction)
        {
            EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Started, this, &APlayerShip::Fire);
        }
    }
}

void APlayerShip::Move(const FInputActionValue& Value)
{
    FVector2D MovementVector = Value.Get<FVector2D>();
    CurrentVelocity.Y = MovementVector.X * Speed;
    CurrentVelocity.X = MovementVector.Y * Speed;
}

void APlayerShip::Fire()
{
    if(ProjectileClass)
    {
        FVector SpawnLocation = GetActorLocation() + FVector(50.f,0,0);
        FRotator SpawnRotation = FRotator::ZeroRotator;
        GetWorld()->SpawnActor<AProjectile>(ProjectileClass, SpawnLocation, SpawnRotation);
    }
}
// Ces fonctions ont été supprimées du C++ et doivent être implémentées en Blueprint.
// void APlayerShip::LoseLife() {}
// void APlayerShip::AddScore(int Points) {}