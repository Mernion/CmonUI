// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Widgets/Options/ListEntries/CmonListEntryBase.h"
#include "CmonListEntry_KeyRemap.generated.h"

class UCmonButtonBase;
class UListDataObject_KeyRemap;
/**
 * 
 */
UCLASS(Abstract, BlueprintType, meta = (DisableNativeTick))
class CMONUI_API UCmonListEntry_KeyRemap : public UCmonListEntryBase
{
	GENERATED_BODY()
	
protected:
	virtual void NativeOnInitialized() override;
	
	virtual void OnOwningListDataObjectSet(UListDataObjectBase* InOwningListDataObject) override;
	virtual void OnOwningListDataObjectModified(UListDataObjectBase* OwningModifiedData, EOptionsListDataModifyReason ModifiedReason) override;
	
private:
	
	void OnKeyToRemapPressed(const FKey& InKey);
	void OnKeyRemapCanceled(const FString& CancelledReason);
	
	void OnRemapKeyButtonClicked();
	void OnResetKeyBindingButtonClicked();
	
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget, AllowPrivateAccess = "true"))
	UCmonButtonBase* CmonButtonRemapKey;
	
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget, AllowPrivateAccess = "true"))
	UCmonButtonBase* CmonButtonResetKeyBinding;
	
	UPROPERTY(Transient)
	UListDataObject_KeyRemap* CachedOwningKeyRemapDataObject;
};
