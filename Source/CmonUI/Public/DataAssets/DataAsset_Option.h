// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "CommonNumericTextBlock.h"
#include "DataAsset_Option.generated.h"

class UListDataObjectBase;
class UListDataObject_Value;
class UOptionEditCondition;
class UTexture2D;
class UEnum;

/** One selectable string option: stored value + display text. */
USTRUCT()
struct FOptionStringEntry
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	FString Value;

	UPROPERTY(EditAnywhere)
	FText DisplayText;
};

/** One selectable integer option: stored value + display text. */
USTRUCT()
struct FOptionIntegerEntry
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	int32 Value = 0;

	UPROPERTY(EditAnywhere)
	FText DisplayText;
};

/** One selectable enum option: enum value + display text. */
USTRUCT()
struct FOptionEnumEntry
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	int32 EnumValue = 0;

	UPROPERTY(EditAnywhere)
	FText DisplayText;
};

/**
 * Authoring asset for a single option. Reusable, referenced from tab/category configs.
 * Builds the matching transient UListDataObject_* runtime object via CreateListDataObject.
 */
UCLASS(Abstract)
class CMONUI_API UDataAsset_Option : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:

	/** Creates and returns the runtime data object. Subclasses build their concrete type. */
	virtual UListDataObjectBase* CreateListDataObject(UObject* Outer) const PURE_VIRTUAL(UDataAsset_Option::CreateListDataObject, return nullptr;);

	const TArray<TObjectPtr<UOptionEditCondition>>& GetEditConditions() const { return EditConditions; }
	const TArray<TObjectPtr<UDataAsset_Option>>& GetEditDependencies() const { return EditDependencies; }

#if WITH_EDITOR
	virtual EDataValidationResult IsDataValid(class FDataValidationContext& Context) const override;
#endif

protected:

	/** Applies DataId/DisplayName/Description/Image/ApplyImmediately onto the runtime object. */
	void ApplyCommonFields(UListDataObjectBase* Target) const;

	/** Binds the dynamic getter/setter from the authored function names. */
	void ApplyGetterSetter(UListDataObject_Value* Target) const;

	/** Provides the dropdown of valid UCmonGameUserSettings function names for getter/setter pickers. */
	UFUNCTION()
	static TArray<FString> GetSettingsFunctionOptions();

	UPROPERTY(EditAnywhere, Category = "Option")
	FName DataId;

	UPROPERTY(EditAnywhere, Category = "Option")
	FText DisplayName;

	UPROPERTY(EditAnywhere, Category = "Option", meta = (MultiLine = true))
	FText DescriptionRichText;

	UPROPERTY(EditAnywhere, Category = "Option")
	TSoftObjectPtr<UTexture2D> SoftDescriptionImage;

	UPROPERTY(EditAnywhere, Category = "Option|Binding", meta = (GetOptions = "GetSettingsFunctionOptions"))
	FName GetterFunctionName;

	UPROPERTY(EditAnywhere, Category = "Option|Binding", meta = (GetOptions = "GetSettingsFunctionOptions"))
	FName SetterFunctionName;

	UPROPERTY(EditAnywhere, Category = "Option|Binding")
	bool bApplyImmediately = false;

	/** Inline edit-availability checks (Blueprintable). */
	UPROPERTY(EditAnywhere, Instanced, Category = "Option|Conditions")
	TArray<TObjectPtr<UOptionEditCondition>> EditConditions;

	/** Other options whose changes should re-evaluate this option (direct references). */
	UPROPERTY(EditAnywhere, Category = "Option|Conditions")
	TArray<TObjectPtr<UDataAsset_Option>> EditDependencies;
};

/** Dropdown / rotator of arbitrary string values. */
UCLASS(meta = (DisplayName = "Option (String)"))
class CMONUI_API UDataAsset_Option_String : public UDataAsset_Option
{
	GENERATED_BODY()

public:
	virtual UListDataObjectBase* CreateListDataObject(UObject* Outer) const override;

protected:
	UPROPERTY(EditAnywhere, Category = "Option|String")
	TArray<FOptionStringEntry> Options;

	UPROPERTY(EditAnywhere, Category = "Option|String")
	FString DefaultValue;
};

