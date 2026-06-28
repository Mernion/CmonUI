// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/Options/OptionsDataRegistry.h"

#include "Settings/CmonDeveloperSettings.h"
#include "DataAssets/DataAsset_Option.h"
#include "DataAssets/DataAsset_OptionsTabConfig.h"
#include "DataAssets/OptionEditCondition.h"
#include "Widgets/Options/DataObjects/ListDataObjectCollection.h"

void UOptionsDataRegistry::InitOptionsDataRegistry(ULocalPlayer* InOwningLocalPlayer)
{
	const UCmonDeveloperSettings* DeveloperSettings = GetDefault<UCmonDeveloperSettings>();
	checkf(DeveloperSettings, TEXT("UCmonDeveloperSettings is unavailable"));

	FOnOptionDataObjectCreated RegisterDelegate;
	RegisterDelegate.BindUObject(this, &UOptionsDataRegistry::HandleOptionDataObjectCreated);

	// Pass 1: build every tab's runtime tree and register (asset -> runtime object) pairs.
	for (const TSoftObjectPtr<UDataAsset_OptionsTabConfig>& SoftTabConfig : DeveloperSettings->OptionsTabConfigs)
	{
		UDataAsset_OptionsTabConfig* TabConfig = SoftTabConfig.LoadSynchronous();
		if (!TabConfig)
		{
			continue;
		}

		UListDataObjectCollection* TabCollection = TabConfig->BuildTabCollection(this, InOwningLocalPlayer, RegisterDelegate);
		if (TabCollection)
		{
			RegisteredOptionsTabCollections.Add(TabCollection);
		}
	}

	// Pass 2: now that all runtime objects exist, wire dependencies and edit conditions.
	ResolveDependenciesAndConditions();

	OptionAssetToObjectMap.Empty();
}

void UOptionsDataRegistry::HandleOptionDataObjectCreated(UDataAsset_Option* InOptionAsset, UListDataObjectBase* InRuntimeObject)
{
	if (InOptionAsset && InRuntimeObject)
	{
		OptionAssetToObjectMap.Add(InOptionAsset, InRuntimeObject);
	}
}

UListDataObjectBase* UOptionsDataRegistry::ResolveRuntimeObject(UDataAsset_Option* InOptionAsset) const
{
	if (!InOptionAsset)
	{
		return nullptr;
	}

	const TObjectPtr<UListDataObjectBase>* Found = OptionAssetToObjectMap.Find(InOptionAsset);
	return Found ? *Found : nullptr;
}

void UOptionsDataRegistry::ResolveDependenciesAndConditions()
{
	for (const TPair<TObjectPtr<UDataAsset_Option>, TObjectPtr<UListDataObjectBase>>& Pair : OptionAssetToObjectMap)
	{
		UDataAsset_Option* OptionAsset = Pair.Key;
		UListDataObjectBase* OwnerObject = Pair.Value;
		if (!OptionAsset || !OwnerObject)
		{
			continue;
		}

		// Plain edit dependencies (re-evaluate this option when those change).
		for (const TObjectPtr<UDataAsset_Option>& DependencyAsset : OptionAsset->GetEditDependencies())
		{
			if (UListDataObjectBase* DependencyObject = ResolveRuntimeObject(DependencyAsset))
			{
				OwnerObject->AddEditDependencyData(DependencyObject);
			}
		}

		// Inline edit conditions: resolve their dependency, wire reactivity, then add the descriptor.
		for (const TObjectPtr<UOptionEditCondition>& EditCondition : OptionAsset->GetEditConditions())
		{
			if (!EditCondition)
			{
				continue;
			}

			UListDataObjectBase* DependencyObject = ResolveRuntimeObject(EditCondition->GetDependencyOption());
			EditCondition->Initialize(OwnerObject, DependencyObject);

			if (DependencyObject)
			{
				OwnerObject->AddEditDependencyData(DependencyObject);
			}

			OwnerObject->AddEditCondition(EditCondition->CreateDescriptor());
		}
	}
}

TArray<UListDataObjectBase*> UOptionsDataRegistry::GetListSourceItemsBySelectedTabId(const FName& InSelectedTabId) const
{
	UListDataObjectCollection* const* FoundTabCollectionPtr = RegisteredOptionsTabCollections.FindByPredicate([InSelectedTabId](UListDataObjectCollection* InTabCollection)
	{
		return InTabCollection->GetDataId() == InSelectedTabId;
	});

	checkf(FoundTabCollectionPtr, TEXT("Couldn't find tab collection with id '%s'"), *InSelectedTabId.ToString());

	UListDataObjectCollection* FoundTabCollection = *FoundTabCollectionPtr;

	TArray<UListDataObjectBase*> AllChildListItems;

	for (UListDataObjectBase* ChildListData : FoundTabCollection->GetAllChildListData())
	{
		if (!ChildListData)
		{
			continue;
		}

		AllChildListItems.Add(ChildListData);

		if (ChildListData->HasAnyChildListData())
		{
			FindChildListDataRecursively(ChildListData, AllChildListItems);
		}
	}

	return AllChildListItems;
}

void UOptionsDataRegistry::FindChildListDataRecursively(UListDataObjectBase* InParentData, TArray<UListDataObjectBase*>& OutFoundChildListData) const
{
	if (!InParentData && !InParentData->HasAnyChildListData())
	{
		return;
	}

	for (UListDataObjectBase* SubChildListData : InParentData->GetAllChildListData())
	{
		if (!SubChildListData)
		{
			continue;
		}

		OutFoundChildListData.Add(SubChildListData);

		if (SubChildListData->HasAnyChildListData())
		{
			FindChildListDataRecursively(SubChildListData, OutFoundChildListData);
		}
	}
}
