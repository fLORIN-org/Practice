#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HealthComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHealthChanged, float, NewHealth, float, MaxHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDied, AActor*, DeadActor);

UCLASS(ClassGroup=(Paper), meta=(BlueprintSpawnableComponent))
class PAPERPRACTICE_API UHealthComponent : public UActorComponent
{
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintAssignable, Category="Health") FOnHealthChanged OnHealthChanged;
    UPROPERTY(BlueprintAssignable, Category="Health") FOnDied OnDied;
    UFUNCTION(BlueprintCallable, Category="Health") void ApplyDamage(float Amount);
    UFUNCTION(BlueprintCallable, Category="Health") void Heal(float Amount);
    UFUNCTION(BlueprintPure, Category="Health") float GetHealthPercent() const { return CurrentHealth / FMath::Max(MaxHealth, 1.f); }
    UFUNCTION(BlueprintPure, Category="Health") float GetCurrentHealth() const { return CurrentHealth; }
    UFUNCTION(BlueprintPure, Category="Health") float GetMaxHealth() const { return MaxHealth; }
    UFUNCTION(BlueprintPure, Category="Health") bool IsAlive() const { return CurrentHealth > 0.f; }
protected:
    virtual void BeginPlay() override;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Health", meta=(ClampMin="1")) float MaxHealth = 100.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Health") float CurrentHealth = 100.f;
};
