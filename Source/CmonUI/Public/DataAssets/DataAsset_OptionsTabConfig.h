// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "DataAsset_OptionsTabConfig.generated.h"

class UListDataObjectCollection;
class UListDataObjectBase;
class UDataAsset_Option;
class ULocalPlayer;

/** Callback used by tab configs to register a (definition asset -> runtime object) pair with the registry. */
DECLARE_DELEGATE_TwoParams(FOnOptionDataObjectCreated, UDataAsset_Option* /*OptionAsset*/, UListDataObjectBase* /*RuntimeObject*/);

/**
 * One category inside a tab: an optional header + references to option assets.
 * Empty DisplayName means the options are placed directly under the tab (no visible header).
 */
USTRUCT()
struct FOptionsCategoryDefinition
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	FName CategoryId;

	UPROPERTY(EditAnywhere)
	FText DisplayName;

	UPROPERTY(EditAnywhere)
	TArray<TObjectPtr<UDataAsset_Option>> Options;
};

/**
 * Authoring asset describing one options tab. Abstract base; concrete subclasses decide how the
 * tab's runtime collection tree is built (static option references vs. runtime-generated key remap).
 */
UCLASS(Abstract)
class CMONUI_API UDataAsset_OptionsTabConfig : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:

	FName GetTabId() const { return TabId; }

	/** Builds and returns the root collection for this tab. RegisterObject records each created option. */
	virtual UListDataObjectCollection* BuildTabCollection(
		UObject* Owner,
		ULocalPlayer* OwningPlayer,
		const FOnOptionDataObjectCreated& RegisterObject) const PURE_VIRTUAL(UDataAsset_OptionsTabConfig::BuildTabCollection, return nullptr;);

protected:

	UListDataObjectCollection* CreateRootCollection(UObject* Owner) const;

	UPROPERTY(EditAnywhere, Category = "Tab")
	FName TabId;

	UPROPERTY(EditAnywhere, Category = "Tab")
	FText TabDisplayName;
};

/**
 * Standard tab: categories grouping references to option assets (Gameplay / Audio / Video).
 */
UCLASS(meta = (DisplayName = "Options Tab (Standard)"))
class CMONUI_API UDataAsset_OptionsTabConfig_Standard : public UDataAsset_OptionsTabConfig
{
	GENERATED_BODY()

public:
	virtual UListDataObjectCollection* BuildTabCollection(
		UObject* Owner,
		ULocalPlayer* OwningPlayer,
		const FOnOptionDataObjectCreated& RegisterObject) const override;

#if WITH_EDITOR
	virtual EDataValidationResult IsDataValid(class FDataValidationContext& Context) const override;
#endif

protected:
	UPROPERTY(EditAnywhere, Category = "Tab")
	TArray<FOptionsCategoryDefinition> Categories;
};

/**
 * Control tab: key-remap options generated at runtime from the Enhanced Input mappable key profiles.
 */
UCLASS(meta = (DisplayName = "Options Tab (Key Remap)"))
class CMONUI_API UDataAsset_OptionsTabConfig_KeyRemap : public UDataAsset_OptionsTabConfig
{
	GENERATED_BODY()

public:
	virtual UListDataObjectCollection* BuildTabCollection(
		UObject* Owner,
		ULocalPlayer* OwningPlayer,
		const FOnOptionDataObjectCreated& RegisterObject) const override;

protected:
	UPROPERTY(EditAnywhere, Category = "Tab|Key Remap")
	FName KeyboardMouseCategoryId = FName("KeyboardMouseCategoryCollection");

	UPROPERTY(EditAnywhere, Category = "Tab|Key Remap")
	FText KeyboardMouseCategoryDisplayName;
};
