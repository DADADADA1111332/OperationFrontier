#include "FrontierGameUserSettings.h"
#include "Internationalization/Internationalization.h"
#include "Internationalization/Internationalization.h"

UFrontierGameUserSettings* UFrontierGameUserSettings::GetFrontierSettings()
{
    return Cast<UFrontierGameUserSettings>(GEngine ? GEngine->GetGameUserSettings() : nullptr);
}

void UFrontierGameUserSettings::SetLanguageCulture(const FString& CultureCode)
{
    static const TSet<FString> SupportedCultures = {
        TEXT("en"), TEXT("zh-Hans"), TEXT("zh-Hant"), TEXT("ja"), TEXT("ko"),
        TEXT("fr"), TEXT("de"), TEXT("es"), TEXT("pt-BR"), TEXT("ru"), TEXT("ar")
    };

    if (!SupportedCultures.Contains(CultureCode))
    {
        return;
    }

    if (FInternationalization::Get().SetCurrentCulture(CultureCode))
    {
        LanguageCulture = CultureCode;
        SaveFrontierSettings();
    }
}

void UFrontierGameUserSettings::SetLanguageCulture(const FString& CultureCode)
{
    static const TSet<FString> SupportedCultures = {
        TEXT("en"), TEXT("zh-Hans"), TEXT("zh-Hant"), TEXT("ja"), TEXT("ko"),
        TEXT("fr"), TEXT("de"), TEXT("es"), TEXT("pt-BR"), TEXT("ru"), TEXT("ar")
    };

    if (!SupportedCultures.Contains(CultureCode))
    {
        return;
    }

    if (FInternationalization::Get().SetCurrentCulture(CultureCode))
    {
        LanguageCulture = CultureCode;
        SaveFrontierSettings();
    }
}

void UFrontierGameUserSettings::SetMouseSensitivity(float Value)
{
    MouseSensitivity = FMath::Clamp(Value, 0.1f, 3.0f);
    SaveFrontierSettings();
}

void UFrontierGameUserSettings::SetInvertMouseY(bool bValue)
{
    bInvertMouseY = bValue;
    SaveFrontierSettings();
}

void UFrontierGameUserSettings::SetAudioVolumes(float Master, float Music, float Effects)
{
    MasterVolume = FMath::Clamp(Master, 0.0f, 1.0f);
    MusicVolume = FMath::Clamp(Music, 0.0f, 1.0f);
    EffectsVolume = FMath::Clamp(Effects, 0.0f, 1.0f);
    SaveFrontierSettings();
}

void UFrontierGameUserSettings::SaveFrontierSettings()
{
    SaveSettings();
    SaveConfig();
}
