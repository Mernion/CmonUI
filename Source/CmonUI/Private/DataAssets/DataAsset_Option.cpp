// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAssets/DataAsset_Option.h"

#include "UObject/Class.h"
#include "Settings/CmonGameUserSettings.h"
#include "Widgets/Options/OptionsDataInteractionHelper.h"
#include "Widgets/Options/DataObjects/ListDataObject_Value.h"
#include "Widgets/Options/DataObjects/ListDataObject_String.h"
#include "Widgets/Options/DataObjects/ListDataObject_Scalar.h"
#include "Widgets/Options/DataObjects/ListDataObject_StringResolution.h"

#if WITH_EDITOR
#include "Misc/DataValidation.h"

#define LOCTEXT_NAMESPACE "DataAssetOption"
#endif

void UDataAsset_Option::ApplyCommonFields(UListDataObjectBase* Target) const
{
	if (!Target)
	{
		return;
	}

	Target->SetDataId(DataId);
	Target->SetDataDisplayName(DisplayName);
	Target->SetDescriptionRichText(DescriptionRichText);
	Target->SetSoftDescriptionImage(SoftDescriptionImage);
	Target->SetShouldApplySettingsImmediately(bApplyImmediately);
}

void UDataAsset_Option::ApplyGetterSetter(UListDataObject_Value* Target) const
{
	if (!Target)
	{
		return;
	}

	if (!GetterFunctionName.IsNone())
	{
		Target->SetDataDynamicGetter(MakeShared<FOptionsDataInteractionHelper>(GetterFunctionName.ToString()));
	}

	if (!SetterFunctionName.IsNone())
	{
		Target->SetDataDynamicSetter(MakeShared<FOptionsDataInteractionHelper>(SetterFunctionName.ToString()));
	}
}

TArray<FString> UDataAsset_Option::GetSettingsFunctionOptions()
{
	TArray<FString> FunctionNames;
	FunctionNames.Add(FString(TEXT("None")));

	for (TFieldIterator<UFunction> It(UCmonGameUserSettings::StaticClass()); It; ++It)
	{
		FunctionNames.Add(It->GetName());
	}

	FunctionNames.Sort();
	return FunctionNames;
}

#if WITH_EDITOR
EDataValidationResult UDataAsset_Option::IsDataValid(FDataValidationContext& Context) const
{
	EDataValidationResult Result = Super::IsDataValid(Context);

	if (DataId.IsNone())
	{
		Context.AddError(LOCTEXT("MissingDataId", "Option has no DataId set."));
		Result = EDataValidationResult::Invalid;
	}

	const UClass* SettingsClass = UCmonGameUserSettings::StaticClass();
	if (!GetterFunctionName.IsNone() && !SettingsClass->FindFunctionByName(GetterFunctionName))
	{
		Context.AddError(FText::Format(LOCTEXT("BadGetter", "GetterFunctionName '{0}' does not exist on UCmonGameUserSettings."), FText::FromName(GetterFunctionName)));
		Result = EDataValidationResult::Invalid;
	}

	if (!SetterFunctionName.IsNone() && !SettingsClass->FindFunctionByName(SetterFunctionName))
	{
		Context.AddError(FText::Format(LOCTEXT("BadSetter", "SetterFunctionName '{0}' does not exist on UCmonGameUserSettings."), FText::FromName(SetterFunctionName)));
		Result = EDataValidationResult::Invalid;
	}

	return Result;
}
#endif

UListDataObjectBase* UDataAsset_Option_String::CreateListDataObject(UObject* Outer) const
{
	UListDataObject_String* DataObject = NewObject<UListDataObject_String>(Outer);
	ApplyCommonFields(DataObject);

	for (const FOptionStringEntry& Entry : Options)
	{
		DataObject->AddDynamicOption(Entry.Value, Entry.DisplayText);
	}

	if (!DefaultValue.IsEmpty())
	{
		DataObject->SetDefaultValueFromString(DefaultValue);
	}

	ApplyGetterSetter(DataObject);
	return DataObject;
}

