// Fill out your copyright notice in the Description page of Project Settings.


#include "AsyncActions/PushSoftWidgetAsyncAction.h"

#include "CmonUISubsystem.h"


UPushSoftWidgetAsyncAction* UPushSoftWidgetAsyncAction::PushSoftWidget(const UObject* WorldContextObject, APlayerController* OwningPlayerController, TSoftClassPtr<UActivatableWidget> InSoftWidgetClass,  UPARAM(meta = (Categories ="WidgetStack")) FGameplayTag InWidgetStackTag, bool bFocusOnWidget)
{
	checkf(!InSoftWidgetClass.IsNull(), TEXT("Push Soft Widget To Stack was passed a null soft widget class"));

	if (GEngine)
	{
		if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
		{
			UPushSoftWidgetAsyncAction* Node = NewObject<UPushSoftWidgetAsyncAction>();
			Node->CachedOwningWorld = World;
			Node->CachedSoftWidgetClass = InSoftWidgetClass;
			Node->CachedWidgetStackTag = InWidgetStackTag;
			Node->bCachedFocusOnWidget = bFocusOnWidget;
			Node->CachedOwningPlayerController = OwningPlayerController;
	
			Node->RegisterWithGameInstance(World);

			return Node;
		}
	}
	
	return nullptr;
}

void UPushSoftWidgetAsyncAction::Activate()
{
	UCmonUISubsystem* UISubsystem = UCmonUISubsystem::Get(CachedOwningWorld.Get());
	UISubsystem->PushSoftWidgetToStackAsync(CachedWidgetStackTag, CachedSoftWidgetClass,
		[this](EAsyncPushWidgetState InPushState, UActivatableWidget* PushedWidget)
		{
			switch (InPushState)
			{
			case EAsyncPushWidgetState::OnCreatedBeforePush:
				PushedWidget->SetOwningPlayer(CachedOwningPlayerController.Get());
				OnWidgetCreatedBeforePush.Broadcast(PushedWidget);
				break;
			case EAsyncPushWidgetState::AfterPush:
				AfterPush.Broadcast(PushedWidget);
				if (bCachedFocusOnWidget)
				{
					if (UWidget* WidgetToFocus = PushedWidget->GetDesiredFocusTarget())
					{
						WidgetToFocus->SetFocus();
					}
				}
				SetReadyToDestroy();
				break;
			default:
				break;
			}
		});
}