/** Boolean toggle with overridable true/false display text. */
UCLASS(meta = (DisplayName = "Option (Bool)"))
class CMONUI_API UDataAsset_Option_StringBool : public UDataAsset_Option
{
	GENERATED_BODY()

public:
	virtual UListDataObjectBase* CreateListDataObject(UObject* Outer) const override;

protected:
	UPROPERTY(EditAnywhere, Category = "Option|Bool")
	FText TrueDisplayText;

	UPROPERTY(EditAnywhere, Category = "Option|Bool")
	FText FalseDisplayText;

	UPROPERTY(EditAnywhere, Category = "Option|Bool")
	bool bDefaultValue = false;
};

/** Dropdown of integer-backed values (e.g. scalability levels). */
UCLASS(meta = (DisplayName = "Option (Integer)"))
class CMONUI_API UDataAsset_Option_StringInteger : public UDataAsset_Option
{
	GENERATED_BODY()

public:
	virtual UListDataObjectBase* CreateListDataObject(UObject* Outer) const override;

protected:
	UPROPERTY(EditAnywhere, Category = "Option|Integer")
	TArray<FOptionIntegerEntry> Options;

	UPROPERTY(EditAnywhere, Category = "Option|Integer")
	bool bHasDefaultValue = false;

	UPROPERTY(EditAnywhere, Category = "Option|Integer", meta = (EditCondition = "bHasDefaultValue"))
	int32 DefaultValue = 0;
};

/** Dropdown of UEnum-backed values. Stored string is the enum entry name. */
UCLASS(meta = (DisplayName = "Option (Enum)"))
class CMONUI_API UDataAsset_Option_StringEnum : public UDataAsset_Option
{
	GENERATED_BODY()

public:
	virtual UListDataObjectBase* CreateListDataObject(UObject* Outer) const override;

#if WITH_EDITOR
	virtual EDataValidationResult IsDataValid(class FDataValidationContext& Context) const override;
#endif

protected:
	UPROPERTY(EditAnywhere, Category = "Option|Enum")
	TObjectPtr<UEnum> Enum;

	UPROPERTY(EditAnywhere, Category = "Option|Enum")
	TArray<FOptionEnumEntry> Options;

	UPROPERTY(EditAnywhere, Category = "Option|Enum")
	bool bHasDefaultValue = false;

	UPROPERTY(EditAnywhere, Category = "Option|Enum", meta = (EditCondition = "bHasDefaultValue"))
	int32 DefaultEnumValue = 0;
};

/** Slider-backed scalar value with display/output ranges. */
UCLASS(meta = (DisplayName = "Option (Scalar)"))
class CMONUI_API UDataAsset_Option_Scalar : public UDataAsset_Option
{
	GENERATED_BODY()

public:
	virtual UListDataObjectBase* CreateListDataObject(UObject* Outer) const override;

protected:
	UPROPERTY(EditAnywhere, Category = "Option|Scalar")
	float DisplayValueMin = 0.f;

	UPROPERTY(EditAnywhere, Category = "Option|Scalar")
	float DisplayValueMax = 1.f;

	UPROPERTY(EditAnywhere, Category = "Option|Scalar")
	float OutputValueMin = 0.f;

	UPROPERTY(EditAnywhere, Category = "Option|Scalar")
	float OutputValueMax = 1.f;

	UPROPERTY(EditAnywhere, Category = "Option|Scalar")
	float SliderStepSize = 0.01f;

	UPROPERTY(EditAnywhere, Category = "Option|Scalar")
	ECommonNumericType DisplayNumericType = ECommonNumericType::Number;

	UPROPERTY(EditAnywhere, Category = "Option|Scalar")
	bool bUseDecimal = false;

	UPROPERTY(EditAnywhere, Category = "Option|Scalar", meta = (EditCondition = "bUseDecimal"))
	int32 MaxFractionalDigits = 2;

	UPROPERTY(EditAnywhere, Category = "Option|Scalar")
	bool bHasDefaultValue = false;

	UPROPERTY(EditAnywhere, Category = "Option|Scalar", meta = (EditCondition = "bHasDefaultValue"))
	float DefaultValue = 0.f;
};

/** Screen resolution dropdown (auto-populated from supported resolutions). */
UCLASS(meta = (DisplayName = "Option (Resolution)"))
class CMONUI_API UDataAsset_Option_Resolution : public UDataAsset_Option
{
	GENERATED_BODY()

public:
	virtual UListDataObjectBase* CreateListDataObject(UObject* Outer) const override;
};
