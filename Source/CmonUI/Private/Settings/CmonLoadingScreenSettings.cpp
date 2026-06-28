// Fill out your copyright notice in the Description page of Project Settings.


#include "Settings/CmonLoadingScreenSettings.h"
#include "Blueprint/UserWidget.h"


TSubclassOf<UUserWidget> UCmonLoadingScreenSettings::GetLoadingScreenWidgetClassChecked() const
{
	checkf(!SoftLoadingScreenWidgetClass.IsNull(), TEXT("Forgot to assign a valid widget blueprint in the project settings"));
	
	TSubclassOf<UUserWidget> LoadedLoadingScreenWidget =  SoftLoadingScreenWidgetClass.LoadSynchronous();
	return LoadedLoadingScreenWidget;
}

