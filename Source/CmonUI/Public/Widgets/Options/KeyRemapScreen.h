// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Widgets/ActivatableWidget.h"
#include "CommonInputTypeEnum.h"

#include "KeyRemapScreen.generated.h"

class UCommonRichTextBlock;
class FKeyRemapScreenInputPreprocessor;
/**
 * 
 */
UCLASS(Abstract, BlueprintType, meta = (DisableNativeTick))
class CMONUI_API UKeyRemapScreen : public UActivatableWidget
{
	GENERATED_BODY()
	
public:
	DECLARE_DELEGATE_OneParam(FOnKeyRemapScreenKeyPressedDelegate, const FKey&)
	FOnKeyRemapScreenKeyPressedDelegate OnKeyRemapScreenKeyPressedDelegate;
	
	DECLARE_DELEGATE_OneParam(FOnKeyRemapScreenKeySelectCanceledDelegate, const FString&)
	FOnKeyRemapScreenKeySelectCanceledDelegate OnKeyRemapScreenKeySelectCanceledDelegate;
	
	void SetDesiredInputTypeToFilter(ECommonInputType InDesiredInputType);
	
	ECommonInputType GetDesiredInputType() const {return InputTypeListenTo;}
	
protected:
	virtual void NativeOnActivated() override;
	virtual void NativeOnDeactivated() override;
	
private:
	
	void OnValidKeyPressedDetected(const FKey& PressedKey);
	void OnKeySelectCanceled(const FString& CanceledReason);
	
	void RequestDeactivateWidget(TFunction<void()> PreDeactivateCallback);
	
	
	UPROPERTY(meta = (BindWidget))
	UCommonRichTextBlock* CommonRichTextBlock_RemapMessage;
	
	TSharedPtr<FKeyRemapScreenInputPreprocessor> KeyRemapScreenInputPreprocessor;
	
	ECommonInputType InputTypeListenTo;
	
};
