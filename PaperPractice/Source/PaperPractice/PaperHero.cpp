#include "PaperHero.h"
#include "HealthComponent.h"
#include "PaperEnemy.h"
#include "EngineUtils.h"
#include "Components/InputComponent.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Engine/LocalPlayer.h"
#include "Engine/World.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "InputMappingContext.h"
#include "InputModifiers.h"
#include "InputCoreTypes.h"
#include "PaperFlipbook.h"
#include "PaperFlipbookComponent.h"
#include "UObject/ConstructorHelpers.h"

APaperHero::APaperHero()
{
    PrimaryActorTick.bCanEverTick = true;
    GetCapsuleComponent()->InitCapsuleSize(40.f, 52.f);
    GetCapsuleComponent()->SetGenerateOverlapEvents(true);
    auto* Movement = GetCharacterMovement();
    Movement->SetPlaneConstraintEnabled(true);
    Movement->SetPlaneConstraintNormal(FVector(0,1,0));
    Movement->bSnapToPlaneAtStart = true;
    Movement->MaxWalkSpeed = 600.f;
    Movement->JumpZVelocity = 900.f;
    Movement->GravityScale = 1.75f;
    Movement->AirControl = 0.6f;
    Movement->bOrientRotationToMovement = false;
    bUseControllerRotationYaw = false;
    Flipbook = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("Flipbook"));
    Flipbook->SetupAttachment(RootComponent);
    Flipbook->SetRelativeScale3D(FVector(4.f));
    Flipbook->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Flipbook->SetCastShadow(false);
    static ConstructorHelpers::FObjectFinder<UPaperFlipbook> Idle(TEXT("/Game/Flipbooks/FB_Idle.FB_Idle"));
    static ConstructorHelpers::FObjectFinder<UPaperFlipbook> Run(TEXT("/Game/Flipbooks/FB_Run.FB_Run"));
    static ConstructorHelpers::FObjectFinder<UPaperFlipbook> JumpAsset(TEXT("/Game/Flipbooks/FB_Jump.FB_Jump"));
    IdleFlipbook = Idle.Object; RunFlipbook = Run.Object; JumpFlipbook = JumpAsset.Object;
    FallFlipbook = JumpFlipbook;
    Flipbook->SetFlipbook(IdleFlipbook);
    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->SetRelativeRotation(FRotator(0,-90,0));
    CameraBoom->SetRelativeLocation(FVector(0,0,90));
    CameraBoom->TargetArmLength = 1000.f;
    CameraBoom->bDoCollisionTest = false;
    CameraBoom->bUsePawnControlRotation = false;
    SideViewCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("SideViewCamera"));
    SideViewCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    SideViewCamera->ProjectionMode = ECameraProjectionMode::Orthographic;
    SideViewCamera->OrthoWidth = 2048.f;
    Health = CreateDefaultSubobject<UHealthComponent>(TEXT("Health"));
}
void APaperHero::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    Flipbook->SetFlipbook(IdleFlipbook);
}
void APaperHero::BeginPlay()
{
    Super::BeginPlay();
    Health->OnDied.AddDynamic(this, &APaperHero::HandleDied);
    ApplyMapping();
}
void APaperHero::PossessedBy(AController* NewController)
{
    Super::PossessedBy(NewController);
    ApplyMapping();
}
void APaperHero::PawnClientRestart()
{
    Super::PawnClientRestart();
    ApplyMapping();
}
void APaperHero::EnsureInput()
{
    if (DefaultContext && MoveAction && JumpAction) return;
    if (RuntimeContext) return;
    // Runtime equivalents of IA_Move, IA_Jump and IMC_Default.
    // UPROPERTY keeps these NewObject-created objects reachable by GC.
    RuntimeMove = NewObject<UInputAction>(this, TEXT("IA_Move"));
    RuntimeMove->ValueType = EInputActionValueType::Axis1D;
    RuntimeJump = NewObject<UInputAction>(this, TEXT("IA_Jump"));
    RuntimeJump->ValueType = EInputActionValueType::Boolean;
    RuntimeContext = NewObject<UInputMappingContext>(this, TEXT("IMC_Default"));
    RuntimeContext->MapKey(RuntimeMove, EKeys::D);
    RuntimeContext->MapKey(RuntimeMove, EKeys::Right);
    RuntimeContext->MapKey(RuntimeMove, EKeys::A).Modifiers.Add(NewObject<UInputModifierNegate>(RuntimeContext));
    RuntimeContext->MapKey(RuntimeMove, EKeys::Left).Modifiers.Add(NewObject<UInputModifierNegate>(RuntimeContext));
    auto* DeadZone = NewObject<UInputModifierDeadZone>(RuntimeContext);
    DeadZone->LowerThreshold = 0.2f;
    DeadZone->UpperThreshold = 1.f;
    RuntimeContext->MapKey(RuntimeMove, EKeys::Gamepad_LeftX).Modifiers.Add(DeadZone);
    RuntimeContext->MapKey(RuntimeJump, EKeys::SpaceBar);
    RuntimeContext->MapKey(RuntimeJump, EKeys::Gamepad_FaceButton_Bottom);
}
void APaperHero::ApplyMapping()
{
    EnsureInput();
    if (auto* PC = Cast<APlayerController>(GetController()))
        if (auto* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
        {
            UInputMappingContext* Context = RuntimeContext ? RuntimeContext.Get() : DefaultContext.Get();
            if (Context && !Subsystem->HasMappingContext(Context)) Subsystem->AddMappingContext(Context, 0);
        }
}
void APaperHero::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    EnsureInput();
    PlayerInputComponent->BindKey(EKeys::J, IE_Pressed, this, &APaperHero::Attack);
    PlayerInputComponent->BindKey(EKeys::Gamepad_FaceButton_Left, IE_Pressed, this, &APaperHero::Attack);
    if (auto* Input = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        Input->BindAction(RuntimeContext ? RuntimeMove.Get() : MoveAction.Get(), ETriggerEvent::Triggered, this, &APaperHero::MoveHorizontal);
        Input->BindAction(RuntimeContext ? RuntimeJump.Get() : JumpAction.Get(), ETriggerEvent::Started, this, &APaperHero::StartJump);
        Input->BindAction(RuntimeContext ? RuntimeJump.Get() : JumpAction.Get(), ETriggerEvent::Completed, this, &APaperHero::EndJump);
        Input->BindAction(RuntimeContext ? RuntimeJump.Get() : JumpAction.Get(), ETriggerEvent::Canceled, this, &APaperHero::EndJump);
    }
}
void APaperHero::MoveHorizontal(const FInputActionValue& Value)
{
    if (bDead) return;
    const float Axis = Value.GetValueType() == EInputActionValueType::Axis2D ? Value.Get<FVector2D>().X : Value.Get<float>();
    AddMovementInput(FVector::ForwardVector, Axis);
    if (!FMath::IsNearlyZero(Axis)) Flipbook->SetRelativeScale3D(FVector(Axis > 0 ? 4.f : -4.f, 4.f, 4.f));
}
void APaperHero::StartJump()
{
    if (bDead || bJumpUsed) return;
    auto* Movement = GetCharacterMovement();
    if (Movement->IsMovingOnGround())
    {
        bJumpUsed = true;
        Jump();
    }
    else if (Movement->IsFalling() && GetWorld()->GetTimeSeconds() - LastGrounded <= CoyoteTime)
    {
        bJumpUsed = true;
        LaunchCharacter(FVector(0,0,Movement->JumpZVelocity), false, true);
    }
}
void APaperHero::EndJump() { StopJumping(); }
void APaperHero::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (GetCharacterMovement()->IsMovingOnGround())
    {
        LastGrounded = GetWorld()->GetTimeSeconds();
    }
    if (!bDead) UpdateAnimation();
}
void APaperHero::Landed(const FHitResult& Hit)
{
    Super::Landed(Hit);
    bJumpUsed = false;
    LastGrounded = GetWorld()->GetTimeSeconds();
}
void APaperHero::UpdateAnimation()
{
    if (GetWorld()->GetTimeSeconds() < AttackEndTime)
    {
        Flipbook->SetSpriteColor(FLinearColor(1.f, 0.8f, 0.35f, 1.f));
        return;
    }
    Flipbook->SetSpriteColor(FLinearColor::White);
    const bool bAir = GetCharacterMovement()->IsFalling();
    UPaperFlipbook* Desired = bAir ? (GetVelocity().Z < 0 && FallFlipbook ? FallFlipbook.Get() : JumpFlipbook.Get())
        : (FMath::Abs(GetVelocity().X) > 10.f ? RunFlipbook.Get() : IdleFlipbook.Get());
    if (Desired && Desired != Flipbook->GetFlipbook())
    {
        Flipbook->SetFlipbook(Desired);
        Flipbook->SetLooping(!bAir);
        Flipbook->PlayFromStart();
    }
}
void APaperHero::AddCoins(int32 Amount)
{
    if (bDead || Amount <= 0) return;
    Coins += Amount;
    OnCoinsChanged.Broadcast(Coins);
    UE_LOG(LogTemp, Display, TEXT("Coins: %d"), Coins);
}
void APaperHero::HandleDied(AActor* DeadActor)
{
    bDead = true;
    FTimerHandle RestartTimer;
    GetWorldTimerManager().SetTimer(RestartTimer, this, &APaperHero::RestartLevel, 1.5f, false);
    GetCharacterMovement()->DisableMovement();
    if (DeathFlipbook)
    {
        Flipbook->SetFlipbook(DeathFlipbook);
        Flipbook->SetLooping(false);
        Flipbook->PlayFromStart();
    }
}

void APaperHero::Attack()
{
    const float Now = GetWorld()->GetTimeSeconds();
    if (bDead || Now < NextAttackTime) return;
    NextAttackTime = Now + 0.35f;
    AttackEndTime = Now + 0.15f;
    if (AttackFlipbook)
    {
        Flipbook->SetFlipbook(AttackFlipbook);
        Flipbook->SetLooping(false);
        Flipbook->PlayFromStart();
        AttackEndTime = Now + FMath::Max(0.15f, AttackFlipbook->GetTotalDuration());
    }
    const float Facing = FMath::Sign(Flipbook->GetRelativeScale3D().X);
    for (TActorIterator<APaperEnemy> Enemy(GetWorld()); Enemy; ++Enemy)
    {
        const FVector Delta = Enemy->GetActorLocation() - GetActorLocation();
        if (Delta.SizeSquared() <= FMath::Square(170.f) && Delta.X * Facing >= -30.f)
            Enemy->TakeHit(50.f);
    }
}
void APaperHero::RestartLevel()
{
    UGameplayStatics::OpenLevel(this, FName(*UGameplayStatics::GetCurrentLevelName(this)));
}
