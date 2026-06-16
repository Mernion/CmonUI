// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/Options/ListEntries/CmonListEntry_Scalar.h"

#include "AnalogSlider.h"
#include "IMediaCache.h"
#include "Widgets/Options/DataObjects/ListDataObject_Scalar.h"

void UCmonListEntry_Scalar::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	AnalogSliderSettingSlider->OnValueChanged.AddUniqueDynamic(this, &ThisClass::OnSliderValueChanged);
	AnalogSliderSettingSlider->OnMouseCaptureBegin.AddUniqueDynamic(this, &ThisClass::OnSliderMouseCaptureBegin);
}

void UCmonListEntry_Scalar::OnSliderValueChanged(float Value)
{
	if (CachedOwningScalarDataObject)
	{
		CachedOwningScalarDataObject->SetCurrentValue(Value);
	}
}

void UCmonListEntry_Scalar::OnSliderMouseCaptureBegin()
{
	SelectedThisEntryWidget();
}

void UCmonListEntry_Scalar::OnOwningListDataObjectSet(UListDataObjectBase* InOwningListDataObject)
{
	Super::OnOwningListDataObjectSet(InOwningListDataObject);
	
    CachedOwningScalarDataObject = CastChecked<UListDataObject_Scalar>(InOwningListDataObject);
	
	CommonNumericSettingValue->SetNumericType(CachedOwningScalarDataObject->GetDisplayNumericType());
	CommonNumericSettingValue->FormattingSpecification = CachedOwningScalarDataObject->GetNumberFormattingOptions();
	CommonNumericSettingValue->SetCurrentValue(CachedOwningScalarDataObject->GetCurrentValue());
	
	AnalogSliderSettingSlider->SetMinValue(CachedOwningScalarDataObject->GetDisplayValueRange().GetLowerBoundValue());
	AnalogSliderSettingSlider->SetMaxValue(CachedOwningScalarDataObject->GetDisplayValueRange().GetUpperBoundValue());
	AnalogSliderSettingSlider->SetStepSize(CachedOwningScalarDataObject->GetSliderStepSize());
	AnalogSliderSettingSlider->SetValue(CachedOwningScalarDataObject->GetCurrentValue());
}

void UCmonListEntry_Scalar::OnOwningListDataObjectModified(UListDataObjectBase* OwningModifiedData, EOptionsListDataModifyReason ModifiedReason)
{
	if (CachedOwningScalarDataObject)
	{
		CommonNumericSettingValue->SetCurrentValue(CachedOwningScalarDataObject->GetCurrentValue());
		AnalogSliderSettingSlider->SetValue(CachedOwningScalarDataObject->GetCurrentValue());
	}
}


