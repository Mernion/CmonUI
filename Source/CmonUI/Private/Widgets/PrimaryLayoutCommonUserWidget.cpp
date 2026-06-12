// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/PrimaryLayoutCommonUserWidget.h"

#include "CmonDebugHelper.h"

void UPrimaryLayoutCommonUserWidget::RegisterWidgetStack(UPARAM(meta = (Categories = "WidgetStack")) FGameplayTag InStackTag, UCommonActivatableWidgetContainerBase* InStack)
{
	if (IsDesignTime() || RegisteredWidgetStackMap.Contains(InStackTag))
	{
		return;
	}
	
	RegisteredWidgetStackMap.Add(InStackTag, InStack);
}

UCommonActivatableWidgetContainerBase* UPrimaryLayoutCommonUserWidget::FindWidgetStackByTag(const FGameplayTag& InTag) const
{
	checkf(RegisteredWidgetStackMap.Contains(InTag), TEXT("Widget stack not found: %s"), *InTag.ToString());

	return RegisteredWidgetStackMap.FindRef(InTag);
}




