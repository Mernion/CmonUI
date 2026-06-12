// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTags.h"
#include "Kismet/BlueprintAsyncActionBase.h"
#include "PushSoftWidgetAsyncAction.generated.h"

class UActivatableWidget;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPushSoftWidgetDelegate, UActivatableWidget*, PushedWidget);

UCLASS()
class CMONUI_API UPushSoftWidgetAsyncAction : public UBlueprintAsyncActionBase
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, meta = (WorldContext = "WorldContextObject", HidePin = "WorldContextObject", BlueprintInternalUseOnly = "true", DisplayName = "Push Soft Widget To Widget Stack"))
	static UPushSoftWidgetAsyncAction* PushSoftWidget(const UObject* WorldContextObject, APlayerController* OwningPlayerController, TSoftClassPtr<UActivatableWidget> InSoftWidgetClass, UPARAM(meta = (Categories ="WidgetStack")) FGameplayTag InWidgetStackTag, bool bFocusOnWidget = true);

	virtual void Activate() override;
	
	UPROPERTY(BlueprintAssignable)
	FOnPushSoftWidgetDelegate OnWidgetCreatedBeforePush;

	UPROPERTY(BlueprintAssignable)
	FOnPushSoftWidgetDelegate AfterPush;

private:

	TWeakObjectPtr<UWorld> CachedOwningWorld;
	TWeakObjectPtr<APlayerController> CachedOwningPlayerController;

	TSoftClassPtr<UActivatableWidget> CachedSoftWidgetClass;
	FGameplayTag CachedWidgetStackTag;
	
	bool bCachedFocusOnWidget = false;
};
