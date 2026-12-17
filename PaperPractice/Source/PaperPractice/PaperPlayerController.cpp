#include "PaperPlayerController.h"
#include "PaperHUD.h"
#include "PaperHero.h"
#include "Components/InputComponent.h"
#include "InputCoreTypes.h"
#include "Kismet/GameplayStatics.h"
void APaperPlayerController::BeginPlay()
{
    Super::BeginPlay();
    bShowMouseCursor = true;
    SetInputMode(FInputModeGameAndUI());
    if (UClass* HUDClass = LoadClass<UPaperHUD>(nullptr, TEXT("/Game/Blueprints/WBP_HUD.WBP_HUD_C"), nullptr, LOAD_NoWarn))
    {
        PracticeHUD = CreateWidget<UPaperHUD>(this, HUDClass);
        if (PracticeHUD) { PracticeHUD->AddToViewport(); PracticeHUD->BindHero(Cast<APaperHero>(GetPawn())); }
    }
}
void APaperPlayerController::SetupInputComponent()
{
    Super::SetupInputComponent();
    InputComponent->BindKey(EKeys::Escape, IE_Pressed, this, &APaperPlayerController::TogglePause).bExecuteWhenPaused = true;
    InputComponent->BindKey(EKeys::Gamepad_Special_Right, IE_Pressed, this, &APaperPlayerController::TogglePause).bExecuteWhenPaused = true;
}
void APaperPlayerController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);
    if (PracticeHUD) PracticeHUD->BindHero(Cast<APaperHero>(InPawn));
}
void APaperPlayerController::OnUnPossess()
{
    if (PracticeHUD) PracticeHUD->BindHero(nullptr);
    Super::OnUnPossess();
}
void APaperPlayerController::TogglePause()
{
    SetPause(!UGameplayStatics::IsGamePaused(this));
}
