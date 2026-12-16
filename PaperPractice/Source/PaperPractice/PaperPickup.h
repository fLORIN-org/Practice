#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PaperPickup.generated.h"
class UPaperSprite;
class UPaperSpriteComponent;
class USphereComponent;
class UStaticMeshComponent;

UCLASS()
class PAPERPRACTICE_API APaperPickup : public AActor
{
    GENERATED_BODY()
public:
    APaperPickup();
    virtual void OnConstruction(const FTransform& Transform) override;
protected:
    virtual void BeginPlay() override;
    virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Pickup") TObjectPtr<USphereComponent> PickupZone;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Paper") TObjectPtr<UPaperSpriteComponent> Sprite;
    UPROPERTY(VisibleAnywhere, Category="Pickup") TObjectPtr<UStaticMeshComponent> PreviewMesh;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Pickup") TObjectPtr<UPaperSprite> SpriteAsset;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Pickup", meta=(ClampMin="1")) int32 ScoreValue = 1;
private:
    void RefreshVisual();
    bool bCollected = false;
};
