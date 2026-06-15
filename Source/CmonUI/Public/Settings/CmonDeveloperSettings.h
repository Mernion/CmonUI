// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "GameplayTagContainer.h"
#include "Widgets/ActivatableWidget.h"
#include "CmonDeveloperSettings.generated.h"

UCLASS(Config = Game, DefaultConfig, meta = (DisplayName = "Cmon UI Settings"))
class CMONUI_API UCmonDeveloperSettings : public UDeveloperSettings
{
	GENERATED_BODY()
	
public:
	UPROPERTY(Config, EditAnywhere, Category = "Widget Reference", meta = (ForceInlineRow, Categories = "Widget"))
	TMap<FGameplayTag, TSoftClassPtr<UActivatableWidget>> WidgetMap;
	
	UPROPERTY(Config, EditAnywhere, Category = "Option Image References", meta = (ForceInlineRow, Categories = "Widget.Image"))
	TMap<FGameplayTag, TSoftObjectPtr<UTexture2D>> OptionsScreenSoftImageMap;
};
