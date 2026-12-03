#include "FrontierExtractionZone.h"

#include "Components/BoxComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/World.h"
#include "FrontierCharacter.h"
#include "FrontierGameMode.h"
#include "TimerManager.h"

AFrontierExtractionZone::AFrontierExtractionZone()
{
    PrimaryActorTick.bCanEverTick = false;
    bReplicates = true;

    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
    Trigger->SetupAttachment(SceneRoot);
    Trigger->SetBoxExtent(FVector(300.0f, 300.0f, 150.0f));
    Trigger->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    Trigger->SetCollisionResponseToAllChannels(ECR_Ignore);
    Trigger->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    Trigger->SetGenerateOverlapEvents(true);
}

bool AFrontierExtractionZone::IsExtractingActor(const AActor* Actor) const
{
    if (!IsValid(Actor) || !GetWorld()) return false;
    const FTimerHandle* Handle = ExtractionTimers.Find(TWeakObjectPtr<AActor>(const_cast<AActor*>(Actor)));
    return Handle && GetWorld()->GetTimerManager().IsTimerActive(*Handle);
}

float AFrontierExtractionZone::GetRemainingExtractionTime(const AActor* Actor) const
{
    if (!IsValid(Actor) || !GetWorld()) return 0.0f;
    const FTimerHandle* Handle = ExtractionTimers.Find(TWeakObjectPtr<AActor>(const_cast<AActor*>(Actor)));
    return Handle ? GetWorld()->GetTimerManager().GetTimerRemaining(*Handle) : 0.0f;
}

void AFrontierExtractionZone::BeginPlay()
{
    Super::BeginPlay();
    Trigger->OnComponentBeginOverlap.AddDynamic(this, &AFrontierExtractionZone::HandleBeginOverlap);
    Trigger->OnComponentEndOverlap.AddDynamic(this, &AFrontierExtractionZone::HandleEndOverlap);
}

void AFrontierExtractionZone::HandleBeginOverlap(UPrimitiveComponent*, AActor* OtherActor,
    UPrimitiveComponent*, int32, bool, const FHitResult&)
{
    if (!HasAuthority() || !Cast<AFrontierCharacter>(OtherActor))
    {
        return;
    }

    const TWeakObjectPtr<AActor> Key(OtherActor);
    if (ExtractionTimers.Contains(Key))
    {
        return;
    }

    FTimerHandle Handle;
    FTimerDelegate FinishDelegate = FTimerDelegate::CreateUObject(
        this, &AFrontierExtractionZone::FinishExtraction, Key);
    GetWorld()->GetTimerManager().SetTimer(Handle, FinishDelegate, ExtractionDuration, false);
    ExtractionTimers.Add(Key, Handle);
}

void AFrontierExtractionZone::HandleEndOverlap(UPrimitiveComponent*, AActor* OtherActor,
    UPrimitiveComponent*, int32)
{
    if (!HasAuthority() || !IsValid(OtherActor)) return;

    const TWeakObjectPtr<AActor> Key(OtherActor);
    if (FTimerHandle* Handle = ExtractionTimers.Find(Key))
    {
        GetWorld()->GetTimerManager().ClearTimer(*Handle);
        ExtractionTimers.Remove(Key);
    }
}

void AFrontierExtractionZone::FinishExtraction(TWeakObjectPtr<AActor> ExtractingActor)
{
    AFrontierCharacter* Character = Cast<AFrontierCharacter>(ExtractingActor.Get());
    if (!HasAuthority() || !IsValid(Character)) return;

    if (AFrontierGameMode* GameMode = GetWorld()->GetAuthGameMode<AFrontierGameMode>())
    {
        GameMode->CompleteExtraction(Character);
    }
    ExtractionTimers.Remove(ExtractingActor);
}
