#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "InputMappingContext.h"
#include "InputAction.h"
#include "PlayerShip.generated.h"

// Déclaration anticipée de la classe UUserWidget
class UUserWidget;

UCLASS()
class TP1_MARSANDE_MATHIS_API APlayerShip : public APawn
{
    GENERATED_BODY()

public:
    APlayerShip();

protected:
    virtual void BeginPlay() override;
    

public:    
    virtual void Tick(float DeltaTime) override;
    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
    // Note : Les fonctions LoseLife() et AddScore() ont été déplacées vers le Blueprint.

    // Vitesse de déplacement
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
    float Speed;

    // Projectile à tirer
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Shooting")
    TSubclassOf<class AProjectile> ProjectileClass;

    // Fonction pour tirer
    UFUNCTION(BlueprintCallable, Category="Shooting")
    void Fire();

    // Propriétés pour le système d'entrée amélioré
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
    class UInputMappingContext* IMC_Player;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
    class UInputAction* MoveAction;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
    class UInputAction* FireAction;

    // Référence à la classe de HUD Blueprint, à assigner dans l'éditeur
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
    TSubclassOf<class UUserWidget> PlayerHUDClass;

private:
    FVector CurrentVelocity;
    
    // Référence à l'instance du HUD une fois créé
    UPROPERTY()
    UUserWidget* PlayerHUDInstance;
    
    // Nouvelle fonction pour gérer le mouvement avec l'entrée améliorée
    void Move(const FInputActionValue& Value);
};