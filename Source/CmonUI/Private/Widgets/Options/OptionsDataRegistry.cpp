// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/Options/OptionsDataRegistry.h"

#include "CmonBlueprintFunctionLibrary.h"
#include "CmonGameplayTags.h"
#include "Settings/CmonGameUserSettings.h"
#include "Widgets/Options/OptionsDataInteractionHelper.h"
#include "Widgets/Options/DataObjects/ListDataObjectCollection.h"
#include "Widgets/Options/DataObjects/ListDataObject_Scalar.h"
#include "Widgets/Options/DataObjects/ListDataObject_String.h"

#define MAKE_OPTIONS_DATA_CONTROL(SetterOrGetterFuncName) \
	MakeShared<FOptionsDataInteractionHelper>(GET_FUNCTION_NAME_STRING_CHECKED(UCmonGameUserSettings, SetterOrGetterFuncName))

void UOptionsDataRegistry::InitOptionsDataRegistry(ULocalPlayer* InOwningLocalPlayer)
{
	InitGameplayCollectionTab();
	InitAudioCollectionTab();
	InitVideoCollectionTab();
	InitControlCollectionTab();
}

void UOptionsDataRegistry::InitGameplayCollectionTab()
{
	UListDataObjectCollection* GameplayTabCollection = NewObject<UListDataObjectCollection>(this);
	GameplayTabCollection->SetDataId(FName("GameplayTabCollection"));
	GameplayTabCollection->SetDataDisplayName(FText::FromString(TEXT("Gameplay")));
	
	UListDataObject_String* GameDifficulty = NewObject<UListDataObject_String>();
	GameDifficulty->SetDataId(FName("GameDifficulty"));
	GameDifficulty->SetDataDisplayName(FText::FromString(TEXT("Difficulty")));
	GameDifficulty->SetDescriptionRichText(FText::FromString(TEXT("Adjusts the difficulty of the game experience.")));
	GameDifficulty->AddDynamicOption("Easy", FText::FromString(TEXT("Easy")));
	GameDifficulty->AddDynamicOption("Medium", FText::FromString(TEXT("Medium")));
	GameDifficulty->AddDynamicOption("Hard", FText::FromString(TEXT("Hard")));
	GameDifficulty->AddDynamicOption("Insane", FText::FromString(TEXT("Insane")));
	GameDifficulty->SetDefaultValueFromString(TEXT("Medium"));
	GameDifficulty->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetCurrentGameDifficulty));
	GameDifficulty->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetCurrentGameDifficulty));
	GameDifficulty->SetShouldApplySettingsImmediately(true);
	
	GameplayTabCollection->AddChildListData(GameDifficulty);
	
	UListDataObject_String* TestItem = NewObject<UListDataObject_String>();
	TestItem->SetDataId(FName("TestItem"));
	TestItem->SetDataDisplayName(FText::FromString(TEXT("Test Item")));
	TestItem->SetSoftDescriptionImage(UCmonBlueprintFunctionLibrary::GetOptionsSoftImageByTag(CmonGameplayTags::Widget_Image_TestImage));
	
	GameplayTabCollection->AddChildListData(TestItem);
	
	RegisteredOptionsTabCollections.Add(GameplayTabCollection);
}

