// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "UserSettings/EnhancedInputUserSettings.h"

#include "CoreMinimal.h"
#include "CommonInputTypeEnum.h"
#include "Widgets/Options/DataObjects/ListDataObjectBase.h"
#include "ListDataObject_KeyRemap.generated.h"

struct FPlayerKeyMapping;
class UEnhancedPlayerMappableKeyProfile;
class UEnhancedInputUserSettings;
/**
 * 
 */
UCLASS()
class CMONUI_API UListDataObject_KeyRemap : public UListDataObjectBase
{
	GENERATED_BODY()

public:
	
	void InitKeyRemapData(UEnhancedInputUserSettings* InOwningInputUserSettings, UEnhancedPlayerMappableKeyProfile* InKeyProfile, ECommonInputType InDesiredInputKeyType, const FPlayerKeyMapping& InOwningPlayerKeyMapping);
	
	FSlateBrush GetIconFromCurrentKey() const;
	
	ECommonInputType GetDesiredInputKeyType() const {return CachedDesiredInputKeyType;}
	
	void BindNewInputKey(const FKey& InNewKey);
	
	virtual bool HasDefaultValue() const override;
	virtual bool CanResetBackToDefaultValue() const override;
	virtual bool TryResetBackToDefaultValue() override;
	
private:
	
	FPlayerKeyMapping* GetOwningPlayerKeyMapping() const;
	
	UPROPERTY(Transient)
	UEnhancedInputUserSettings* CachedEnhancedInputUserSettings;
	
	UPROPERTY(Transient)
	UEnhancedPlayerMappableKeyProfile* CachedOwningPlayerKeyProfile;
	
	ECommonInputType CachedDesiredInputKeyType;
	
	FName CachedOwningMappingName;
	
	EPlayerMappableKeySlot CachedOwningMappableKeySlot;
	
};
