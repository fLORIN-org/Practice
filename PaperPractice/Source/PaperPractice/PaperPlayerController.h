#pragma once
#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "PaperPlayerController.generated.h"

class UPaperHUD;
UCLASS()
class PAPERPRACTICE_API APaperPlayerController : public APlayerController
{
    GENERATED_BODY()
public:
    UFUNCTION(BlueprintCallable, Category="Practice") void TogglePause();
protected:
    virtual void BeginPlay() override;
    virtual void SetupInputComponent() override;
    virtual void OnPossess(APawn* InPawn) override;
    virtual void OnUnPossess() override;
private:
    UPROPERTY() TObjectPtr<UPaperHUD> PracticeHUD;
};
