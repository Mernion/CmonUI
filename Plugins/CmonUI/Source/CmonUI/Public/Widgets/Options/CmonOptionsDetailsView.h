// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CmonOptionsDetailsView.generated.h"

class UListDataObjectBase;
class UCommonRichTextBlock;
class UCommonLazyImage;
class UCommonTextBlock;
class USizeBox;

UCLASS(Abstract, BlueprintType, meta = (DisableNativeTick))
class CMONUI_API UCmonOptionsDetailsView : public UUserWidget
{
	GENERATED_BODY()
	
public:

	void UpdateDetailsViewInfo(UListDataObjectBase* InDataObject, const FString& InEntryWidgetClassName = FString());
	void ClearDetailsViewInfo();
	
protected:
	virtual void NativeOnInitialized() override;
	
private:
	
	UPROPERTY(meta = (BindWidget))
	UCommonTextBlock* CommonTextBlock_Title;
	
	UPROPERTY(meta=(BindWidget))
	USizeBox* SizeBox_DescriptionImage;

	UPROPERTY(meta=(BindWidget))
	UCommonLazyImage* CommonLazyImage_DescriptionImage;
	
	UPROPERTY(meta=(BindWidget))
	UCommonRichTextBlock* CommonRichTextBlock_Description;
	
	UPROPERTY(meta=(BindWidget))
	UCommonRichTextBlock* CommonRichTextBlock_DynamicDetails;
	
	UPROPERTY(meta=(BindWidget))
	UCommonRichTextBlock* CommonRichTextBlock_DisabledReasons;
};
