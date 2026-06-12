// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/Options/OptionsWidget.h"
#include "CmonDebugHelper.h"
#include "ICommonInputModule.h"
#include "Input/CommonUIInputTypes.h"
#include "Widgets/Components/CmonListView.h"
#include "Widgets/Components/CmonTabListWidgetBase.h"
#include "Widgets/Options/OptionsDataRegistry.h"
#include "Widgets/Options/DataObjects/ListDataObjectCollection.h"

void UOptionsWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	if (ResetAction.IsNull())
	{
		return;
	}
	
	ResetActionHandle = RegisterUIActionBinding(
		FBindUIActionArgs(
				ResetAction, 
				true,
				FSimpleDelegate::CreateUObject(this, &ThisClass::OnResetBoundActionTriggered)
		)
	);
	
	RegisterUIActionBinding(
		FBindUIActionArgs(
			ICommonInputModule::GetSettings().GetDefaultBackAction(),
			true,
			FSimpleDelegate::CreateUObject(this, &ThisClass::OnBackBoundActionTriggered)
		)
	);
	
	TabListWidgetOptionsTabs->OnTabSelected.AddUniqueDynamic(this, &UOptionsWidget::OnOptionsTabSelected);
}

void UOptionsWidget::OnOptionsTabSelected(FName TabId)
{
	TArray<UListDataObjectBase*> FoundListSourceItems = GetOrCreateDataRegistry()->GetListSourceItemsBySelectedTabId(TabId);
	
	CmonListViewOptionsList->SetListItems(FoundListSourceItems);
	CmonListViewOptionsList->RequestRefresh();
	
	if (CmonListViewOptionsList->GetNumItems() != 0)
	{
		CmonListViewOptionsList->NavigateToIndex(0);
		CmonListViewOptionsList->SetSelectedIndex(0);
	}
}

void UOptionsWidget::NativeOnActivated()
{
	Super::NativeOnActivated();
	for (UListDataObjectCollection* TabCollection : GetOrCreateDataRegistry()->GetRegisteredOptionsTabCollections())
	{
		if (!TabCollection)
		{
			continue;
		}
		
		const FName TabID = TabCollection->GetDataId();
		if (TabListWidgetOptionsTabs->GetTabButtonBaseByID(TabID))
		{
			continue;
		}
		
		TabListWidgetOptionsTabs->RequestRegisterTab(TabID, TabCollection->GetDataDisplayName());
	}
}

void UOptionsWidget::OnResetBoundActionTriggered()
{
	Debug::Print("ResetBoundActionTriggered");
}

void UOptionsWidget::OnBackBoundActionTriggered()
{
	DeactivateWidget();
}

UOptionsDataRegistry* UOptionsWidget::GetOrCreateDataRegistry()
{
	if (OwningDataRegistry)
	{
		return OwningDataRegistry;
	}
	
	OwningDataRegistry = NewObject<UOptionsDataRegistry>();
	OwningDataRegistry->InitOptionsDataRegistry(GetOwningLocalPlayer());
	return OwningDataRegistry;
}
