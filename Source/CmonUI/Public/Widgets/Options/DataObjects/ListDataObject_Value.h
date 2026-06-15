// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Widgets/Options/DataObjects/ListDataObjectBase.h"
#include "ListDataObject_Value.generated.h"

class FOptionsDataInteractionHelper;
class UDataAsset_DataListEntryMapping;
/**
 * 
 */
UCLASS(Abstract)
class CMONUI_API UListDataObject_Value : public UListDataObjectBase
{
	GENERATED_BODY()
	
public:
	
	void SetDataDynamicGetter(const TSharedPtr<FOptionsDataInteractionHelper>& InDataDynamicGetter);
	void SetDataDynamicSetter(const TSharedPtr<FOptionsDataInteractionHelper>& InDataDynamicSetter);
	
	virtual bool HasDefaultValue() const override {return DefaultStringValue.IsSet(); }
	void SetDefaultValueFromString(const FString& InDefaultValue) {DefaultStringValue = InDefaultValue;}
	
protected:
	
	FString GetDefaultValueAsString() const {return DefaultStringValue.GetValue();}
	
	TSharedPtr<FOptionsDataInteractionHelper> DataDynamicGetter;
	TSharedPtr<FOptionsDataInteractionHelper> DataDynamicSetter;
	
private:
	TOptional<FString> DefaultStringValue;
	
};