void UOptionsDataRegistry::InitAudioCollectionTab()
{
	UListDataObjectCollection* AudioTabCollection = NewObject<UListDataObjectCollection>(this);
	AudioTabCollection->SetDataId(FName("AudioTabCollection"));
	AudioTabCollection->SetDataDisplayName(FText::FromString(TEXT("Audio")));
	
	UListDataObjectCollection* VolumeCategoryCollection = NewObject<UListDataObjectCollection>();
	VolumeCategoryCollection->SetDataId(FName("VolumeCategoryCollection"));
	VolumeCategoryCollection->SetDataDisplayName(FText::FromString(TEXT("Volume")));
	AudioTabCollection->AddChildListData(VolumeCategoryCollection);
	
	UListDataObject_Scalar* OverallVolume = NewObject<UListDataObject_Scalar>();
	OverallVolume->SetDataId(FName("OverallVolume"));
	OverallVolume->SetDataDisplayName(FText::FromString(TEXT("Overall Volume")));
	OverallVolume->SetDescriptionRichText(FText::FromString(TEXT("Adjusts the overall volume of the game experience.")));
	OverallVolume->SetDisplayValueRange(TRange<float>(0.f, 1.f));
	OverallVolume->SetOutputValueRange(TRange<float>(0.f, 1.f));
	OverallVolume->SetSliderStepSize(0.01f);
	OverallVolume->SetDefaultValueFromString(LexToString(1.f));
	OverallVolume->SetDisplayNumericType(ECommonNumericType::Percentage);
	OverallVolume->SetNumberFormattingOptions(UListDataObject_Scalar::NoDecimal());
	OverallVolume->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetOverallVolume));
	OverallVolume->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetOverallVolume));
	OverallVolume->SetShouldApplySettingsImmediately(true);
	VolumeCategoryCollection->AddChildListData(OverallVolume);
	
	UListDataObject_Scalar* MusicVolume = NewObject<UListDataObject_Scalar>();
	MusicVolume->SetDataId(FName("MusicVolume"));
	MusicVolume->SetDataDisplayName(FText::FromString(TEXT("Music Volume")));
	MusicVolume->SetDescriptionRichText(FText::FromString(TEXT("Adjusts the music volume of the game experience.")));
	MusicVolume->SetDisplayValueRange(TRange<float>(0.f, 1.f));
	MusicVolume->SetOutputValueRange(TRange<float>(0.f, 1.f));
	MusicVolume->SetSliderStepSize(0.01f);
	MusicVolume->SetDefaultValueFromString(LexToString(1.f));
	MusicVolume->SetDisplayNumericType(ECommonNumericType::Percentage);
	MusicVolume->SetNumberFormattingOptions(UListDataObject_Scalar::NoDecimal());
	MusicVolume->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetMusicVolume));
	MusicVolume->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetMusicVolume));
	MusicVolume->SetShouldApplySettingsImmediately(true);
	VolumeCategoryCollection->AddChildListData(MusicVolume);
	
	UListDataObject_Scalar* SoundFXVolume = NewObject<UListDataObject_Scalar>();
	SoundFXVolume->SetDataId(FName("SoundFXVolume"));
	SoundFXVolume->SetDataDisplayName(FText::FromString(TEXT("Sound FX Volume")));
	SoundFXVolume->SetDescriptionRichText(FText::FromString(TEXT("Adjusts the sound FX volume of the game experience.")));
	SoundFXVolume->SetDisplayValueRange(TRange<float>(0.f, 1.f));
	SoundFXVolume->SetOutputValueRange(TRange<float>(0.f, 1.f));
	SoundFXVolume->SetSliderStepSize(0.01f);
	SoundFXVolume->SetDefaultValueFromString(LexToString(1.f));
	SoundFXVolume->SetDisplayNumericType(ECommonNumericType::Percentage);
	SoundFXVolume->SetNumberFormattingOptions(UListDataObject_Scalar::NoDecimal());
	SoundFXVolume->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetSoundFXVolume));
	SoundFXVolume->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetSoundFXVolume));
	SoundFXVolume->SetShouldApplySettingsImmediately(true);
	VolumeCategoryCollection->AddChildListData(SoundFXVolume);
	
	UListDataObjectCollection* SoundCategoryCollection = NewObject<UListDataObjectCollection>();
	SoundCategoryCollection->SetDataId(FName("SoundCategoryCollection"));
	SoundCategoryCollection->SetDataDisplayName(FText::FromString(TEXT("Sound Category Collection")));
	AudioTabCollection->AddChildListData(SoundCategoryCollection);
	
	UListDataObject_StringBool* AllowBackgroundAudio = NewObject<UListDataObject_StringBool>();
	AllowBackgroundAudio->SetDataId(FName("AllowBackgroundAudio"));
	AllowBackgroundAudio->SetDataDisplayName(FText::FromString(TEXT("Allow Background Audio")));
	AllowBackgroundAudio->OverrideTrueDisplayText(FText::FromString(TEXT("Enabled")));
	AllowBackgroundAudio->OverrideFalseDisplayText(FText::FromString(TEXT("Disabled")));
	AllowBackgroundAudio->SetFalseAsDefaultValue();
	AllowBackgroundAudio->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetAllowBackgroundAudio));
	AllowBackgroundAudio->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetAllowBackgroundAudio));
	AllowBackgroundAudio->SetShouldApplySettingsImmediately(true);
	SoundCategoryCollection->AddChildListData(AllowBackgroundAudio);
	
	UListDataObject_StringBool* UseHDRAudioMode = NewObject<UListDataObject_StringBool>();
	UseHDRAudioMode->SetDataId(FName("UseHDRAudioMode"));
	UseHDRAudioMode->SetDataDisplayName(FText::FromString(TEXT("Use HDR Audio Mode")));
	UseHDRAudioMode->OverrideTrueDisplayText(FText::FromString(TEXT("Enabled")));
	UseHDRAudioMode->OverrideFalseDisplayText(FText::FromString(TEXT("Disabled")));
	UseHDRAudioMode->SetFalseAsDefaultValue();
	UseHDRAudioMode->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetUseHDRAudioMode));
	UseHDRAudioMode->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetUseHDRAudioMode));
	UseHDRAudioMode->SetShouldApplySettingsImmediately(true);
	SoundCategoryCollection->AddChildListData(UseHDRAudioMode);
	
	RegisteredOptionsTabCollections.Add(AudioTabCollection);
}

