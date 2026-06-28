// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/Options/ListEntries/CmonListEntry_String.h"

#include "CmonDebugHelper.h"
#include "CommonInputSubsystem.h"
#include "Widgets/Components/CmonButtonBase.h"
#include "Widgets/Components/CmonRotator.h"
#include "Widgets/Options/DataObjects/ListDataObject_String.h"

void UCmonListEntry_String::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	CmonButtonPrevOption->OnClicked().AddUObject(this, &UCmonListEntry_String::OnPrevOptionClicked);
	CmonButtonNextOption->OnClicked().AddUObject(this, &UCmonListEntry_String::OnNextOptionClicked);
	
	CmonRotatorAvailableOptions->OnClicked().AddLambda([this](){SelectedThisEntryWidget();});
	CmonRotatorAvailableOptions->OnRotatedEvent.AddUObject(this, &UCmonListEntry_String::OnRotatedValueChanged);
}

void UCmonListEntry_String::OnOwningListDataObjectSet(UListDataObjectBase* InOwningListDataObject)
{
	Super::OnOwningListDataObjectSet(InOwningListDataObject);
	
	CachedOwningStringDataObject = CastChecked<UListDataObject_String>(InOwningListDataObject);
	
	CmonRotatorAvailableOptions->PopulateTextLabels(CachedOwningStringDataObject->GetAvailableOptionsTextArray());
	CmonRotatorAvailableOptions->SetSelectedOptionByText(CachedOwningStringDataObject->GetCurrentDisplayText());
}

void UCmonListEntry_String::OnOwningListDataObjectModified(UListDataObjectBase* OwningModifiedData, EOptionsListDataModifyReason ModifiedReason)
{
	if (CachedOwningStringDataObject)
	{
		CmonRotatorAvailableOptions->SetSelectedOptionByText(CachedOwningStringDataObject->GetCurrentDisplayText());
	}
}

void UCmonListEntry_String::OnPrevOptionClicked()
{
	if (CachedOwningStringDataObject)
	{
		CachedOwningStringDataObject->BackToPrevOption();
	}
	
	SelectedThisEntryWidget();
}

void UCmonListEntry_String::OnNextOptionClicked()
{
	if (CachedOwningStringDataObject)
	{
		CachedOwningStringDataObject->AdvanceToNextOption();
	}
	
	SelectedThisEntryWidget();
}

void UCmonListEntry_String::OnRotatedValueChanged(int32 Value, bool bUserIntiialized)
{
	if (!CachedOwningStringDataObject)
	{
		return;
	}
	
	UCommonInputSubsystem* CommonInputSubsystem = GetInputSubsystem(); 
	
	if (!CommonInputSubsystem || !bUserIntiialized)
	{
		return;
	}
	
	if (CommonInputSubsystem->GetCurrentInputType() == ECommonInputType::Gamepad) 
	{
		CachedOwningStringDataObject->OnRotatorInitiatedValueChange(CmonRotatorAvailableOptions->GetSelectedText());
	}
}

void UCmonListEntry_String::OnToggleEditableState(bool bIsEditable)
{
	Super::OnToggleEditableState(bIsEditable);
	
	CmonButtonPrevOption->SetIsEnabled(bIsEditable);
	CmonButtonNextOption->SetIsEnabled(bIsEditable);
	CmonRotatorAvailableOptions->SetIsEnabled(bIsEditable);
	
	
}
