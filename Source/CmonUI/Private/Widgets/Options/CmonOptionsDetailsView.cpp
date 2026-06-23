// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/Options/CmonOptionsDetailsView.h"

#include "CommonLazyImage.h"
#include "CommonRichTextBlock.h"
#include "CommonTextBlock.h"
#include "Components/SizeBox.h"
#include "Widgets/Options/DataObjects/ListDataObjectBase.h"

void UCmonOptionsDetailsView::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	ClearDetailsViewInfo();
}

void UCmonOptionsDetailsView::UpdateDetailsViewInfo(UListDataObjectBase* InDataObject,
                                                    const FString& InEntryWidgetClassName)
{
	if (!InDataObject)
	{
		return;
	}
	
	CommonTextBlock_Title->SetText(InDataObject->GetDataDisplayName());
	
	if (!InDataObject->GetSoftDescriptionImage().IsNull())
	{
		CommonLazyImage_DescriptionImage->SetBrushFromLazyTexture(InDataObject->GetSoftDescriptionImage());
		SizeBox_DescriptionImage->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
	}
	else
	{
		SizeBox_DescriptionImage->SetVisibility(ESlateVisibility::Collapsed);
	}
	
	CommonRichTextBlock_Description->SetText(InDataObject->GetDescriptionRichText());
	CommonRichTextBlock_DisabledReasons->SetText(InDataObject->IsDataCurrentlyEditable() ? FText::GetEmpty() : InDataObject->GetDisabledRichText());
	
	const FString DynamicDetails = FString::Printf(TEXT("Data Object Class: <Bold>%s</>\n\nEntry Widget Class: <Bold>%s</>"), *InDataObject->GetClass()->GetName(), *InEntryWidgetClassName );
	CommonRichTextBlock_DynamicDetails->SetText(FText::FromString(DynamicDetails));
}

void UCmonOptionsDetailsView::ClearDetailsViewInfo()
{
	CommonTextBlock_Title->SetText(FText::GetEmpty());
	SizeBox_DescriptionImage->SetVisibility(ESlateVisibility::Collapsed);
	CommonRichTextBlock_Description->SetText(FText::GetEmpty());
	CommonRichTextBlock_DisabledReasons->SetText(FText::GetEmpty());
	CommonRichTextBlock_DynamicDetails->SetText(FText::GetEmpty());
}
