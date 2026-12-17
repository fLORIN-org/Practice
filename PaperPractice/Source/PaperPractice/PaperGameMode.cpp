#include "PaperGameMode.h"
#include "PaperHero.h"
#include "PaperPlayerController.h"
#include "PaperPickup.h"
#include "PaperEnemy.h"
#include "Engine/World.h"
#include "EngineUtils.h"

APaperGameMode::APaperGameMode()
{
    DefaultPawnClass = APaperHero::StaticClass();
    PlayerControllerClass = APaperPlayerController::StaticClass();
    PickupClass = APaperPickup::StaticClass();
    EnemyClass = APaperEnemy::StaticClass();
}
void APaperGameMode::StartPlay()
{
    Super::StartPlay();
    if (!bSpawnPracticeActors) return;
    // SpawnActor creates actors in the world. If the level already has
    // manually placed actors of a type, retain those instead.
    FActorSpawnParameters Params;
    Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    if (PickupClass && !TActorIterator<APaperPickup>(GetWorld()))
    {
        for (const FVector& Position : {FVector(650,0,65), FVector(2250,0,235), FVector(4500,0,65)})
            GetWorld()->SpawnActor<APaperPickup>(PickupClass, Position, FRotator::ZeroRotator, Params);
    }
    if (EnemyClass && !TActorIterator<APaperEnemy>(GetWorld()))
        for (float X : {3000.f, 3400.f, 3800.f, 4200.f, 4600.f})
            GetWorld()->SpawnActor<APaperEnemy>(EnemyClass, FVector(X,0,100), FRotator::ZeroRotator, Params);
}
