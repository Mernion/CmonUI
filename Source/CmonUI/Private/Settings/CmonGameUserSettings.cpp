// Fill out your copyright notice in the Description page of Project Settings.


#include "Settings/CmonGameUserSettings.h"


UCmonGameUserSettings::UCmonGameUserSettings()
	: OverallVolume(1.f), MusicVolume(1.f), SoundFXVolume(1.f), bAllowBackgroundAudio(false), bUseHDRAudioMode(false)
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

