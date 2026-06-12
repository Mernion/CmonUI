// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/Options/DataAsset_DataListEntryMapping.h"
#include "Widgets/Options/DataObjects/ListDataObjectBase.h"
#include "Widgets/Options/ListEntries/CmonListEntryBase.h"

TSubclassOf<UCmonListEntryBase> UDataAsset_DataListEntryMapping::FindEntryWidgetClassByDataObject(UListDataObjectBase* InDataObject) const
{
	check(InDataObject);
	
	for (UClass* DataObjectClass = InDataObject->GetClass(); DataObjectClass; DataObjectClass = DataObjectClass->GetSuperClass())
	{
		if (TSubclassOf<UListDataObjectBase> ConvertedDataObjectClass = TSubclassOf<UListDataObjectBase>(DataObjectClass))
		{
			if (DataObjectListEntryMap.Contains(ConvertedDataObjectClass))
			{
				return DataObjectListEntryMap.FindRef(ConvertedDataObjectClass);
			}
		}
	}
	
	return TSubclassOf<UCmonListEntryBase>();
}

