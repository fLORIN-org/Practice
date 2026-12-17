#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PaperHUD.generated.h"
class UProgressBar;
class UTextBlock;
class UButton;
class APaperHero;
UCLASS()
class PAPERPRACTICE_API UPaperHUD : public UUserWidget
{
    GENERATED_BODY()
public:
    void BindHero(APaperHero* Hero);
protected:
    virtual void NativeConstruct() override;
    virtual void NativeDestruct() override;
    UPROPERTY(meta=(BindWidget)) TObjectPtr<UProgressBar> HealthBar;
    UPROPERTY(meta=(BindWidget)) TObjectPtr<UTextBlock> ScoreText;
    UPROPERTY(meta=(BindWidgetOptional)) TObjectPtr<UTextBlock> HealthText;
    UPROPERTY(meta=(BindWidgetOptional)) TObjectPtr<UButton> PauseButton;
private:
    TWeakObjectPtr<APaperHero> BoundHero;
    UFUNCTION() void UpdateHealth(float NewHealth, float MaxHealth);
    UFUNCTION() void UpdateScore(int32 NewCoins);
    UFUNCTION() void PauseClicked();
};
