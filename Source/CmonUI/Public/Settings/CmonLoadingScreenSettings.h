// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "CmonLoadingScreenSettings.generated.h"

class UUserWidget;

UCLASS(Config=Game, DefaultConfig)
class CMONUI_API UCmonLoadingScreenSettings : public UDeveloperSettings
{
	GENERATED_BODY()
	
public:
	
	TSubclassOf<UUserWidget> GetLoadingScreenWidgetClassChecked() const;
	
	UPROPERTY(Config, EditAnywhere)
	TSoftClassPtr<UUserWidget> SoftLoadingScreenWidgetClass;
	
	UPROPERTY(Config, EditAnywhere)
	float HoldLoadingScreenExtraSeconds = 3.f;
	
	UPROPERTY(Config, EditAnywhere)
	bool bShouldLoadingScreenInEditor = false;
	
	
};
