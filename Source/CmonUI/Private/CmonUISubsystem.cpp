// Fill out your copyright notice in the Description page of Project Settings.


#include "CmonUISubsystem.h"

#include "CmonBlueprintFunctionLibrary.h"
#include "Widgets/ActivatableWidget.h"
#include "CmonDebugHelper.h"
#include "CmonGameplayTags.h"
#include "Engine/AssetManager.h"
#include "Engine/StreamableManager.h"
#include "Widgets/CommonActivatableWidgetContainer.h"
#include "Widgets/ConfrimScreenWidget.h"
#include "Widgets/PrimaryLayoutCommonUserWidget.h"

UCmonUISubsystem* UCmonUISubsystem::Get(const UObject* WorldContextObject)
{
	if (GEngine)
	{
		UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::Assert);

		return UGameInstance::GetSubsystem<UCmonUISubsystem>(World->GetGameInstance());
	}

	return nullptr;
}

bool UCmonUISubsystem::ShouldCreateSubsystem(UObject* Outer) const
{
	if (!CastChecked<UGameInstance>(Outer)->IsDedicatedServerInstance())
	{
		TArray<UClass*> FoundClasses;
		GetDerivedClasses(GetClass(), FoundClasses);

		return FoundClasses.IsEmpty();
	}

	return false;
}

void UCmonUISubsystem::RegisterCreatedPrimartyLayoutWidget(UPrimaryLayoutCommonUserWidget* InCreatedWidget)
{
	check(InCreatedWidget);

	CreatedPrimaryLayout = InCreatedWidget;

	Debug::Print(TEXT("Primary layout widget stored"));
}

void UCmonUISubsystem::PushSoftWidgetToStackAsync(const FGameplayTag& InWidgetStackTag, TSoftClassPtr<UActivatableWidget> InSoftWidgetClass, TFunction<void(EAsyncPushWidgetState, UActivatableWidget*)> AsyncPushStateCallback)
{
	check(!InSoftWidgetClass.IsNull());

	UAssetManager::Get().GetStreamableManager().RequestAsyncLoad(
		InSoftWidgetClass.ToSoftObjectPath(),
		FStreamableDelegate::CreateWeakLambda(this,
			[InSoftWidgetClass, InWidgetStackTag, AsyncPushStateCallback, this]()
			{
				UClass* LoadedWidgetClass = InSoftWidgetClass.Get();
				if(!LoadedWidgetClass || !CreatedPrimaryLayout)
				{
					return;
				}

				UCommonActivatableWidgetContainerBase* FoundWidgetStack = CreatedPrimaryLayout->FindWidgetStackByTag(InWidgetStackTag);
				UActivatableWidget* CreatedWidget = FoundWidgetStack->AddWidget<UActivatableWidget>(
					LoadedWidgetClass,
					[AsyncPushStateCallback](UActivatableWidget& CreatedWidgetInstance)
					{
						AsyncPushStateCallback(EAsyncPushWidgetState::OnCreatedBeforePush, &CreatedWidgetInstance);
					}
				);

				AsyncPushStateCallback(EAsyncPushWidgetState::AfterPush, CreatedWidget);
			}
		)
	);
}

void UCmonUISubsystem::PushConfirmScreenToModalStackAsync(EConfirmScreenType InScreenType, const FText& InScreenTitle, const FText& InScreenMsg, TFunction<void(EConfirmScreenButtonType)> ButtonClickedCallback)
{
	UConfirmScreenInfoObject* CreatedInfoObject = nullptr;
	
	switch (InScreenType)
	{
	case EConfirmScreenType::Ok:
		CreatedInfoObject = UConfirmScreenInfoObject::CreateOKScreen(InScreenTitle, InScreenMsg);
		break;
	case EConfirmScreenType::YesNo:
		CreatedInfoObject = UConfirmScreenInfoObject::CreateYesNoScreen(InScreenTitle, InScreenMsg);
		break;
	case EConfirmScreenType::OKCancel:
		CreatedInfoObject = UConfirmScreenInfoObject::CreateOkCancelScreen(InScreenTitle, InScreenMsg);
		break;
	case EConfirmScreenType::Unknown:
		break;
	default:
		break;
	}
	
	check(CreatedInfoObject);
	
	PushSoftWidgetToStackAsync(
		CmonGameplayTags::WidgetStack_Modal, 
		UCmonBlueprintFunctionLibrary::GetCmonSoftWidgetClassByTag(CmonGameplayTags::Widget_ConfirmScreen), 
		[ButtonClickedCallback, CreatedInfoObject](EAsyncPushWidgetState InPushState, UActivatableWidget* PushedWidget)
		{
			if (InPushState == EAsyncPushWidgetState::OnCreatedBeforePush)
			{
				UConfrimScreenWidget* CreatedConfirmScreen = CastChecked<UConfrimScreenWidget>(PushedWidget);
				CreatedConfirmScreen->InitConfirmScreen(CreatedInfoObject, ButtonClickedCallback);
			}
		});
}