void UOptionsDataRegistry::InitVideoCollectionTab()
{
	UListDataObjectCollection* VideoTabCollection = NewObject<UListDataObjectCollection>(this);
	VideoTabCollection->SetDataId(FName("VideoTabCollection"));
	VideoTabCollection->SetDataDisplayName(FText::FromString(TEXT("Video")));
	
	RegisteredOptionsTabCollections.Add(VideoTabCollection);
}

void UOptionsDataRegistry::InitControlCollectionTab()
{
	UListDataObjectCollection* ControlTabCollection = NewObject<UListDataObjectCollection>(this);
	ControlTabCollection->SetDataId(FName("ControlTabCollection"));
	ControlTabCollection->SetDataDisplayName(FText::FromString(TEXT("Control")));
	
	RegisteredOptionsTabCollections.Add(ControlTabCollection);
}

TArray<UListDataObjectBase*> UOptionsDataRegistry::GetListSourceItemsBySelectedTabId(const FName& InSelectedTabId) const
{
	UListDataObjectCollection* const* FoundTabCollectionPtr = RegisteredOptionsTabCollections.FindByPredicate([InSelectedTabId](UListDataObjectCollection* InTabCollection)
	{
		return InTabCollection->GetDataId() == InSelectedTabId;
	});
	
	checkf(FoundTabCollectionPtr, TEXT("Couldn't find tab collection with id '%s'"), *InSelectedTabId.ToString());
	
	UListDataObjectCollection* FoundTabCollection = *FoundTabCollectionPtr;
	
	TArray<UListDataObjectBase*> AllChildListItems;
	
	for (UListDataObjectBase* ChildListData : FoundTabCollection->GetAllChildListData())
	{
		if (!ChildListData)
		{
			continue;
		}
		
		AllChildListItems.Add(ChildListData);
		
		if (ChildListData->HasAnyChildListData())
		{
			FindChildListDataRecursively(ChildListData, AllChildListItems);	
		}
	}
	
	return AllChildListItems;
}

void UOptionsDataRegistry::FindChildListDataRecursively(UListDataObjectBase* InParentData, TArray<UListDataObjectBase*>& OutFoundChildListData) const
{
	if (!InParentData && !InParentData->HasAnyChildListData())
	{
		return;
	}
	
	for (UListDataObjectBase* SubChildListData : InParentData->GetAllChildListData())
	{
		if (!SubChildListData)
		{
			continue;
		}
		
		OutFoundChildListData.Add(SubChildListData);
		
		if (SubChildListData->HasAnyChildListData())
		{
			FindChildListDataRecursively(SubChildListData, OutFoundChildListData);
		}
	}
}




