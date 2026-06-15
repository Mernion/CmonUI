// Fill out your copyright notice in the Description page of Project Settings.


#include "Settings/CmonGameUserSettings.h"


UCmonGameUserSettings* UCmonGameUserSettings::Get()
{
	if (GEngine)
	{
		return CastChecked<UCmonGameUserSettings>(GEngine->GetGameUserSettings());
	}
	
	return nullptr;
}

