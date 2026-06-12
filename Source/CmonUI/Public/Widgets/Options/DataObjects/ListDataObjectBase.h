// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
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
	LIST_DATA_ACCESSOR(FName, DataId);
	LIST_DATA_ACCESSOR(FText, DataDisplayName);
	LIST_DATA_ACCESSOR(FText, DescriptionRichText);
	LIST_DATA_ACCESSOR(FText, DisabledRichText);
	LIST_DATA_ACCESSOR(TSoftObjectPtr<UTexture2D>, SoftDescriptionImage);
	LIST_DATA_ACCESSOR(UListDataObjectBase*, ParentData);
	
	void InitDataObject();
	
	virtual TArray<UListDataObjectBase*> GetAllChildListData() const {return TArray<UListDataObjectBase*>(); };
	virtual bool HasAnyChildListData() const {return false; }
	
protected:
	
	virtual void OnDataObjectInitialized();
	
private:

	FName DataId;
	FText DataDisplayName;
	FText DescriptionRichText;
	FText DisabledRichText;
	TSoftObjectPtr<UTexture2D> SoftDescriptionImage;
	
	UPROPERTY(Transient)
	UListDataObjectBase* ParentData;
};
