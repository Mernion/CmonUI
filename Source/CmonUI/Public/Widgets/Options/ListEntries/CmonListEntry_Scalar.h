// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Widgets/Options/DataObjects/ListDataObject_Scalar.h"
#include "Widgets/Options/ListEntries/CmonListEntryBase.h"
#include "CmonListEntry_Scalar.generated.h"

class UCommonNumericTextBlock;
class UAnalogSlider;

UCLASS(Abstract, BlueprintType, meta = (DisableNativeTick))
class CMONUI_API UCmonListEntry_Scalar : public UCmonListEntryBase
{
	GENERATED_BODY()
	
protected:
	
	virtual void NativeOnInitialized() override;
	
	virtual void OnOwningListDataObjectSet(UListDataObjectBase* InOwningListDataObject) override;
	virtual void OnOwningListDataObjectModified(UListDataObjectBase* OwningModifiedData, EOptionsListDataModifyReason ModifiedReason) override;
	
private:
	
	UFUNCTION()
	void OnSliderValueChanged(float Value);
	
	UFUNCTION()
	void OnSliderMouseCaptureBegin();
	
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget, AllowPrivateAccess = "true"))
	UCommonNumericTextBlock* CommonNumericSettingValue;
	
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget, AllowPrivateAccess = "true"))
	UAnalogSlider* AnalogSliderSettingSlider;
	
	UPROPERTY(Transient)
	UListDataObject_Scalar* CachedOwningScalarDataObject;
	
};
