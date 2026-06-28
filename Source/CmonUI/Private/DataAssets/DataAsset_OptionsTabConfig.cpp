// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAssets/DataAsset_OptionsTabConfig.h"

#include "EnhancedInputSubsystems.h"
#include "UserSettings/EnhancedInputUserSettings.h"
#include "Engine/LocalPlayer.h"
#include "DataAssets/DataAsset_Option.h"
#include "Widgets/Options/DataObjects/ListDataObjectCollection.h"
#include "Widgets/Options/DataObjects/ListDataObject_KeyRemap.h"

#if WITH_EDITOR
#include "Misc/DataValidation.h"
#define LOCTEXT_NAMESPACE "OptionsTabConfig"
#endif

UListDataObjectCollection* UDataAsset_OptionsTabConfig::CreateRootCollection(UObject* Owner) const
{
	UListDataObjectCollection* RootCollection = NewObject<UListDataObjectCollection>(Owner);
	RootCollection->SetDataId(TabId);
	RootCollection->SetDataDisplayName(TabDisplayName);
	return RootCollection;
}

UListDataObjectCollection* UDataAsset_OptionsTabConfig_Standard::BuildTabCollection(
	UObject* Owner,
	ULocalPlayer* OwningPlayer,
	const FOnOptionDataObjectCreated& RegisterObject) const
{
	UListDataObjectCollection* RootCollection = CreateRootCollection(Owner);

	for (const FOptionsCategoryDefinition& Category : Categories)
	{
		UListDataObjectCollection* TargetCollection = RootCollection;

		// A named category becomes its own sub-collection (renders a header); unnamed = options at root.
		if (!Category.DisplayName.IsEmpty())
		{
			UListDataObjectCollection* CategoryCollection = NewObject<UListDataObjectCollection>(Owner);
			CategoryCollection->SetDataId(Category.CategoryId);
			CategoryCollection->SetDataDisplayName(Category.DisplayName);
			RootCollection->AddChildListData(CategoryCollection);
			TargetCollection = CategoryCollection;
		}

		for (const TObjectPtr<UDataAsset_Option>& OptionAsset : Category.Options)
		{
			if (!OptionAsset)
			{
				continue;
			}

			UListDataObjectBase* RuntimeObject = OptionAsset->CreateListDataObject(Owner);
			if (!RuntimeObject)
			{
				continue;
			}

			TargetCollection->AddChildListData(RuntimeObject);
			RegisterObject.ExecuteIfBound(OptionAsset, RuntimeObject);
		}
	}

	return RootCollection;
}

#if WITH_EDITOR
EDataValidationResult UDataAsset_OptionsTabConfig_Standard::IsDataValid(FDataValidationContext& Context) const
{
	EDataValidationResult Result = Super::IsDataValid(Context);

	TSet<FName> SeenDataIds;
	for (const FOptionsCategoryDefinition& Category : Categories)
	{
		for (const TObjectPtr<UDataAsset_Option>& OptionAsset : Category.Options)
		{
			if (!OptionAsset)
			{
				Context.AddError(LOCTEXT("NullOption", "A category references a null option asset."));
				Result = EDataValidationResult::Invalid;
			}
		}
	}

	return Result;
}
#endif

UListDataObjectCollection* UDataAsset_OptionsTabConfig_KeyRemap::BuildTabCollection(
	UObject* Owner,
	ULocalPlayer* OwningPlayer,
	const FOnOptionDataObjectCreated& RegisterObject) const
{
	UListDataObjectCollection* RootCollection = CreateRootCollection(Owner);

	if (!OwningPlayer)
	{
		return RootCollection;
	}

	UEnhancedInputLocalPlayerSubsystem* InputSubsystem = OwningPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	if (!InputSubsystem)
	{
		return RootCollection;
	}

	UEnhancedInputUserSettings* InputUserSettings = InputSubsystem->GetUserSettings();
	if (!InputUserSettings)
	{
		return RootCollection;
	}

	UListDataObjectCollection* KeyboardMouseCategory = NewObject<UListDataObjectCollection>(Owner);
	KeyboardMouseCategory->SetDataId(KeyboardMouseCategoryId);
	KeyboardMouseCategory->SetDataDisplayName(
		KeyboardMouseCategoryDisplayName.IsEmpty()
			? FText::FromString(TEXT("Keyboard & Mouse"))
			: KeyboardMouseCategoryDisplayName);
	RootCollection->AddChildListData(KeyboardMouseCategory);

	FPlayerMappableKeyQueryOptions KeyboardMouseOnly;
	KeyboardMouseOnly.KeyToMatch = EKeys::S;
	KeyboardMouseOnly.bMatchBasicKeyTypes = true;

	for (const auto& ProfilePair : InputUserSettings->GetAllAvailableKeyProfiles())
	{
		UEnhancedPlayerMappableKeyProfile* MappableKeyProfile = ProfilePair.Value;
		if (!MappableKeyProfile)
		{
			continue;
		}

		for (const TPair<FName, FKeyMappingRow>& MappingRowPair : MappableKeyProfile->GetPlayerMappingRows())
		{
			for (const FPlayerKeyMapping& KeyMapping : MappingRowPair.Value.Mappings)
			{
				if (MappableKeyProfile->DoesMappingPassQueryOptions(KeyMapping, KeyboardMouseOnly))
				{
					UListDataObject_KeyRemap* KeyRemapDataObject = NewObject<UListDataObject_KeyRemap>(Owner);
					KeyRemapDataObject->SetDataId(KeyMapping.GetMappingName());
					KeyRemapDataObject->SetDataDisplayName(KeyMapping.GetDisplayName());
					KeyRemapDataObject->InitKeyRemapData(InputUserSettings, MappableKeyProfile, ECommonInputType::MouseAndKeyboard, KeyMapping);

					KeyboardMouseCategory->AddChildListData(KeyRemapDataObject);
				}
			}
		}
	}

	return RootCollection;
}

#if WITH_EDITOR
#undef LOCTEXT_NAMESPACE
#endif
