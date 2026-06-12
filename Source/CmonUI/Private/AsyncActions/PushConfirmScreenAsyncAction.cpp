// Fill out your copyright notice in the Description page of Project Settings.


#include "AsyncActions/PushConfirmScreenAsyncAction.h"

#include "CmonUISubsystem.h"

UPushConfirmScreenAsyncAction* UPushConfirmScreenAsyncAction::PushConfirmScreen(const UObject* WorldContextObject, EConfirmScreenType ScreenType, FText InScreenTitle, FText InScreenMessage)
{
	if (GEngine)
	{
		if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
		{
			UPushConfirmScreenAsyncAction* Node = NewObject<UPushConfirmScreenAsyncAction>();
			Node->CachedOwningWorld = World;
			Node->CachedScreenType = ScreenType;
			Node->CachedScreenTitle = InScreenTitle;
			Node->CachedScreenMessage = InScreenMessage;
	
			Node->RegisterWithGameInstance(World);
			
			return Node;
		}
	}
	
	return nullptr;
}

void UPushConfirmScreenAsyncAction::Activate()
{
	UCmonUISubsystem::Get(CachedOwningWorld.Get())->PushConfirmScreenToModalStackAsync(
		CachedScreenType, 
		CachedScreenTitle,
		CachedScreenMessage,
		[this](EConfirmScreenButtonType ClickedButtonType)
		{
			OnButtonClicked.Broadcast(ClickedButtonType);
			
			SetReadyToDestroy();
		}
	);
}
