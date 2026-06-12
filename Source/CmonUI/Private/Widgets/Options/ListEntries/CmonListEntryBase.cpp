// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/Options/ListEntries/CmonListEntryBase.h"
#include "CommonTextBlock.h"
#include "Widgets/Options/DataObjects/ListDataObjectBase.h"

void UCmonListEntryBase::NativeOnListItemObjectSet(UObject* ListItemObject)
{
	IUserObjectListEntry::NativeOnListItemObjectSet(ListItemObject);
	
	OnOwningListDataObjectSet(CastChecked<UListDataObjectBase>(ListItemObject));
}

void UCmonListEntryBase::OnOwningListDataObjectSet(UListDataObjectBase* InOwningListDataObject)
{
	if (CommonTextBlock_SettingDisplayName)
	{
		CommonTextBlock_SettingDisplayName->SetText(InOwningListDataObject->GetDataDisplayName());
	}
}
