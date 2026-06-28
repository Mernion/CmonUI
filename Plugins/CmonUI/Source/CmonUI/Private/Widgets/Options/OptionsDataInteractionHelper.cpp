// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/Options/OptionsDataInteractionHelper.h"

#include "Settings/CmonGameUserSettings.h"

FOptionsDataInteractionHelper::FOptionsDataInteractionHelper(const FString& InSetterOrGetterFuncPath) :
	CachedDynamicFunctionPath(InSetterOrGetterFuncPath)
{
	CachedGameUserSettings = UCmonGameUserSettings::Get();
}

FString FOptionsDataInteractionHelper::GetValueAsString() const
{
	FString OutValue;
	PropertyPathHelpers::GetPropertyValueAsString(CachedGameUserSettings.Get(), CachedDynamicFunctionPath, OutValue);
	return OutValue;
}

void FOptionsDataInteractionHelper::SetValueFromString(const FString& InStringValue)
{
	PropertyPathHelpers::SetPropertyValueFromString(CachedGameUserSettings.Get(), CachedDynamicFunctionPath, InStringValue);
}


