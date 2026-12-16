#include "HealthComponent.h"
void UHealthComponent::BeginPlay()
{
    Super::BeginPlay();
    CurrentHealth = FMath::Max(MaxHealth, 1.f);
    OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
}
void UHealthComponent::ApplyDamage(float Amount)
{
    if (!IsAlive() || Amount <= 0.f) return;
    CurrentHealth = FMath::Max(0.f, CurrentHealth - Amount);
    OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
    if (!IsAlive()) OnDied.Broadcast(GetOwner());
}
void UHealthComponent::Heal(float Amount)
{
    if (!IsAlive() || Amount <= 0.f) return;
    CurrentHealth = FMath::Min(MaxHealth, CurrentHealth + Amount);
    OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
}
