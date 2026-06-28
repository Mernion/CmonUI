// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "CmonTypes/CmonStructTypes.h"
#include "OptionEditCondition.generated.h"

class UDataAsset_Option;
class UListDataObjectBase;

/**
 * Authoring object describing whether an option is currently editable.
 * Lives inline (Instanced) inside a UDataAsset_Option. Can be subclassed in C++ or Blueprint.
 * Bridged at runtime into the existing FOptionsDataEditConditionDescriptor.
 */
UCLASS(Abstract, Blueprintable, EditInlineNew, DefaultToInstanced, CollapseCategories)
class CMONUI_API UOptionEditCondition : public UObject
{
	GENERATED_BODY()

public:

	/** Returns true when the owning option should be editable. Override in C++ or Blueprint. */
	UFUNCTION(BlueprintNativeEvent, Category = "Option Edit Condition")
	bool IsConditionMet() const;
	virtual bool IsConditionMet_Implementation() const { return true; }

	/** Resolves runtime references. Called by the registry once all runtime objects are built. */
	virtual void Initialize(UListDataObjectBase* InOwner, UListDataObjectBase* InDependency);

	/** Convenience for Blueprint conditions: current value of the dependency option as a string. */
	UFUNCTION(BlueprintCallable, Category = "Option Edit Condition")
	FString GetDependencyCurrentStringValue() const;

	/** Builds the runtime descriptor consumed by UListDataObjectBase::AddEditCondition. */
	FOptionsDataEditConditionDescriptor CreateDescriptor();

	TObjectPtr<UDataAsset_Option> GetDependencyOption() const { return DependencyOption; }

protected:

	/** Rich text shown to explain why the option is disabled (e.g. "<Disabled>...</>"). */
	UPROPERTY(EditAnywhere, Category = "Option Edit Condition")
	FString DisabledRichReason;

	/** When the condition fails, force the option to this string value. */
	UPROPERTY(EditAnywhere, Category = "Option Edit Condition")
	bool bHasForcedValue = false;

	UPROPERTY(EditAnywhere, Category = "Option Edit Condition", meta = (EditCondition = "bHasForcedValue"))
	FString ForcedStringValue;

	/** Optional dependency option this condition inspects/reacts to (direct asset reference). */
	UPROPERTY(EditAnywhere, Category = "Option Edit Condition")
	TObjectPtr<UDataAsset_Option> DependencyOption;

	UPROPERTY(Transient)
	TObjectPtr<UListDataObjectBase> CachedOwner;

	UPROPERTY(Transient)
	TObjectPtr<UListDataObjectBase> CachedDependency;
};

/**
 * Editable only in a packaged build (disabled in-editor / PIE).
 */
UCLASS(meta = (DisplayName = "Packaged Build Only"))
class CMONUI_API UOptionEditCondition_PackagedBuildOnly : public UOptionEditCondition
{
	GENERATED_BODY()

public:
	virtual bool IsConditionMet_Implementation() const override;
};

/**
 * Editable when the dependency option's current string value equals (or, if bNegate, differs from)
 * the authored ExpectedValue. For enum options the value is the enum entry name (e.g. "Windowed").
 */
UCLASS(meta = (DisplayName = "Dependency Value Equals"))
class CMONUI_API UOptionEditCondition_DependencyValueEquals : public UOptionEditCondition
{
	GENERATED_BODY()

public:
	virtual bool IsConditionMet_Implementation() const override;

protected:
	UPROPERTY(EditAnywhere, Category = "Option Edit Condition")
	FString ExpectedValue;

	/** Invert the comparison: editable when the dependency value does NOT equal ExpectedValue. */
	UPROPERTY(EditAnywhere, Category = "Option Edit Condition")
	bool bNegate = false;
};
