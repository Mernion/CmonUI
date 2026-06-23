// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/Options/KeyRemapScreen.h"

#include "CmonDebugHelper.h"
#include "CommonRichTextBlock.h"
#include "Framework/Application/IInputProcessor.h"

class FKeyRemapScreenInputPreprocessor : public IInputProcessor
{
public:
	FKeyRemapScreenInputPreprocessor(ECommonInputType InInputTypeListenTo) 
		: InputTypeListenTo(InInputTypeListenTo)
	{
		
	}
	
	DECLARE_DELEGATE_OneParam(FOnInputPreProcessorKeyPressedDelegate, const FKey& PressedKey)
	FOnInputPreProcessorKeyPressedDelegate OnInputPreprocessorKeyPressedDelegate;
	
	DECLARE_DELEGATE_OneParam(FOnInputPreProcessorKeySelectCanceledDelegate, const FString& CanceledReason)
	FOnInputPreProcessorKeySelectCanceledDelegate OnInputPreprocessorKeySelectCanceledDelegate;

	
protected:
	virtual void Tick(const float DeltaTime, FSlateApplication& SlateApp, TSharedRef<ICursor> Cursor) override
	{
		;
	}
	
	virtual bool HandleKeyDownEvent(FSlateApplication& SlateApp, const FKeyEvent& InKeyEvent) override
	{
		ProcessPressedKey(InKeyEvent.GetKey());
		return true;
	}
	
	virtual bool HandleMouseButtonDownEvent(FSlateApplication& SlateApp, const FPointerEvent& MouseEvent) override
	{
		ProcessPressedKey(MouseEvent.GetEffectingButton());
		return true;
	}
	
	void ProcessPressedKey(const FKey& InPressedKey)
	{
		if (InPressedKey == EKeys::Escape)
		{
			OnInputPreprocessorKeySelectCanceledDelegate.ExecuteIfBound(TEXT("KeyRemapScreen: Key Escape pressed"));
			return;
		}
		
		switch (InputTypeListenTo)
		{
			case ECommonInputType::MouseAndKeyboard:
				if (InPressedKey.IsGamepadKey())
				{
					OnInputPreprocessorKeySelectCanceledDelegate.ExecuteIfBound(TEXT("KeyRemapScreen: Gamepad key pressed"));
					return;
				}
				break;
		case ECommonInputType::Gamepad:
			if (!InPressedKey.IsGamepadKey())
			{
				OnInputPreprocessorKeySelectCanceledDelegate.ExecuteIfBound(TEXT("KeyRemapScreen: Non gamepad key pressed"));
				return;
			}
			break;
		default:
			break;
		}
		
		OnInputPreprocessorKeyPressedDelegate.ExecuteIfBound(InPressedKey);
	}
	
private:
	ECommonInputType InputTypeListenTo;
};


void UKeyRemapScreen::NativeOnActivated()
{
	Super::NativeOnActivated();
	
	KeyRemapScreenInputPreprocessor = MakeShared<FKeyRemapScreenInputPreprocessor>(InputTypeListenTo);
	KeyRemapScreenInputPreprocessor->OnInputPreprocessorKeyPressedDelegate.BindUObject(this, &ThisClass::OnValidKeyPressedDetected);
	KeyRemapScreenInputPreprocessor->OnInputPreprocessorKeySelectCanceledDelegate.BindUObject(this, &ThisClass::OnKeySelectCanceled);
	
	FSlateApplication::Get().RegisterInputPreProcessor(KeyRemapScreenInputPreprocessor, -1);
	
	FString InputDeviceName;
	switch (InputTypeListenTo)
	{
		case ECommonInputType::MouseAndKeyboard:
			InputDeviceName = TEXT("Mouse and Keyboard");
			break;
		case ECommonInputType::Gamepad:
			InputDeviceName = TEXT("Gamepad");
			break;
		default:
			break;
	}
	
	const FString DisplayRichMessage = FString::Printf(TEXT("<KeyRemapDefault>Press any</> <KeyRemapHighlight>%s</> <KeyRemapDefault>key. </>"), *InputDeviceName);
	CommonRichTextBlock_RemapMessage->SetText(FText::FromString(DisplayRichMessage));
}

void UKeyRemapScreen::OnValidKeyPressedDetected(const FKey& PressedKey)
{
	RequestDeactivateWidget([this, PressedKey]()
	{
		OnKeyRemapScreenKeyPressedDelegate.ExecuteIfBound(PressedKey);
	});
}

void UKeyRemapScreen::OnKeySelectCanceled(const FString& CanceledReason)
{
	RequestDeactivateWidget([this, CanceledReason]()
	{
		OnKeyRemapScreenKeySelectCanceledDelegate.ExecuteIfBound(CanceledReason);
	});
}

void UKeyRemapScreen::NativeOnDeactivated()
{
	Super::NativeOnDeactivated();
	
	
	if (KeyRemapScreenInputPreprocessor)
	{
		FSlateApplication::Get().UnregisterInputPreProcessor(KeyRemapScreenInputPreprocessor);
		
		KeyRemapScreenInputPreprocessor.Reset();
	}
}

void UKeyRemapScreen::SetDesiredInputTypeToFilter(ECommonInputType InDesiredInputType)
{
	InputTypeListenTo = InDesiredInputType;
}

void UKeyRemapScreen::RequestDeactivateWidget(TFunction<void()> PreDeactivateCallback)
{
	FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateLambda([this, PreDeactivateCallback](float DeltaTime)->bool
	{
		PreDeactivateCallback();
		DeactivateWidget();
		return false;
	}));
}


