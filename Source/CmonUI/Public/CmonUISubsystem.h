// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CmonTypes/CmonEnumTypes.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Widgets/ActivatableWidget.h"
#include "CmonUISubsystem.generated.h"

class UCmonButtonBase;
class UActivatableWidget;
class UPrimaryLayoutCommonUserWidget;
struct FGameplayTag;

enum class EAsyncPushWidgetState : uint8
{
	OnCreatedBeforePush,
	AfterPush
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnButtonDescriptionTextUpdateDelegate, UCmonButtonBase*, Button, FText, DescriptionText);

UCLASS()
class CMONUI_API UCmonUISubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
	static UCmonUISubsystem* Get(const UObject* WorldContextObject);

	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;

	UFUNCTION(BlueprintCallable)
	void RegisterCreatedPrimartyLayoutWidget(UPrimaryLayoutCommonUserWidget* InCreatedWidget);

	void PushSoftWidgetToStackAsync(const FGameplayTag& InWidgetStackTag, TSoftClassPtr<UActivatableWidget> InSoftWidgetClass, TFunction<void(EAsyncPushWidgetState, UActivatableWidget*)> AsyncPushStateCallback);
	void PushConfirmScreenToModalStackAsync(EConfirmScreenType InScreenType, const FText& InScreenTitle, const FText& InScreenMsg, TFunction<void(EConfirmScreenButtonType)> ButtonClickedCallback);
	
	UPROPERTY(BlueprintAssignable)
	FOnButtonDescriptionTextUpdateDelegate OnButtonDescriptionTextUpdate;

private:

	UPROPERTY(Transient)
	UPrimaryLayoutCommonUserWidget* CreatedPrimaryLayout;

	
	
	
	
};
