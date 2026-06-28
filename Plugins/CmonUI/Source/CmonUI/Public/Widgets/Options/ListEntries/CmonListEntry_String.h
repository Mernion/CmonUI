// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Widgets/Options/ListEntries/CmonListEntryBase.h"
#include "CmonListEntry_String.generated.h"

class UListDataObject_String;
class UCmonRotator;
class UCmonButtonBase;
/**
 * 
 */
UCLASS(Abstract, BlueprintType, meta = (DisableNativeTick))
class CMONUI_API UCmonListEntry_String : public UCmonListEntryBase
{
	GENERATED_BODY()
	
protected:
	
	virtual void NativeOnInitialized() override;
	
	virtual void OnOwningListDataObjectSet(UListDataObjectBase* InOwningListDataObject) override;
	virtual void OnOwningListDataObjectModified(UListDataObjectBase* OwningModifiedData, EOptionsListDataModifyReason ModifiedReason) override;
	virtual void OnToggleEditableState(bool bIsEditable) override;

private:
	
	void OnPrevOptionClicked();
	void OnNextOptionClicked();
	
	void OnRotatedValueChanged(int32 Value, bool bUserIntiialized);
	
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget, AllowPrivateAccess = "true"))
	UCmonButtonBase* CmonButtonPrevOption;
	
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget, AllowPrivateAccess = "true"))
	UCmonRotator* CmonRotatorAvailableOptions;
	
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget, AllowPrivateAccess = "true"))
	UCmonButtonBase* CmonButtonNextOption;
	
	UPROPERTY(Transient)
	UListDataObject_String* CachedOwningStringDataObject;
};
