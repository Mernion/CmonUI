// Fill out your copyright notice in the Description page of Project Settings.


#include "CmonBlueprintFunctionLibrary.h"

#include "Settings/CmonDeveloperSettings.h"


TSoftClassPtr<UActivatableWidget> UCmonBlueprintFunctionLibrary::GetCmonSoftWidgetClassByTag(UPARAM(meta = (Categories = "Widget")) FGameplayTag InWidgetTag)
{
	const UCmonDeveloperSettings* CmonDeveloperSettings = GetDefault<UCmonDeveloperSettings>();

	checkf(CmonDeveloperSettings->WidgetMap.Contains(InWidgetTag), TEXT("Couldn't find widget tag '%s'"), *InWidgetTag.ToString());

	return CmonDeveloperSettings->WidgetMap.FindRef(InWidgetTag);
}

TSoftObjectPtr<UTexture2D> UCmonBlueprintFunctionLibrary::GetOptionsSoftImageByTag(FGameplayTag InImageTag)
{
	const UCmonDeveloperSettings* CmonDeveloperSettings = GetDefault<UCmonDeveloperSettings>();
	
	checkf(CmonDeveloperSettings->OptionsScreenSoftImageMap.Contains(InImageTag), TEXT("Couldn't find image tag '%s'"), *InImageTag.ToString());
	
	return CmonDeveloperSettings->OptionsScreenSoftImageMap.FindRef(InImageTag);
}
