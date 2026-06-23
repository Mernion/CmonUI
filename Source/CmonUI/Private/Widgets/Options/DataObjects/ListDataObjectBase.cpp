// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/Options/DataObjects/ListDataObjectBase.h"

#include "Settings/CmonGameUserSettings.h"

void UListDataObjectBase::InitDataObject()
{
	OnDataObjectInitialized();
}

void UListDataObjectBase::OnDataObjectInitialized()
{
	
}

void UListDataObjectBase::NotifyListDataModified(UListDataObjectBase* ModifiedData, EOptionsListDataModifyReason ModifyReason)
{
	OnListDataModified.Broadcast(ModifiedData, ModifyReason);
	
	if (bShouldApplyChangeImmediately)
	{
		UCmonGameUserSettings::Get()->ApplySettings(true);
	}
}

void UListDataObjectBase::AddEditCondition(const FOptionsDataEditConditionDescriptor& InEditConditionDescriptor)
{
	EditConditionDescArray.Add(InEditConditionDescriptor);
}

bool UListDataObjectBase::IsDataCurrentlyEditable()
{
	bool bIsEditable = true;
	
	if (EditConditionDescArray.IsEmpty())
	{
		return bIsEditable;
	}
	
	FString CachedDisabledReason;
	
	for (const FOptionsDataEditConditionDescriptor& EditConditionDesc : EditConditionDescArray)
	{
		if (!EditConditionDesc.IsValid() || EditConditionDesc.IsEditConditionMet())
		{
			continue;
		}
		
		bIsEditable = false;
		CachedDisabledReason.Append(EditConditionDesc.GetDisabledRichReason());
		SetDisabledRichText(FText::FromString(CachedDisabledReason));
	
		if (EditConditionDesc.HasForcedStringValue())
		{
			const FString ForcedStringValue = EditConditionDesc.GetDisabledForcedStringValue();
			if (CanSetToForcedStringValue(ForcedStringValue))
			{
				OnSetToForcedStringValue(ForcedStringValue);
			}
		}
	}
	
	return bIsEditable;
}

void UListDataObjectBase::AddEditDependencyData(UListDataObjectBase* InDependencyData)
{
	if (InDependencyData->OnListDataModified.IsBoundToObject(this))
	{
		return;
	}
	
	InDependencyData->OnListDataModified.AddUObject(this, &UListDataObjectBase::OnEditDependecyDataModified);
}

void UListDataObjectBase::OnEditDependecyDataModified(UListDataObjectBase* ModifiedData, EOptionsListDataModifyReason ModifyReason)
{
	OnDependencyDataModified.Broadcast(ModifiedData, ModifyReason);	
}


