// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/Options/OptionsWidget.h"
#include "CmonDebugHelper.h"
#include "CmonUISubsystem.h"
#include "ICommonInputModule.h"
#include "LandscapeRender.h"
#include "Input/CommonUIInputTypes.h"
#include "Settings/CmonGameUserSettings.h"
#include "Widgets/Components/CmonButtonBase.h"
#include "Widgets/Components/CmonListView.h"
#include "Widgets/Components/CmonTabListWidgetBase.h"
#include "Widgets/Options/CmonOptionsDetailsView.h"
#include "Widgets/Options/OptionsDataRegistry.h"
#include "Widgets/Options/DataObjects/ListDataObjectCollection.h"
#include "Widgets/Options/ListEntries/CmonListEntryBase.h"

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
	
	CmonListViewOptionsList->OnItemIsHoveredChanged().AddUObject(this, &UOptionsWidget::OnListViewItemHovered);
	CmonListViewOptionsList->OnItemSelectionChanged().AddUObject(this, &UOptionsWidget::OnListViewItemSelected);
}

void UOptionsWidget::OnListViewItemHovered(UObject* InHoveredItem, bool bWasHovered)
{
	if (!InHoveredItem)
	{
		return;
	}

	Debug::Print(FString::Printf(TEXT("Hovered: %s  bWasHovered=%d"), *GetNameSafe(InHoveredItem), bWasHovered));

	UCmonListEntryBase* HoveredEntryWidget = CmonListViewOptionsList->GetEntryWidgetFromItem<UCmonListEntryBase>(InHoveredItem);
	
	check(HoveredEntryWidget);
	
	HoveredEntryWidget->NativeOnListEntryWidgetHovered(bWasHovered);
	
	if (bWasHovered)
	{
		CmonOptionsDetailsView->UpdateDetailsViewInfo(CastChecked<UListDataObjectBase>(InHoveredItem), TryGetEntryWidgetClassName(InHoveredItem));
	}
	else
	{
		if (UListDataObjectBase* SelectedItem = CmonListViewOptionsList->GetSelectedItem<UListDataObjectBase>())
		{
			CmonOptionsDetailsView->UpdateDetailsViewInfo(SelectedItem, TryGetEntryWidgetClassName(SelectedItem));
		}
	}
}

void UOptionsWidget::OnListViewItemSelected(UObject* InSelectedItem)
{
	if (!InSelectedItem)
	{
		return;
	}

	Debug::Print(FString::Printf(TEXT("Selected: %s"), *GetNameSafe(InSelectedItem)));

	CmonOptionsDetailsView->UpdateDetailsViewInfo(CastChecked<UListDataObjectBase>(InSelectedItem), TryGetEntryWidgetClassName(InSelectedItem));

}

