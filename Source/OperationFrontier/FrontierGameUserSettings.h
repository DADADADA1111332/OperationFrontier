#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameUserSettings.h"
#include "FrontierGameUserSettings.generated.h"

UCLASS(config=GameUserSettings)
class OPERATIONFRONTIER_API UFrontierGameUserSettings : public UGameUserSettings
{
    GENERATED_BODY()

public:
    static UFrontierGameUserSettings* GetFrontierSettings();

    UPROPERTY(Config, BlueprintReadOnly, Category="Frontier|Language")
    FString LanguageCulture = TEXT("en");

    UPROPERTY(Config, BlueprintReadOnly, Category="Frontier|Controls")
    float MouseSensitivity = 1.0f;

    UPROPERTY(Config, BlueprintReadOnly, Category="Frontier|Controls")
    bool bInvertMouseY = false;

    UPROPERTY(Config, BlueprintReadOnly, Category="Frontier|Audio")
    float MasterVolume = 1.0f;

    UPROPERTY(Config, BlueprintReadOnly, Category="Frontier|Audio")
    float MusicVolume = 0.7f;

    UPROPERTY(Config, BlueprintReadOnly, Category="Frontier|Audio")
    float EffectsVolume = 0.8f;

    UFUNCTION(BlueprintCallable, Category="Frontier|Language")
    void SetLanguageCulture(const FString& CultureCode);

    UFUNCTION(BlueprintCallable, Category="Frontier|Controls")
    void SetMouseSensitivity(float Value);

    UFUNCTION(BlueprintCallable, Category="Frontier|Controls")
    void SetInvertMouseY(bool bValue);

    UFUNCTION(BlueprintCallable, Category="Frontier|Audio")
    void SetAudioVolumes(float Master, float Music, float Effects);

    UFUNCTION(BlueprintCallable, Category="Frontier|Settings")
    void SaveFrontierSettings();
};
