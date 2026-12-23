#pragma once
#include "CoreMinimal.h"
#include <functional>
#include <memory>
#include <vector>

namespace PracticeDay8
{
    inline float Lerp(float A, float B, float Alpha)
    {
        return FMath::Lerp(A, B, FMath::Clamp(Alpha, 0.f, 1.f));
    }

    inline float Dot2D(const FVector2D& A, const FVector2D& B)
    {
        return FVector2D::DotProduct(A, B);
    }

    inline float Cross2D(const FVector2D& A, const FVector2D& B)
    {
        return A.X * B.Y - A.Y * B.X;
    }

    struct IState
    {
        virtual ~IState() = default;
        virtual void Enter() {}
        virtual void Exit() {}
        virtual void Update(float DeltaSeconds) = 0;
    };

    class FStateMachine
    {
    public:
        void Change(std::shared_ptr<IState> Next)
        {
            if (Current) Current->Exit();
            Current = MoveTemp(Next);
            if (Current) Current->Enter();
        }

        void Update(float DeltaSeconds)
        {
            if (Current) Current->Update(DeltaSeconds);
        }

    private:
        std::shared_ptr<IState> Current;
    };

    struct IObserver
    {
        virtual ~IObserver() = default;
        virtual void OnGameEvent(FName EventName) = 0;
    };

    class FEventSubject
    {
    public:
        void Subscribe(IObserver* Observer)
        {
            if (Observer && !Observers.Contains(Observer)) Observers.Add(Observer);
        }

        void Notify(FName EventName)
        {
            for (IObserver* Observer : Observers)
                if (Observer) Observer->OnGameEvent(EventName);
        }

    private:
        TArray<IObserver*> Observers;
    };

    template <typename TObject>
    class TObjectPool
    {
    public:
        explicit TObjectPool(int32 Reserve = 0) { Items.Reserve(Reserve); }

        TObject& Acquire(const std::function<TObject()>& Factory)
        {
            if (Items.Num() == 0) Items.Add(Factory());
            TObject& Item = Items[NextIndex % Items.Num()];
            ++NextIndex;
            return Item;
        }

        int32 Num() const { return Items.Num(); }

    private:
        TArray<TObject> Items;
        int32 NextIndex = 0;
    };

    struct FBalanceMetrics
    {
        float PlayerDps = 0.f;
        float EnemyHealth = 0.f;
        float EnemyTtk = 0.f;

        void Recalculate()
        {
            EnemyTtk = PlayerDps > KINDA_SMALL_NUMBER ? EnemyHealth / PlayerDps : 0.f;
        }
    };
}
