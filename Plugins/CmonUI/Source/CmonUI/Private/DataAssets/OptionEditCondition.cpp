// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAssets/OptionEditCondition.h"

#include "Widgets/Options/DataObjects/ListDataObjectBase.h"

void UOptionEditCondition::Initialize(UListDataObjectBase* InOwner, UListDataObjectBase* InDependency)
{
	CachedOwner = InOwner;
	CachedDependency = InDependency;
}

FString UOptionEditCondition::GetDependencyCurrentStringValue() const
{
	return CachedDependency ? CachedDependency->GetCurrentValueAsString() : FString();
}

FOptionsDataEditConditionDescriptor UOptionEditCondition::CreateDescriptor()
{
	FOptionsDataEditConditionDescriptor Descriptor;

	TWeakObjectPtr<UOptionEditCondition> WeakThis(this);
	Descriptor.SetEditConditionFunc([WeakThis]() -> bool
	{
		return WeakThis.IsValid() ? WeakThis->IsConditionMet() : true;
	});

	if (!DisabledRichReason.IsEmpty())
	{
		Descriptor.SetDisabledRichReason(DisabledRichReason);
	}

	if (bHasForcedValue)
	{
		Descriptor.SetDisabledForcedStringValue(ForcedStringValue);
	}

	return Descriptor;
}

bool UOptionEditCondition_PackagedBuildOnly::IsConditionMet_Implementation() const
{
	const bool bIsInEditor = GIsEditor || GIsPlayInEditorWorld;
	return !bIsInEditor;
}

bool UOptionEditCondition_DependencyValueEquals::IsConditionMet_Implementation() const
{
	const bool bValuesEqual = GetDependencyCurrentStringValue() == ExpectedValue;
	return bNegate ? !bValuesEqual : bValuesEqual;
}
