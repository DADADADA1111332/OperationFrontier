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
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
    Trigger->SetupAttachment(SceneRoot);
    Trigger->SetBoxExtent(FVector(300.0f, 300.0f, 150.0f));
    Trigger->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    Trigger->SetCollisionResponseToAllChannels(ECR_Ignore);
    Trigger->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
}

bool AFrontierExtractionZone::IsExtractingActor(const AActor* Actor) const
{
    return IsValid(Actor) && ExtractingActor.Get() == Actor && GetWorld() &&
        GetWorld()->GetTimerManager().IsTimerActive(ExtractionTimerHandle);
}

float AFrontierExtractionZone::GetRemainingExtractionTime() const
{
    return GetWorld() ? GetWorld()->GetTimerManager().GetTimerRemaining(ExtractionTimerHandle) : 0.0f;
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
    if (!Cast<AFrontierCharacter>(OtherActor) || ExtractingActor.IsValid())
    {
        return;
    }

    ExtractingActor = OtherActor;
    GetWorld()->GetTimerManager().SetTimer(ExtractionTimerHandle, this,
        &AFrontierExtractionZone::FinishExtraction, ExtractionDuration, false);
}

void AFrontierExtractionZone::HandleEndOverlap(UPrimitiveComponent*, AActor* OtherActor,
    UPrimitiveComponent*, int32)
{
    if (ExtractingActor.Get() == OtherActor)
    {
        GetWorld()->GetTimerManager().ClearTimer(ExtractionTimerHandle);
        ExtractingActor.Reset();
    }
}

void AFrontierExtractionZone::FinishExtraction()
{
    if (!ExtractingActor.IsValid())
    {
        return;
    }

    if (AFrontierGameMode* GameMode = GetWorld()->GetAuthGameMode<AFrontierGameMode>())
    {
        GameMode->CompleteExtraction();
    }
    ExtractingActor.Reset();
}
