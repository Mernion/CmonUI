// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Widgets/ActivatableWidget.h"
#include "OptionsWidget.generated.h"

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
	
private:
	
	UOptionsDataRegistry* GetOrCreateDataRegistry();
	
	void OnResetBoundActionTriggered();
	void OnBackBoundActionTriggered();
	
	UFUNCTION()
	void OnOptionsTabSelected(FName TabId);
	
	
	UPROPERTY(Transient)
	UOptionsDataRegistry* OwningDataRegistry;
	
	UPROPERTY(EditDefaultsOnly, meta = (RowType = "/Script/CommonUI.CommonInputActionDataBase"))
	FDataTableRowHandle ResetAction;
	
	FUIActionBindingHandle ResetActionHandle;
	
	UPROPERTY(meta = (BindWidget))
	UCmonTabListWidgetBase* TabListWidgetOptionsTabs;
	
	UPROPERTY(meta = (BindWidget))
	UCmonListView* CmonListViewOptionsList;
};
