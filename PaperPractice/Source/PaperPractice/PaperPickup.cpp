#include "PaperPickup.h"
#include "PaperHero.h"
#include "HealthComponent.h"
#include "TimerManager.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "PaperSprite.h"
#include "PaperSpriteComponent.h"
#include "UObject/ConstructorHelpers.h"

APaperPickup::APaperPickup()
{
    PickupZone = CreateDefaultSubobject<USphereComponent>(TEXT("PickupZone"));
    SetRootComponent(PickupZone);
    PickupZone->InitSphereRadius(35.f);
    PickupZone->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    PickupZone->SetCollisionResponseToAllChannels(ECR_Ignore);
    PickupZone->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    PickupZone->SetGenerateOverlapEvents(true);
    Sprite = CreateDefaultSubobject<UPaperSpriteComponent>(TEXT("Sprite"));
    Sprite->SetupAttachment(RootComponent);
    Sprite->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Sprite->SetRelativeScale3D(FVector(3.f));
    Sprite->SetCastShadow(false);
    PreviewMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PreviewMesh"));
    PreviewMesh->SetupAttachment(RootComponent);
    PreviewMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    PreviewMesh->SetRelativeScale3D(FVector(0.45f,0.12f,0.45f));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Mesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    PreviewMesh->SetStaticMesh(Mesh.Object);
}
void APaperPickup::RefreshVisual()
{
    if (!SpriteAsset)
        SpriteAsset = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Sprites/SPR_Coin.SPR_Coin"), nullptr, LOAD_NoWarn);
    Sprite->SetSprite(SpriteAsset);
    PreviewMesh->SetVisibility(!SpriteAsset);
}
void APaperPickup::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    RefreshVisual();
}
void APaperPickup::BeginPlay()
{
    Super::BeginPlay();
    RefreshVisual();
}
void APaperPickup::NotifyActorBeginOverlap(AActor* OtherActor)
{
    Super::NotifyActorBeginOverlap(OtherActor);
    if (bCollected) return;
    if (auto* Hero = Cast<APaperHero>(OtherActor))
    {
        if (!Hero->Health->IsAlive()) return;
        bCollected = true;
        Hero->AddCoins(ScoreValue);
        SetActorHiddenInGame(true);
        SetActorEnableCollision(false);
        FTimerHandle RespawnTimer;
        GetWorldTimerManager().SetTimer(RespawnTimer, this, &APaperPickup::Reactivate, RespawnSeconds, false);
    }
}

void APaperPickup::Reactivate()
{
    bCollected = false;
    SetActorHiddenInGame(false);
    SetActorEnableCollision(true);
}
