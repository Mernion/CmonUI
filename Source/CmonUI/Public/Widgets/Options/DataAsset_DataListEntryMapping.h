// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "DataAsset_DataListEntryMapping.generated.h"

class UCmonListEntryBase;
class UListDataObjectBase;
/**
 * 
 */
UCLASS()
class CMONUI_API UDataAsset_DataListEntryMapping : public UDataAsset
{
	GENERATED_BODY()
	
public:
	TSubclassOf<UCmonListEntryBase> FindEntryWidgetClassByDataObject(UListDataObjectBase* InDataObject) const;
	
private:
	UPROPERTY(EditDefaultsOnly)
	TMap<TSubclassOf<UListDataObjectBase>, TSubclassOf<UCmonListEntryBase>> DataObjectListEntryMap;
	
	
};
