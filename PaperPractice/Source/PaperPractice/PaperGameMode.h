#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "PaperGameMode.generated.h"
class APaperPickup;
class APaperEnemy;

UCLASS()
class PAPERPRACTICE_API APaperGameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    APaperGameMode();
    virtual void StartPlay() override;
protected:
    UPROPERTY(EditDefaultsOnly, Category="Practice") bool bSpawnPracticeActors = true;
    UPROPERTY(EditDefaultsOnly, Category="Practice") TSubclassOf<APaperPickup> PickupClass;
    UPROPERTY(EditDefaultsOnly, Category="Practice") TSubclassOf<APaperEnemy> EnemyClass;
};