UListDataObjectBase* UDataAsset_Option_StringBool::CreateListDataObject(UObject* Outer) const
{
	UListDataObject_StringBool* DataObject = NewObject<UListDataObject_StringBool>(Outer);
	ApplyCommonFields(DataObject);

	if (!TrueDisplayText.IsEmpty())
	{
		DataObject->OverrideTrueDisplayText(TrueDisplayText);
	}

	if (!FalseDisplayText.IsEmpty())
	{
		DataObject->OverrideFalseDisplayText(FalseDisplayText);
	}

	if (bDefaultValue)
	{
		DataObject->SetTrueAsDefaultValue();
	}
	else
	{
		DataObject->SetFalseAsDefaultValue();
	}

	ApplyGetterSetter(DataObject);
	return DataObject;
}

UListDataObjectBase* UDataAsset_Option_StringInteger::CreateListDataObject(UObject* Outer) const
{
	UListDataObject_StringInteger* DataObject = NewObject<UListDataObject_StringInteger>(Outer);
	ApplyCommonFields(DataObject);

	for (const FOptionIntegerEntry& Entry : Options)
	{
		DataObject->AddIntegerOption(Entry.Value, Entry.DisplayText);
	}

	if (bHasDefaultValue)
	{
		DataObject->SetDefaultValueFromString(LexToString(DefaultValue));
	}

	ApplyGetterSetter(DataObject);
	return DataObject;
}

UListDataObjectBase* UDataAsset_Option_StringEnum::CreateListDataObject(UObject* Outer) const
{
	UListDataObject_StringEnum* DataObject = NewObject<UListDataObject_StringEnum>(Outer);
	ApplyCommonFields(DataObject);

	if (Enum)
	{
		for (const FOptionEnumEntry& Entry : Options)
		{
			DataObject->AddDynamicOption(Enum->GetNameStringByValue(Entry.EnumValue), Entry.DisplayText);
		}

		if (bHasDefaultValue)
		{
			DataObject->SetDefaultValueFromString(Enum->GetNameStringByValue(DefaultEnumValue));
		}
	}

	ApplyGetterSetter(DataObject);
	return DataObject;
}

#if WITH_EDITOR
EDataValidationResult UDataAsset_Option_StringEnum::IsDataValid(FDataValidationContext& Context) const
{
	EDataValidationResult Result = Super::IsDataValid(Context);

	if (!Enum)
	{
		Context.AddError(LOCTEXT("MissingEnum", "Enum option has no Enum assigned."));
		Result = EDataValidationResult::Invalid;
	}

	return Result;
}
#endif

UListDataObjectBase* UDataAsset_Option_Scalar::CreateListDataObject(UObject* Outer) const
{
	UListDataObject_Scalar* DataObject = NewObject<UListDataObject_Scalar>(Outer);
	ApplyCommonFields(DataObject);

	DataObject->SetDisplayValueRange(TRange<float>(DisplayValueMin, DisplayValueMax));
	DataObject->SetOutputValueRange(TRange<float>(OutputValueMin, OutputValueMax));
	DataObject->SetSliderStepSize(SliderStepSize);
	DataObject->SetDisplayNumericType(DisplayNumericType);
	DataObject->SetNumberFormattingOptions(
		bUseDecimal
			? UListDataObject_Scalar::WithDecimal(MaxFractionalDigits)
			: UListDataObject_Scalar::NoDecimal());

	if (bHasDefaultValue)
	{
		DataObject->SetDefaultValueFromString(LexToString(DefaultValue));
	}

	ApplyGetterSetter(DataObject);
	return DataObject;
}

UListDataObjectBase* UDataAsset_Option_Resolution::CreateListDataObject(UObject* Outer) const
{
	UListDataObject_StringResolution* DataObject = NewObject<UListDataObject_StringResolution>(Outer);
	ApplyCommonFields(DataObject);
	DataObject->InitResolutionValues();
	ApplyGetterSetter(DataObject);
	return DataObject;
}

#if WITH_EDITOR
#undef LOCTEXT_NAMESPACE
#endif
