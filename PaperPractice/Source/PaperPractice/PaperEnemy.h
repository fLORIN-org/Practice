#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PaperEnemy.generated.h"
class UPaperFlipbookComponent;
class UHealthComponent;

UCLASS()
class PAPERPRACTICE_API APaperEnemy : public ACharacter
{
    GENERATED_BODY()
public:
    APaperEnemy();
    virtual void Tick(float DeltaSeconds) override;
protected:
    virtual void BeginPlay() override;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Paper") TObjectPtr<UPaperFlipbookComponent> Flipbook;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Health") TObjectPtr<UHealthComponent> Health;
    UPROPERTY(EditAnywhere, Category="Patrol", meta=(ClampMin="0")) float PatrolDistance = 400.f;
    UPROPERTY(EditAnywhere, Category="Patrol", meta=(ClampMin="0")) float PatrolSpeed = 200.f;
private:
    float StartX = 0.f;
    bool bRight = true;
};
