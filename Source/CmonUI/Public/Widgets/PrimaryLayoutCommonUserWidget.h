// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "GameplayTagContainer.h"
#include "PrimaryLayoutCommonUserWidget.generated.h"


class UCommonActivatableWidgetContainerBase;

UCLASS(abstract, BlueprintType, meta = (DisableNativeTick))
class CMONUI_API UPrimaryLayoutCommonUserWidget : public UCommonUserWidget
{
	GENERATED_BODY()

public:

	UCommonActivatableWidgetContainerBase* FindWidgetStackByTag(const FGameplayTag& InTag) const;

protected:

	UFUNCTION(BlueprintCallable)
	void RegisterWidgetStack(UPARAM(meta = (Categories = "WidgetStack")) FGameplayTag InStackTag, UCommonActivatableWidgetContainerBase* InStack);

private:

	UPROPERTY(Transient)
	TMap<FGameplayTag, UCommonActivatableWidgetContainerBase*> RegisteredWidgetStackMap;
	
	
};
