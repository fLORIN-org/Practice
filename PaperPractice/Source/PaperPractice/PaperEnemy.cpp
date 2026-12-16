#include "PaperEnemy.h"
#include "HealthComponent.h"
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
    StartX = GetActorLocation().X;
    GetCharacterMovement()->MaxWalkSpeed = PatrolSpeed;
}
void APaperEnemy::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!Health->IsAlive() || PatrolDistance <= 0.f || PatrolSpeed <= 0.f) return;
    const float Offset = GetActorLocation().X - StartX;
    if (Offset >= PatrolDistance) bRight = false;
    else if (Offset <= 0.f) bRight = true;
    AddMovementInput(FVector::ForwardVector, bRight ? 1.f : -1.f, true);
    Flipbook->SetRelativeScale3D(FVector(bRight ? 4.f : -4.f, 4.f, 4.f));
    // Day 3 homework: patrol only; damage will be added on Day 4.
}
