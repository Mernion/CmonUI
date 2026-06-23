// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/Options/ListEntries/CmonListEntry_KeyRemap.h"

#include "CmonBlueprintFunctionLibrary.h"
#include "CmonGameplayTags.h"
#include "CmonUISubsystem.h"
#include "Widgets/Components/CmonButtonBase.h"
#include "Widgets/Options/KeyRemapScreen.h"
#include "Widgets/Options/DataObjects/ListDataObject_KeyRemap.h"

void UCmonListEntry_KeyRemap::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	CmonButtonRemapKey->OnClicked().AddUObject(this, &ThisClass::OnRemapKeyButtonClicked);
	CmonButtonResetKeyBinding->OnClicked().AddUObject(this, &ThisClass::OnResetKeyBindingButtonClicked);
}

void UCmonListEntry_KeyRemap::OnOwningListDataObjectSet(UListDataObjectBase* InOwningListDataObject)
{
	Super::OnOwningListDataObjectSet(InOwningListDataObject);
	
	CachedOwningKeyRemapDataObject = CastChecked<UListDataObject_KeyRemap>(InOwningListDataObject);
	
	CmonButtonRemapKey->SetButtonDisplayImage(CachedOwningKeyRemapDataObject->GetIconFromCurrentKey());
}

void UCmonListEntry_KeyRemap::OnOwningListDataObjectModified(UListDataObjectBase* OwningModifiedData, EOptionsListDataModifyReason ModifiedReason)
{
	if (CachedOwningKeyRemapDataObject)
	{
		CmonButtonRemapKey->SetButtonDisplayImage(CachedOwningKeyRemapDataObject->GetIconFromCurrentKey());
	}
}

void UCmonListEntry_KeyRemap::OnRemapKeyButtonClicked()
{
	SelectedThisEntryWidget();
	
	UCmonUISubsystem::Get(this)->PushSoftWidgetToStackAsync(
		CmonGameplayTags::WidgetStack_Modal, 
		UCmonBlueprintFunctionLibrary::GetCmonSoftWidgetClassByTag(CmonGameplayTags::Widget_KeyRemapScreen),
		[this](EAsyncPushWidgetState PushState, UActivatableWidget* PushedWidget)
		{
			if (PushState == EAsyncPushWidgetState::OnCreatedBeforePush)
			{
				UKeyRemapScreen* CreatedKeyRemapScreen = CastChecked<UKeyRemapScreen>(PushedWidget);
				CreatedKeyRemapScreen->OnKeyRemapScreenKeyPressedDelegate.BindUObject(this, &ThisClass::OnKeyToRemapPressed);
				CreatedKeyRemapScreen->OnKeyRemapScreenKeySelectCanceledDelegate.BindUObject(this, &ThisClass::OnKeyRemapCanceled);
				if (CachedOwningKeyRemapDataObject)
				{
					CreatedKeyRemapScreen->SetDesiredInputTypeToFilter(CachedOwningKeyRemapDataObject->GetDesiredInputKeyType());
				}
			}
		}
	);
}

void UCmonListEntry_KeyRemap::OnKeyToRemapPressed(const FKey& InKey)
{
	if (CachedOwningKeyRemapDataObject)
	{
		CachedOwningKeyRemapDataObject->BindNewInputKey(InKey);
	}
}

void UCmonListEntry_KeyRemap::OnKeyRemapCanceled(const FString& CancelledReason)
{
	UCmonUISubsystem::Get(this)->PushConfirmScreenToModalStackAsync(EConfirmScreenType::Ok, 
		FText::FromString(TEXT("Key Remap")), 
		FText::FromString(CancelledReason), 
		[](EConfirmScreenButtonType ClickedButton)
		{
			
		});
}

void UCmonListEntry_KeyRemap::OnResetKeyBindingButtonClicked()
{
	SelectedThisEntryWidget();
	
	if (!CachedOwningKeyRemapDataObject)
	{
		return;
	}
	
	if (!CachedOwningKeyRemapDataObject->CanResetBackToDefaultValue())
	{
		UCmonUISubsystem::Get(this)->PushConfirmScreenToModalStackAsync(EConfirmScreenType::Ok, 
			FText::FromString(TEXT("Reset Key Mapping")), 
			FText::FromString(TEXT("The key binding for ") + CachedOwningKeyRemapDataObject->GetDataDisplayName().ToString() + TEXT(" is already set to default.")),
			[](EConfirmScreenButtonType ClickedButton)
			{
			});
		
		return;
	}
	
	UCmonUISubsystem::Get(this)->PushConfirmScreenToModalStackAsync(EConfirmScreenType::YesNo, 
		FText::FromString(TEXT("Reset Key Mapping")),
		FText::FromString(TEXT("Are you sure you want to reset the key binding for ") + CachedOwningKeyRemapDataObject->GetDataDisplayName().ToString() + TEXT(" to default?")), 
		[this](EConfirmScreenButtonType ClickedButton)
		{
			if (ClickedButton ==  EConfirmScreenButtonType::Confirmed)
			{
				CachedOwningKeyRemapDataObject->TryResetBackToDefaultValue();
			}
		});
}

