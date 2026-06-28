// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "OptionsDataRegistry.generated.h"

class UDataAsset_Option;
class UListDataObjectCollection;
class UListDataObjectBase;
/**
 *
 */
UCLASS()
class CMONUI_API UOptionsDataRegistry : public UObject
{
	GENERATED_BODY()

public:
	void InitOptionsDataRegistry(ULocalPlayer* InOwningLocalPlayer);

	const TArray<UListDataObjectCollection*>& GetRegisteredOptionsTabCollections() const {return RegisteredOptionsTabCollections;};

	TArray<UListDataObjectBase*> GetListSourceItemsBySelectedTabId(const FName& InSelectedTabId) const;

private:

	void FindChildListDataRecursively(UListDataObjectBase* InParentData, TArray<UListDataObjectBase*>& OutFoundChildListData) const;

	// Pass 2: resolves direct option-asset references (dependencies, edit conditions) into runtime objects.
	void ResolveDependenciesAndConditions();

	UListDataObjectBase* ResolveRuntimeObject(UDataAsset_Option* InOptionAsset) const;

	void HandleOptionDataObjectCreated(UDataAsset_Option* InOptionAsset, UListDataObjectBase* InRuntimeObject);

	UPROPERTY(Transient)
	TArray<UListDataObjectCollection*> RegisteredOptionsTabCollections;

	// GC-safe scratch map (definition asset -> created runtime object), cleared after init.
	UPROPERTY(Transient)
	TMap<TObjectPtr<UDataAsset_Option>, TObjectPtr<UListDataObjectBase>> OptionAssetToObjectMap;
};
