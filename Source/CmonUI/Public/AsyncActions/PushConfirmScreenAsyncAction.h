// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CmonTypes/CmonEnumTypes.h"
#include "Kismet/BlueprintAsyncActionBase.h"
#include "PushConfirmScreenAsyncAction.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnConfirmScreenButtonClickedDelegate, EConfirmScreenButtonType, ClickedButtonType);

UCLASS()
class CMONUI_API UPushConfirmScreenAsyncAction : public UBlueprintAsyncActionBase
{
	GENERATED_BODY()
	
public:
	
	UPROPERTY(BlueprintAssignable)
	FOnConfirmScreenButtonClickedDelegate OnButtonClicked;
	
	UFUNCTION(BlueprintCallable, meta = (WorldContext = "WorldContextObject", HidePin = "WorldContextObject", BlueprintInternalUseOnly = "true", DisplayName = "Show Confirmation Screen"))
	static UPushConfirmScreenAsyncAction* PushConfirmScreen(
		const UObject* WorldContextObject,
		EConfirmScreenType ScreenType, 
		FText InScreenTitle, 
		FText InScreenMessage);
	
	virtual void Activate() override;
	
private:
	
	TWeakObjectPtr<UWorld> CachedOwningWorld;
	EConfirmScreenType CachedScreenType;
	FText CachedScreenTitle;
	FText CachedScreenMessage;
	
	
	
};
