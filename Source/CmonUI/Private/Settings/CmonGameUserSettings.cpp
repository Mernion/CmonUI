// Fill out your copyright notice in the Description page of Project Settings.


#include "Settings/CmonGameUserSettings.h"


UCmonGameUserSettings::UCmonGameUserSettings()
	: OverallVolume(1.f), MusicVolume(1.f), SoundFXVolume(1.f), bAllowBackgroundAudio(false), bUseHDRAudioMode(false), DisplayGamma(2.2f)
{
	
}

UCmonGameUserSettings* UCmonGameUserSettings::Get()
{
	if (GEngine)
	{
		return CastChecked<UCmonGameUserSettings>(GEngine->GetGameUserSettings());
	}
	
	return nullptr;
}

float UCmonGameUserSettings::GetDisplayGamma() const
{
	if (GEngine)
	{
		return GEngine->GetDisplayGamma();
	}
	
	return 0.f;
}

void UCmonGameUserSettings::SetDisplayGamma(float InNewVolume)
{
	if (GEngine)
	{
		GEngine->DisplayGamma = InNewVolume;
	}
}
