// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonNumericTextBlock.h"
#include "ListDataObject_Value.h"
#include "Widgets/Options/DataObjects/ListDataObject_Value.h"
#include "ListDataObject_Scalar.generated.h"

/**
 * 
 */
UCLASS()
class CMONUI_API UListDataObject_Scalar : public UListDataObject_Value
{
	GENERATED_BODY()
	
public:
	
	LIST_DATA_ACCESSOR(TRange<float>, DisplayValueRange);
	LIST_DATA_ACCESSOR(TRange<float>, OutputValueRange);
	LIST_DATA_ACCESSOR(float, SliderStepSize);
	LIST_DATA_ACCESSOR(ECommonNumericType, DisplayNumericType);
	LIST_DATA_ACCESSOR(FCommonNumberFormattingOptions, NumberFormattingOptions);
	
	static FCommonNumberFormattingOptions NoDecimal();
	static FCommonNumberFormattingOptions WithDecimal(int32 NumFractDigit);
	
	float GetCurrentValue() const;
	void SetCurrentValue(float InNewValue);
	
protected:
	virtual bool CanResetBackToDefaultValue() const override;
	virtual bool TryResetBackToDefaultValue()  override;
	
	virtual void OnEditDependecyDataModified(UListDataObjectBase* ModifiedData, EOptionsListDataModifyReason ModifyReason = EOptionsListDataModifyReason::DirectlyModified) override;
	
private:
	float StringToFloat(const FString& InStringValue) const;
	
	TRange<float> DisplayValueRange = TRange<float>(0.0f, 1.f);
	TRange<float> OutputValueRange = TRange<float>(0.0f, 1.f);
	float SliderStepSize = 0.1f;
	
	ECommonNumericType DisplayNumericType = ECommonNumericType::Number;
	FCommonNumberFormattingOptions NumberFormattingOptions;
	
	
};
