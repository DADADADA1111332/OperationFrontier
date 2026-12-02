#include "FrontierGameUserSettings.h"

UFrontierGameUserSettings* UFrontierGameUserSettings::GetFrontierSettings()
{
    return Cast<UFrontierGameUserSettings>(GEngine ? GEngine->GetGameUserSettings() : nullptr);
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
