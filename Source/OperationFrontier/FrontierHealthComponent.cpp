#include "FrontierHealthComponent.h"

UFrontierHealthComponent::UFrontierHealthComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

float UFrontierHealthComponent::ApplyDamage(float DamageAmount)
{
    if (DamageAmount <= 0.0f || !IsAlive())
    {
        return 0.0f;
    }

    const float PreviousHealth = CurrentHealth;
    CurrentHealth = FMath::Clamp(CurrentHealth - DamageAmount, 0.0f, MaximumHealth);
    const float AppliedDamage = PreviousHealth - CurrentHealth;

    if (AppliedDamage > 0.0f)
    {
        OnHealthChanged.Broadcast(CurrentHealth, MaximumHealth);
    }

    if (CurrentHealth <= 0.0f && !bDeathEventSent)
    {
        bDeathEventSent = true;
        OnDeath.Broadcast();
    }

    return AppliedDamage;
}

float UFrontierHealthComponent::Heal(float HealAmount)
{
    if (HealAmount <= 0.0f || !IsAlive())
    {
        return 0.0f;
    }

    const float PreviousHealth = CurrentHealth;
    CurrentHealth = FMath::Clamp(CurrentHealth + HealAmount, 0.0f, MaximumHealth);
    const float RestoredHealth = CurrentHealth - PreviousHealth;

    if (RestoredHealth > 0.0f)
    {
        OnHealthChanged.Broadcast(CurrentHealth, MaximumHealth);
    }

    return RestoredHealth;
}
