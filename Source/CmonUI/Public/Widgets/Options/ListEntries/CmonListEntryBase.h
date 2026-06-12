// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "Blueprint/IUserObjectListEntry.h"
#include "CmonListEntryBase.generated.h"

class UListDataObjectBase;
class UCommonTextBlock;
/**
 * 
 */
UCLASS(Abstract, BlueprintType, meta = (DisableNativeTick))
class CMONUI_API UCmonListEntryBase : public UCommonUserWidget, public IUserObjectListEntry
{
	GENERATED_BODY()
	
protected:
	
	virtual void NativeOnListItemObjectSet(UObject* ListItemObject) override;
	
	virtual void OnOwningListDataObjectSet(UListDataObjectBase* InOwningListDataObject);
	
private:
	UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional, AllowPrivateAccess = "true"))
	UCommonTextBlock* CommonTextBlock_SettingDisplayName;
};
