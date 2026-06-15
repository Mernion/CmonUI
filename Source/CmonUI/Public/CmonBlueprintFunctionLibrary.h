// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "CmonBlueprintFunctionLibrary.generated.h"

class UActivatableWidget;
/**
 * 
 */
UCLASS()
class CMONUI_API UCmonBlueprintFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintPure, Category = "CmonUI")
	static TSoftClassPtr<UActivatableWidget> GetCmonSoftWidgetClassByTag(UPARAM(meta = (Categories = "Widget")) FGameplayTag InWidgetTag);
	
	UFUNCTION(BlueprintPure, Category = "CmonUI")
	static TSoftObjectPtr<UTexture2D> GetOptionsSoftImageByTag(UPARAM(meta = (Categories = "Widget.Image")) FGameplayTag InImageTag);
};
