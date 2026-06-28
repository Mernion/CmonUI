// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CmonTypes/CmonEnumTypes.h"
#include "Widgets/ActivatableWidget.h"
#include "OptionsWidget.generated.h"

class UListDataObjectBase;
class UCmonOptionsDetailsView;
class UCmonListView;
class UCmonTabListWidgetBase;
class UOptionsDataRegistry;
/**
 * 
 */
UCLASS(Abstract, BlueprintType, meta = (DisableNativeTick))
class CMONUI_API UOptionsWidget : public UActivatableWidget
{
	GENERATED_BODY()
	
protected:
	virtual void NativeOnInitialized() override;	
	
	virtual void NativeOnActivated() override;
	virtual void NativeOnDeactivated() override;
	
	virtual UWidget* NativeGetDesiredFocusTarget() const override;
private:
	
	UOptionsDataRegistry* GetOrCreateDataRegistry();
	
	void OnResetBoundActionTriggered();
	void OnBackBoundActionTriggered();
	
	UFUNCTION()
	void OnOptionsTabSelected(FName TabId);
	
	void OnListViewItemHovered(UObject* InHoveredItem, bool bWasHovered);
	void OnListViewItemSelected(UObject* InSelectedItem);
	
	FString TryGetEntryWidgetClassName(UObject* InOwningListItem) const;
	
	void OnListViewListDataModified(UListDataObjectBase* ModifiedData, EOptionsListDataModifyReason ModifiedReason);
	
	UPROPERTY(Transient)
	UOptionsDataRegistry* OwningDataRegistry;
	
	UPROPERTY(EditDefaultsOnly, meta = (RowType = "/Script/CommonUI.CommonInputActionDataBase"))
	FDataTableRowHandle ResetAction;
	
	FUIActionBindingHandle ResetActionHandle;
	
	UPROPERTY(meta = (BindWidget))
	UCmonTabListWidgetBase* TabListWidgetOptionsTabs;
	
	UPROPERTY(meta = (BindWidget))
	UCmonListView* CmonListViewOptionsList;
	
	UPROPERTY(meta = (BindWidget))
	UCmonOptionsDetailsView* CmonOptionsDetailsView;
	
	UPROPERTY(Transient)
	TArray<UListDataObjectBase*> ResettableDataArray;
	
	bool bIsResettingData = false;
};
