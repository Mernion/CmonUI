// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CmonTypes/CmonEnumTypes.h"
#include "UObject/Object.h"
#include "CmonTypes/CmonStructTypes.h"
#include "ListDataObjectBase.generated.h"

#define LIST_DATA_ACCESSOR(DataType, PropertyName) \
	FORCEINLINE DataType Get##PropertyName() const { return PropertyName; } \
	void Set##PropertyName(DataType In##PropertyName) { PropertyName = In##PropertyName; }

class UTexture2D;

UCLASS(Abstract)
class CMONUI_API UListDataObjectBase : public UObject
{
	GENERATED_BODY()
	
public:
	DECLARE_MULTICAST_DELEGATE_TwoParams(FOnListDataModifiedDelegate, UListDataObjectBase*, EOptionsListDataModifyReason);
	FOnListDataModifiedDelegate OnListDataModified;
	FOnListDataModifiedDelegate OnDependencyDataModified;
	
	LIST_DATA_ACCESSOR(FName, DataId);
	LIST_DATA_ACCESSOR(FText, DataDisplayName);
	LIST_DATA_ACCESSOR(FText, DescriptionRichText);
	LIST_DATA_ACCESSOR(FText, DisabledRichText);
	LIST_DATA_ACCESSOR(TSoftObjectPtr<UTexture2D>, SoftDescriptionImage);
	LIST_DATA_ACCESSOR(UListDataObjectBase*, ParentData);
	
	void InitDataObject();
	
	virtual TArray<UListDataObjectBase*> GetAllChildListData() const {return TArray<UListDataObjectBase*>(); };
	virtual bool HasAnyChildListData() const {return false; }
	
	void SetShouldApplySettingsImmediately(bool InShouldApplyChangeImmediately) {bShouldApplyChangeImmediately = InShouldApplyChangeImmediately;}
	
	virtual bool HasDefaultValue() const {return false; }
	virtual bool CanResetBackToDefaultValue() const {return false; }
	virtual bool TryResetBackToDefaultValue() {return false; }

	// Read-only access to the current value as a string. Used by data-asset edit conditions
	// to inspect a dependency option's current value. Base returns empty.
	virtual FString GetCurrentValueAsString() const { return FString(); }
	
	void AddEditCondition(const FOptionsDataEditConditionDescriptor& InEditConditionDescriptor);
	
	void AddEditDependencyData(UListDataObjectBase* InDependencyData);
	
	bool IsDataCurrentlyEditable();
	
protected:
	
	virtual void OnDataObjectInitialized();
	virtual void OnEditDependecyDataModified(UListDataObjectBase* ModifiedData, EOptionsListDataModifyReason ModifyReason = EOptionsListDataModifyReason::DirectlyModified);
	
	virtual void NotifyListDataModified(UListDataObjectBase* ModifiedData, EOptionsListDataModifyReason ModifyReason = EOptionsListDataModifyReason::DirectlyModified);
	
	virtual bool CanSetToForcedStringValue(const FString& InForcedStringValue) const {return false; }
	virtual void OnSetToForcedStringValue(const FString& InForcedStringValue) {}

private:

	FName DataId;
	FText DataDisplayName;
	FText DescriptionRichText;
	FText DisabledRichText;
	TSoftObjectPtr<UTexture2D> SoftDescriptionImage;
	
	UPROPERTY(Transient)
	UListDataObjectBase* ParentData;
	
	bool bShouldApplyChangeImmediately = false;
	
	UPROPERTY(Transient)
	TArray<FOptionsDataEditConditionDescriptor> EditConditionDescArray;
};
