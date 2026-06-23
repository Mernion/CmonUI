// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/Options/DataObjects/ListDataObject_KeyRemap.h"

#include "CommonInputBaseTypes.h"
#include "CommonInputSubsystem.h"
#include "CmonDebugHelper.h"
#include "UserSettings/EnhancedInputUserSettings.h"


void UListDataObject_KeyRemap::InitKeyRemapData(UEnhancedInputUserSettings* InOwningInputUserSettings, UEnhancedPlayerMappableKeyProfile* InKeyProfile, ECommonInputType InDesiredInputKeyType, const FPlayerKeyMapping& InOwningPlayerKeyMapping)
{
	CachedEnhancedInputUserSettings = InOwningInputUserSettings;
	CachedOwningPlayerKeyProfile = InKeyProfile;
	CachedDesiredInputKeyType = InDesiredInputKeyType;
	CachedOwningMappingName = InOwningPlayerKeyMapping.GetMappingName();
	CachedOwningMappableKeySlot = InOwningPlayerKeyMapping.GetSlot();
}

FSlateBrush UListDataObject_KeyRemap::GetIconFromCurrentKey() const
{
	check(CachedEnhancedInputUserSettings);
	
	FSlateBrush FoundBrush;
	
	UCommonInputSubsystem* InputSubsystem = UCommonInputSubsystem::Get(CachedEnhancedInputUserSettings->GetLocalPlayer());
	check(InputSubsystem);
	
	const bool bHasFoundBrush = UCommonInputPlatformSettings::Get()->TryGetInputBrush(
		FoundBrush, 
		GetOwningPlayerKeyMapping()->GetCurrentKey(),
		CachedDesiredInputKeyType,
		InputSubsystem->GetCurrentGamepadName()
	);
	
	if (!bHasFoundBrush)
	{
		Debug::Print("Unable to find an icon for the key" + GetOwningPlayerKeyMapping()->GetCurrentKey().GetDisplayName().ToString() + TEXT("Empty key brush was applied"));
		return FSlateBrush();
	}
	
	return FoundBrush;
}

FPlayerKeyMapping* UListDataObject_KeyRemap::GetOwningPlayerKeyMapping() const
{
	check(CachedOwningPlayerKeyProfile); 
	
	FMapPlayerKeyArgs KeyArgs;
	KeyArgs.MappingName = CachedOwningMappingName;
	KeyArgs.Slot = CachedOwningMappableKeySlot;
	
	return CachedOwningPlayerKeyProfile->FindKeyMapping(KeyArgs);
}

void UListDataObject_KeyRemap::BindNewInputKey(const FKey& InNewKey)
{
	check(CachedEnhancedInputUserSettings);
	
	FMapPlayerKeyArgs KeyArgs;
	KeyArgs.MappingName = CachedOwningMappingName;
	KeyArgs.Slot = CachedOwningMappableKeySlot;
	KeyArgs.NewKey = InNewKey;
	
	FGameplayTagContainer Container;
	CachedEnhancedInputUserSettings->MapPlayerKey(KeyArgs, Container);
	CachedEnhancedInputUserSettings->SaveSettings();
	
	NotifyListDataModified(this);
}

bool UListDataObject_KeyRemap::HasDefaultValue() const
{
	return GetOwningPlayerKeyMapping()->GetDefaultKey().IsValid();
}

bool UListDataObject_KeyRemap::CanResetBackToDefaultValue() const
{
	return HasDefaultValue() && GetOwningPlayerKeyMapping()->IsCustomized();
}

bool UListDataObject_KeyRemap::TryResetBackToDefaultValue()
{
	if (CanResetBackToDefaultValue())
	{
		check(CachedEnhancedInputUserSettings);
		
		GetOwningPlayerKeyMapping()->ResetToDefault();
		CachedEnhancedInputUserSettings->SaveSettings();
		
		NotifyListDataModified(this, EOptionsListDataModifyReason::ResetToDefault);
		
		return true;
	}
	
	return false;
}
