#include "PaperEnemy.h"
#include "HealthComponent.h"
#include "PaperHero.h"
#include "NiagaraSystem.h"
#include "NiagaraFunctionLibrary.h"
#include "Sound/SoundCue.h"
#include "Kismet/GameplayStatics.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "PaperFlipbook.h"
#include "PaperFlipbookComponent.h"
#include "UObject/ConstructorHelpers.h"

APaperEnemy::APaperEnemy()
{
    PrimaryActorTick.bCanEverTick = true;
    GetCapsuleComponent()->InitCapsuleSize(40.f, 52.f);
    GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    GetCapsuleComponent()->SetGenerateOverlapEvents(true);
    auto* Movement = GetCharacterMovement();
    Movement->SetPlaneConstraintEnabled(true);
    Movement->SetPlaneConstraintNormal(FVector(0,1,0));
    Movement->bSnapToPlaneAtStart = true;
    Movement->bRunPhysicsWithNoController = true;
    Movement->bOrientRotationToMovement = false;
    Movement->GravityScale = 1.75f;
    AutoPossessAI = EAutoPossessAI::Disabled;
    Flipbook = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("Flipbook"));
    Flipbook->SetupAttachment(RootComponent);
    Flipbook->SetRelativeScale3D(FVector(4.f));
    Flipbook->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Flipbook->SetCastShadow(false);
    static ConstructorHelpers::FObjectFinder<UPaperFlipbook> Run(TEXT("/Game/Flipbooks/FB_Run.FB_Run"));
    Flipbook->SetFlipbook(Run.Object);
    // Temporary palette variant; replace with a dedicated enemy flipbook in the editor.
    Flipbook->SetSpriteColor(FLinearColor(1.f,0.35f,0.6f,1.f));
    Health = CreateDefaultSubobject<UHealthComponent>(TEXT("Health"));
}
void APaperEnemy::BeginPlay()
{
    Super::BeginPlay();
    if (!HitEffect) HitEffect = LoadObject<UNiagaraSystem>(nullptr, TEXT("/Game/Effects/NS_Hit.NS_Hit"), nullptr, LOAD_NoWarn);
    if (!HitSound) HitSound = LoadObject<USoundCue>(nullptr, TEXT("/Game/Audio/SC_Hit.SC_Hit"), nullptr, LOAD_NoWarn);
    StartX = GetActorLocation().X;
    GetCharacterMovement()->MaxWalkSpeed = PatrolSpeed;
}
void APaperEnemy::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!Health->IsAlive()) return;
    const float Now = GetWorld()->GetTimeSeconds();
    Flipbook->SetSpriteColor(Now < FlashEnd ? FLinearColor::White : FLinearColor(1.f,0.35f,0.6f,1.f));
    if (Now >= NextContactTime)
    {
        TArray<AActor*> Overlaps;
        GetOverlappingActors(Overlaps, APaperHero::StaticClass());
        for (AActor* Actor : Overlaps)
            if (APaperHero* Hero = Cast<APaperHero>(Actor))
                if (Hero->Health->IsAlive())
                {
                    Hero->Health->ApplyDamage(10.f);
                    NextContactTime = Now + 1.f;
                    break;
                }
    }
    if (PatrolDistance <= 0.f || PatrolSpeed <= 0.f) return;
    const float Offset = GetActorLocation().X - StartX;
    if (Offset >= PatrolDistance) bRight = false;
    else if (Offset <= 0.f) bRight = true;
    AddMovementInput(FVector::ForwardVector, bRight ? 1.f : -1.f, true);
    Flipbook->SetRelativeScale3D(FVector(bRight ? 4.f : -4.f, 4.f, 4.f));
}

void APaperEnemy::TakeHit(float Amount)
{
    if (!Health->IsAlive()) return;
    Health->ApplyDamage(Amount);
    FlashEnd = GetWorld()->GetTimeSeconds() + 0.15f;
    if (HitEffect) UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), HitEffect, GetActorLocation());
    if (HitSound) UGameplayStatics::PlaySoundAtLocation(this, HitSound, GetActorLocation());
    if (!Health->IsAlive())
    {
        SetActorEnableCollision(false);
        GetCharacterMovement()->DisableMovement();
        SetLifeSpan(0.2f);
    }
}
