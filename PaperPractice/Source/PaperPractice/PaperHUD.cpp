#include "PaperHUD.h"
#include "PaperHero.h"
#include "HealthComponent.h"
#include "PaperPlayerController.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"

void UPaperHUD::NativeConstruct()
{
    Super::NativeConstruct();
    if (PauseButton) PauseButton->OnClicked.AddUniqueDynamic(this, &UPaperHUD::PauseClicked);
    BindHero(Cast<APaperHero>(GetOwningPlayerPawn()));
}
void UPaperHUD::NativeDestruct()
{
    BindHero(nullptr);
    if (PauseButton) PauseButton->OnClicked.RemoveDynamic(this, &UPaperHUD::PauseClicked);
    Super::NativeDestruct();
}
void UPaperHUD::BindHero(APaperHero* Hero)
{
    if (APaperHero* Old = BoundHero.Get())
    {
        Old->Health->OnHealthChanged.RemoveDynamic(this, &UPaperHUD::UpdateHealth);
        Old->OnCoinsChanged.RemoveDynamic(this, &UPaperHUD::UpdateScore);
    }
    BoundHero = Hero;
    if (Hero)
    {
        Hero->Health->OnHealthChanged.AddUniqueDynamic(this, &UPaperHUD::UpdateHealth);
        Hero->OnCoinsChanged.AddUniqueDynamic(this, &UPaperHUD::UpdateScore);
        UpdateHealth(Hero->Health->GetCurrentHealth(), Hero->Health->GetMaxHealth());
        UpdateScore(Hero->GetCoins());
    }
}
void UPaperHUD::UpdateHealth(float NewHealth, float MaxHealth)
{
    if (HealthBar) HealthBar->SetPercent(NewHealth / FMath::Max(MaxHealth, 1.f));
    if (HealthText) HealthText->SetText(FText::FromString(FString::Printf(TEXT("HP: %d / %d"), FMath::RoundToInt(NewHealth), FMath::RoundToInt(MaxHealth))));
}
void UPaperHUD::UpdateScore(int32 NewCoins)
{
    if (ScoreText) ScoreText->SetText(FText::FromString(FString::Printf(TEXT("Coins: %d"), NewCoins)));
}
void UPaperHUD::PauseClicked()
{
    if (APaperPlayerController* PC = Cast<APaperPlayerController>(GetOwningPlayer())) PC->TogglePause();
}
