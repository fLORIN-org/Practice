#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PaperHero.generated.h"

class UPaperFlipbook;
class UPaperFlipbookComponent;
class UCameraComponent;
class USpringArmComponent;
class UHealthComponent;
class UInputAction;
class UInputMappingContext;
struct FInputActionValue;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCoinsChanged, int32, NewCoins);

UCLASS()
class PAPERPRACTICE_API APaperHero : public ACharacter
{
    GENERATED_BODY()
public:
    APaperHero();
    virtual void Tick(float DeltaSeconds) override;
    virtual void Landed(const FHitResult& Hit) override;
    virtual void OnConstruction(const FTransform& Transform) override;
    virtual void PossessedBy(AController* NewController) override;
    virtual void PawnClientRestart() override;
    UFUNCTION(BlueprintCallable, Category="Score") void AddCoins(int32 Amount);
    UFUNCTION(BlueprintPure, Category="Score") int32 GetCoins() const { return Coins; }
    UPROPERTY(BlueprintAssignable, Category="Score") FOnCoinsChanged OnCoinsChanged;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Health") TObjectPtr<UHealthComponent> Health;
protected:
    virtual void BeginPlay() override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Paper") TObjectPtr<UPaperFlipbookComponent> Flipbook;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera") TObjectPtr<USpringArmComponent> CameraBoom;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera") TObjectPtr<UCameraComponent> SideViewCamera;
    UPROPERTY(EditDefaultsOnly, Category="Anim") TObjectPtr<UPaperFlipbook> IdleFlipbook;
    UPROPERTY(EditDefaultsOnly, Category="Anim") TObjectPtr<UPaperFlipbook> RunFlipbook;
    UPROPERTY(EditDefaultsOnly, Category="Anim") TObjectPtr<UPaperFlipbook> JumpFlipbook;
    UPROPERTY(EditDefaultsOnly, Category="Anim") TObjectPtr<UPaperFlipbook> FallFlipbook;
    UPROPERTY(EditDefaultsOnly, Category="Anim") TObjectPtr<UPaperFlipbook> DeathFlipbook;
    UPROPERTY(EditDefaultsOnly, Category="Anim") TObjectPtr<UPaperFlipbook> AttackFlipbook;
    UPROPERTY(EditDefaultsOnly, Category="Input") TObjectPtr<UInputAction> MoveAction;
    UPROPERTY(EditDefaultsOnly, Category="Input") TObjectPtr<UInputAction> JumpAction;
    UPROPERTY(EditDefaultsOnly, Category="Input") TObjectPtr<UInputMappingContext> DefaultContext;
    UPROPERTY(EditAnywhere, Category="Movement", meta=(ClampMin="0")) float CoyoteTime = 0.12f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Score") int32 Coins = 0;
private:
    UPROPERTY(Transient) TObjectPtr<UInputMappingContext> RuntimeContext;
    UPROPERTY(Transient) TObjectPtr<UInputAction> RuntimeMove;
    UPROPERTY(Transient) TObjectPtr<UInputAction> RuntimeJump;
    void EnsureInput();
    void ApplyMapping();
    void MoveHorizontal(const FInputActionValue& Value);
    void StartJump();
    void EndJump();
    void Attack();
    void RestartLevel();
    float NextAttackTime = 0.f;
    float AttackEndTime = 0.f;
    void UpdateAnimation();
    UFUNCTION() void HandleDied(AActor* DeadActor);
    float LastGrounded = -100.f;
    bool bJumpUsed = false;
    bool bDead = false;
};