void UOptionsWidget::OnOptionsTabSelected(FName TabId)
{
	CmonOptionsDetailsView->ClearDetailsViewInfo();
	
	TArray<UListDataObjectBase*> FoundListSourceItems = GetOrCreateDataRegistry()->GetListSourceItemsBySelectedTabId(TabId);
	
	CmonListViewOptionsList->SetListItems(FoundListSourceItems);
	CmonListViewOptionsList->RequestRefresh();
	
	if (CmonListViewOptionsList->GetNumItems() != 0)
	{
		CmonListViewOptionsList->NavigateToIndex(0);
		CmonListViewOptionsList->SetSelectedIndex(0);
	}
	
	ResettableDataArray.Empty();
	
	for (UListDataObjectBase* FoundListSourceItem : FoundListSourceItems)
	{
		if (!FoundListSourceItem)
		{
			continue;
		}
		
		if (!FoundListSourceItem->OnListDataModified.IsBoundToObject(this))
		{
			FoundListSourceItem->OnListDataModified.AddUObject(this, &ThisClass::OnListViewListDataModified);
		}
		
		if (FoundListSourceItem->CanResetBackToDefaultValue())
		{
			ResettableDataArray.AddUnique(FoundListSourceItem);
		}
	}
	
	if (ResettableDataArray.Num() == 0)
	{
		RemoveActionBinding(ResetActionHandle);
	} 
	else
	{
		if (!GetActionBindings().Contains(ResetActionHandle))
		{
			AddActionBinding(ResetActionHandle);
		}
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

void UOptionsWidget::NativeOnDeactivated()
{
	Super::NativeOnDeactivated();
	
	UCmonGameUserSettings::Get()->ApplySettings(true);
}

void UOptionsWidget::OnResetBoundActionTriggered()
{
	if (ResettableDataArray.Num() == 0)
	{
		return;
	}
	
	UCommonButtonBase* SelectedTabButton = TabListWidgetOptionsTabs->GetTabButtonBaseByID(TabListWidgetOptionsTabs->GetActiveTab());
	FString SelectedTabButtonName = CastChecked<UCmonButtonBase>(SelectedTabButton)->GetButtonDisplayText().ToString();
	
	UCmonUISubsystem::Get(GetWorld())->PushConfirmScreenToModalStackAsync(EConfirmScreenType::YesNo, 
		FText::FromString(TEXT("Reset")),
		FText::FromString(TEXT("Are you sure you want to reset all the settings under the ") + SelectedTabButtonName + TEXT(" tab.")), 
		[this](EConfirmScreenButtonType ClickedButtonType)
		{
			if (ClickedButtonType != EConfirmScreenButtonType::Confirmed)
			{
				return;
			}
			
			bIsResettingData = true;
			bool bHasDataFailedToReset = false;
			
			for (UListDataObjectBase* ResettableData : ResettableDataArray)
			{
				if (!ResettableData)
				{
					continue;
				}
				
				if (ResettableData->TryResetBackToDefaultValue())
				{
					Debug::Print(TEXT("Resetting ") + ResettableData->GetDataDisplayName().ToString());
				}
				else
				{
					bHasDataFailedToReset = true;
					Debug::Print(TEXT("Failed to reset ") + ResettableData->GetDataDisplayName().ToString());
				}
			}
			
			if (!bHasDataFailedToReset)
			{
				ResettableDataArray.Empty();
				RemoveActionBinding(ResetActionHandle);
			}
			
			bIsResettingData = false;
		});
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

FString UOptionsWidget::TryGetEntryWidgetClassName(UObject* InOwningListItem) const
{
	if (UUserWidget* EntryWidget = CmonListViewOptionsList->GetEntryWidgetFromItem<UUserWidget>(InOwningListItem))
	{
		return EntryWidget->GetClass()->GetName();
	}
	
	return TEXT("Entry Widget not valid");
}

void UOptionsWidget::OnListViewListDataModified(UListDataObjectBase* ModifiedData, EOptionsListDataModifyReason ModifiedReason)
{
	if (!ModifiedData || bIsResettingData)
	{
		return;
	}
	
	if (ModifiedData->CanResetBackToDefaultValue())
	{
		ResettableDataArray.AddUnique(ModifiedData);
		
		if (!GetActionBindings().Contains(ResetActionHandle))
		{
			AddActionBinding(ResetActionHandle);
		}
	}
	else
	{
		if (ResettableDataArray.Contains(ModifiedData))
		{
			ResettableDataArray.Remove(ModifiedData);
		}
	}
	
	if (ResettableDataArray.IsEmpty())
	{
		RemoveActionBinding(ResetActionHandle);
	}
}

UWidget* UOptionsWidget::NativeGetDesiredFocusTarget() const
{
	if (UObject* SelectedObject = CmonListViewOptionsList->GetSelectedItem())
	{
		if (UUserWidget* SelectedEntryWidget = CmonListViewOptionsList->GetEntryWidgetFromItem(SelectedObject))
		{
			return SelectedEntryWidget;
		}
	}
	
	return Super::NativeGetDesiredFocusTarget();
}
