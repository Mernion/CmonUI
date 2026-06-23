// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/Options/OptionsDataRegistry.h"

#include "CmonBlueprintFunctionLibrary.h"
#include "CmonDebugHelper.h"
#include "CmonGameplayTags.h"
#include "EnhancedInputSubsystems.h"
#include "Settings/CmonGameUserSettings.h"
#include "Widgets/Options/OptionsDataInteractionHelper.h"
#include "Widgets/Options/DataObjects/ListDataObjectCollection.h"
#include "Widgets/Options/DataObjects/ListDataObject_Scalar.h"
#include "Widgets/Options/DataObjects/ListDataObject_String.h"
#include "Widgets/Options/DataObjects/ListDataObject_StringResolution.h"
#include "Internationalization/StringTableRegistry.h"
#include "UserSettings/EnhancedInputUserSettings.h"
#include "Widgets/Options/DataObjects/ListDataObject_KeyRemap.h"

#define MAKE_OPTIONS_DATA_CONTROL(SetterOrGetterFuncName) \
	MakeShared<FOptionsDataInteractionHelper>(GET_FUNCTION_NAME_STRING_CHECKED(UCmonGameUserSettings, SetterOrGetterFuncName))

#define GET_DESCRIPTION(InKey)  LOCTABLE("/Game/UI/StringTable/ST_OptionsScreen_Description.ST_OptionsScreen_Description", InKey)


void UOptionsDataRegistry::InitOptionsDataRegistry(ULocalPlayer* InOwningLocalPlayer)
{
	InitGameplayCollectionTab();
	InitAudioCollectionTab();
	InitVideoCollectionTab();
	InitControlCollectionTab(InOwningLocalPlayer);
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
	
	UListDataObject_StringEnum* CreatedWindowMode = nullptr;
	UListDataObject_StringInteger* CreatedOverallQuality = nullptr;
	
	UListDataObjectCollection* DisplayCategoryCollection = NewObject<UListDataObjectCollection>();
	DisplayCategoryCollection->SetDataId(FName("DisplayCategoryCollection"));
	DisplayCategoryCollection->SetDataDisplayName(FText::FromString(TEXT("Display")));
	VideoTabCollection->AddChildListData(DisplayCategoryCollection);
	
	FOptionsDataEditConditionDescriptor PackagedBuildOnlyCondition;
	PackagedBuildOnlyCondition.SetEditConditionFunc(
		[]()->bool
		{
			const bool bIsInEditor = GIsEditor || GIsPlayInEditorWorld;
			return !bIsInEditor;
		});
	PackagedBuildOnlyCondition.SetDisabledRichReason(TEXT("\n\n<Disabled>This setting can only be adjusted in a packaged build</>"));
	
	{
		UListDataObject_StringEnum* WindowMode = NewObject<UListDataObject_StringEnum>();
		WindowMode->SetDataId(FName("WindowMode"));
		WindowMode->SetDataDisplayName(FText::FromString(TEXT("Window Mode")));
		WindowMode->SetDescriptionRichText(GET_DESCRIPTION("WindowModeDescKey"));
		WindowMode->AddEnumOption(EWindowMode::Fullscreen, FText::FromString(TEXT("Fullscreen Mode")));
		WindowMode->AddEnumOption(EWindowMode::WindowedFullscreen, FText::FromString(TEXT("Borderless Window")));
		WindowMode->AddEnumOption(EWindowMode::Windowed, FText::FromString(TEXT("Windowed")));
		WindowMode->SetDefaultValueAsEnum(EWindowMode::WindowedFullscreen);
		WindowMode->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetFullscreenMode));
		WindowMode->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetFullscreenMode));
		WindowMode->SetShouldApplySettingsImmediately(true);
		WindowMode->AddEditCondition(PackagedBuildOnlyCondition);
		DisplayCategoryCollection->AddChildListData(WindowMode);
		CreatedWindowMode = WindowMode;
	
		UListDataObject_StringResolution* ScreenResolution = NewObject<UListDataObject_StringResolution>();
		ScreenResolution->SetDataId(FName("ScreenResolution"));
		ScreenResolution->SetDataDisplayName(FText::FromString(TEXT("Screen Resolution")));
		ScreenResolution->SetDescriptionRichText(GET_DESCRIPTION("ScreenResolutionDescKey"));
		ScreenResolution->InitResolutionValues();
		ScreenResolution->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetScreenResolution));
		ScreenResolution->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetScreenResolution));
		ScreenResolution->SetShouldApplySettingsImmediately(true);
		ScreenResolution->AddEditCondition(PackagedBuildOnlyCondition);
		
		FOptionsDataEditConditionDescriptor WindowModeEditCondition;
		WindowModeEditCondition.SetEditConditionFunc([CreatedWindowMode]()->bool
		{
			const bool bIsBorderlessWindow = CreatedWindowMode->GetCurrentValueAsEnum<EWindowMode::Type>() == EWindowMode::WindowedFullscreen;
			return !bIsBorderlessWindow;
		});
		WindowModeEditCondition.SetDisabledRichReason(TEXT("\n\n<Disabled>This setting can only be adjusted when the window mode is set to Windowed</>"));
		WindowModeEditCondition.SetDisabledForcedStringValue(ScreenResolution->GetMaximumAllowedResolution());
		
		ScreenResolution->AddEditCondition(WindowModeEditCondition);
		ScreenResolution->AddEditDependencyData(CreatedWindowMode);
		
		DisplayCategoryCollection->AddChildListData(ScreenResolution);
	}
	
	{
		UListDataObjectCollection* GraphicsCategoryCollection = NewObject<UListDataObjectCollection>();
		GraphicsCategoryCollection->SetDataId(FName("GraphicsCategoryCollection"));
		GraphicsCategoryCollection->SetDataDisplayName(FText::FromString(TEXT("Graphics")));
		VideoTabCollection->AddChildListData(GraphicsCategoryCollection);
		
		UListDataObject_Scalar* DisplayGamma = NewObject<UListDataObject_Scalar>();
		DisplayGamma->SetDataId(FName("DisplayGamma"));
		DisplayGamma->SetDataDisplayName(FText::FromString(TEXT("Display Gamma")));
		DisplayGamma->SetDescriptionRichText(GET_DESCRIPTION("DisplayGammaDescKey"));
		DisplayGamma->SetDisplayValueRange(TRange<float>(0.f, 1.f));
		DisplayGamma->SetOutputValueRange(TRange<float>(1.7f, 2.7f));
		DisplayGamma->SetSliderStepSize(0.01f);
		DisplayGamma->SetDisplayNumericType(ECommonNumericType::Percentage);
		DisplayGamma->SetNumberFormattingOptions(UListDataObject_Scalar::NoDecimal());
		DisplayGamma->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetDisplayGamma));
		DisplayGamma->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetDisplayGamma));
		DisplayGamma->SetDefaultValueFromString(LexToString(2.2f));
		GraphicsCategoryCollection->AddChildListData(DisplayGamma);
		
		UListDataObject_StringInteger* OverallQuality = NewObject<UListDataObject_StringInteger>();
		OverallQuality->SetDataId(FName("OverallQuality"));
		OverallQuality->SetDataDisplayName(FText::FromString(TEXT("Overall Quality")));
		OverallQuality->SetDescriptionRichText(GET_DESCRIPTION("OverallQualityDescKey"));
		OverallQuality->AddIntegerOption(0, FText::FromString(TEXT("Low")));
		OverallQuality->AddIntegerOption(1, FText::FromString(TEXT("Medium")));
		OverallQuality->AddIntegerOption(2, FText::FromString(TEXT("High")));
		OverallQuality->AddIntegerOption(3, FText::FromString(TEXT("Ultra")));
		OverallQuality->AddIntegerOption(4, FText::FromString(TEXT("Cinematic")));
		OverallQuality->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetOverallScalabilityLevel));
		OverallQuality->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetOverallScalabilityLevel));
		OverallQuality->SetShouldApplySettingsImmediately(true);
		GraphicsCategoryCollection->AddChildListData(OverallQuality);
		CreatedOverallQuality = OverallQuality;
		
		UListDataObject_Scalar* ResolutionScale = NewObject<UListDataObject_Scalar>();
		ResolutionScale->SetDataId(FName("ResolutionScale"));
		ResolutionScale->SetDataDisplayName(FText::FromString(TEXT("Resolution Scale")));
		ResolutionScale->SetDescriptionRichText(GET_DESCRIPTION("ResolutionScaleDescKey"));
		ResolutionScale->SetDisplayValueRange(TRange<float>(0.f, 1.f));
		ResolutionScale->SetOutputValueRange(TRange<float>(0.f, 1.f));
		ResolutionScale->SetSliderStepSize(0.01f);
		ResolutionScale->SetDisplayNumericType(ECommonNumericType::Percentage);
		ResolutionScale->SetNumberFormattingOptions(UListDataObject_Scalar::NoDecimal());
		ResolutionScale->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetResolutionScaleNormalized));
		ResolutionScale->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetResolutionScaleNormalized));
		ResolutionScale->SetShouldApplySettingsImmediately(true);
		ResolutionScale->AddEditDependencyData(CreatedOverallQuality);
		GraphicsCategoryCollection->AddChildListData(ResolutionScale);
		
		UListDataObject_StringInteger* GlobalIlluminationQuality = NewObject<UListDataObject_StringInteger>();
		GlobalIlluminationQuality->SetDataId(FName("GlobalIlluminationQuality"));
		GlobalIlluminationQuality->SetDataDisplayName(FText::FromString(TEXT("Global Illumination Quality")));
		GlobalIlluminationQuality->SetDescriptionRichText(GET_DESCRIPTION("GlobalIlluminationQualityDescKey"));
		GlobalIlluminationQuality->AddIntegerOption(0, FText::FromString(TEXT("Low")));
		GlobalIlluminationQuality->AddIntegerOption(1, FText::FromString(TEXT("Medium")));
		GlobalIlluminationQuality->AddIntegerOption(2, FText::FromString(TEXT("High")));
		GlobalIlluminationQuality->AddIntegerOption(3, FText::FromString(TEXT("Ultra")));
		GlobalIlluminationQuality->AddIntegerOption(4, FText::FromString(TEXT("Cinematic")));
		GlobalIlluminationQuality->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetGlobalIlluminationQuality));
		GlobalIlluminationQuality->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetGlobalIlluminationQuality));
		GlobalIlluminationQuality->SetShouldApplySettingsImmediately(true);
		GlobalIlluminationQuality->AddEditDependencyData(CreatedOverallQuality);
		CreatedOverallQuality->AddEditDependencyData(GlobalIlluminationQuality);
		GraphicsCategoryCollection->AddChildListData(GlobalIlluminationQuality);
		
		UListDataObject_StringInteger* ShadowQuality = NewObject<UListDataObject_StringInteger>();
		ShadowQuality->SetDataId(FName("ShadowQuality"));
		ShadowQuality->SetDataDisplayName(FText::FromString(TEXT("Shadow Quality")));
		ShadowQuality->SetDescriptionRichText(GET_DESCRIPTION("ShadowQualityDescKey"));
		ShadowQuality->AddIntegerOption(0, FText::FromString(TEXT("Low")));
		ShadowQuality->AddIntegerOption(1, FText::FromString(TEXT("Medium")));
		ShadowQuality->AddIntegerOption(2, FText::FromString(TEXT("High")));
		ShadowQuality->AddIntegerOption(3, FText::FromString(TEXT("Ultra")));
		ShadowQuality->AddIntegerOption(4, FText::FromString(TEXT("Cinematic")));
		ShadowQuality->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetShadowQuality));
		ShadowQuality->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetShadowQuality));
		ShadowQuality->SetShouldApplySettingsImmediately(true);
		ShadowQuality->AddEditDependencyData(CreatedOverallQuality);
		CreatedOverallQuality->AddEditDependencyData(ShadowQuality);
		GraphicsCategoryCollection->AddChildListData(ShadowQuality);
		
		UListDataObject_StringInteger* AntiAliasingQuality = NewObject<UListDataObject_StringInteger>();
		AntiAliasingQuality->SetDataId(FName("AntiAliasingQuality"));
		AntiAliasingQuality->SetDataDisplayName(FText::FromString(TEXT("Anti Aliasing Quality")));
		AntiAliasingQuality->SetDescriptionRichText(GET_DESCRIPTION("AntiAliasingDescKey"));
		AntiAliasingQuality->AddIntegerOption(0, FText::FromString(TEXT("Low")));
		AntiAliasingQuality->AddIntegerOption(1, FText::FromString(TEXT("Medium")));
		AntiAliasingQuality->AddIntegerOption(2, FText::FromString(TEXT("High")));
		AntiAliasingQuality->AddIntegerOption(3, FText::FromString(TEXT("Ultra")));
		AntiAliasingQuality->AddIntegerOption(4, FText::FromString(TEXT("Cinematic")));
		AntiAliasingQuality->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetAntiAliasingQuality));
		AntiAliasingQuality->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetAntiAliasingQuality));
		AntiAliasingQuality->SetShouldApplySettingsImmediately(true);
		AntiAliasingQuality->AddEditDependencyData(CreatedOverallQuality);
		CreatedOverallQuality->AddEditDependencyData(AntiAliasingQuality);
		GraphicsCategoryCollection->AddChildListData(AntiAliasingQuality);
		
		UListDataObject_StringInteger* ViewDistanceQuality = NewObject<UListDataObject_StringInteger>();
		ViewDistanceQuality->SetDataId(FName("ViewDistanceQuality"));
		ViewDistanceQuality->SetDataDisplayName(FText::FromString(TEXT("View Distance Quality")));
		ViewDistanceQuality->SetDescriptionRichText(GET_DESCRIPTION("ViewDistanceDescKey"));
		ViewDistanceQuality->AddIntegerOption(0, FText::FromString(TEXT("Near")));
		ViewDistanceQuality->AddIntegerOption(1, FText::FromString(TEXT("Medium")));
		ViewDistanceQuality->AddIntegerOption(2, FText::FromString(TEXT("Far")));
		ViewDistanceQuality->AddIntegerOption(3, FText::FromString(TEXT("Very Fat")));
		ViewDistanceQuality->AddIntegerOption(4, FText::FromString(TEXT("Cinematic")));
		ViewDistanceQuality->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetViewDistanceQuality));
		ViewDistanceQuality->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetViewDistanceQuality));
		ViewDistanceQuality->SetShouldApplySettingsImmediately(true);
		ViewDistanceQuality->AddEditDependencyData(CreatedOverallQuality);
		CreatedOverallQuality->AddEditDependencyData(ViewDistanceQuality);
		GraphicsCategoryCollection->AddChildListData(ViewDistanceQuality);
		
		UListDataObject_StringInteger* TextureQuality = NewObject<UListDataObject_StringInteger>();
		TextureQuality->SetDataId(FName("TextureQuality"));
		TextureQuality->SetDataDisplayName(FText::FromString(TEXT("Texture Quality")));
		TextureQuality->SetDescriptionRichText(GET_DESCRIPTION("TextureQualityDescKey"));
		TextureQuality->AddIntegerOption(0, FText::FromString(TEXT("Low")));
		TextureQuality->AddIntegerOption(1, FText::FromString(TEXT("Medium")));
		TextureQuality->AddIntegerOption(2, FText::FromString(TEXT("High")));
		TextureQuality->AddIntegerOption(3, FText::FromString(TEXT("Ultra")));
		TextureQuality->AddIntegerOption(4, FText::FromString(TEXT("Cinematic")));
		TextureQuality->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetTextureQuality));
		TextureQuality->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetTextureQuality));
		TextureQuality->SetShouldApplySettingsImmediately(true);
		TextureQuality->AddEditDependencyData(CreatedOverallQuality);
		CreatedOverallQuality->AddEditDependencyData(TextureQuality);
		GraphicsCategoryCollection->AddChildListData(TextureQuality);
		
		UListDataObject_StringInteger* VisualEffectQuality = NewObject<UListDataObject_StringInteger>();
		VisualEffectQuality->SetDataId(FName("VisualEffectQuality"));
		VisualEffectQuality->SetDataDisplayName(FText::FromString(TEXT("Visual Effect Quality")));
		VisualEffectQuality->SetDescriptionRichText(GET_DESCRIPTION("VisualEffectQualityDescKey"));
		VisualEffectQuality->AddIntegerOption(0, FText::FromString(TEXT("Low")));
		VisualEffectQuality->AddIntegerOption(1, FText::FromString(TEXT("Medium")));
		VisualEffectQuality->AddIntegerOption(2, FText::FromString(TEXT("High")));
		VisualEffectQuality->AddIntegerOption(3, FText::FromString(TEXT("Ultra")));
		VisualEffectQuality->AddIntegerOption(4, FText::FromString(TEXT("Cinematic")));
		VisualEffectQuality->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetViewDistanceQuality));
		VisualEffectQuality->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetVisualEffectQuality));
		VisualEffectQuality->SetShouldApplySettingsImmediately(true);
		VisualEffectQuality->AddEditDependencyData(CreatedOverallQuality);
		CreatedOverallQuality->AddEditDependencyData(VisualEffectQuality);
		GraphicsCategoryCollection->AddChildListData(VisualEffectQuality);
		
		UListDataObject_StringInteger* ReflectionQuality = NewObject<UListDataObject_StringInteger>();
		ReflectionQuality->SetDataId(FName("ReflectionQuality"));
		ReflectionQuality->SetDataDisplayName(FText::FromString(TEXT("Reflection Quality")));
		ReflectionQuality->SetDescriptionRichText(GET_DESCRIPTION("ReflectionQualityDescKey"));
		ReflectionQuality->AddIntegerOption(0, FText::FromString(TEXT("Low")));
		ReflectionQuality->AddIntegerOption(1, FText::FromString(TEXT("Medium")));
		ReflectionQuality->AddIntegerOption(2, FText::FromString(TEXT("High")));
		ReflectionQuality->AddIntegerOption(3, FText::FromString(TEXT("Ultra")));
		ReflectionQuality->AddIntegerOption(4, FText::FromString(TEXT("Cinematic")));
		ReflectionQuality->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetReflectionQuality));
		ReflectionQuality->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetReflectionQuality));
		ReflectionQuality->SetShouldApplySettingsImmediately(true);
		ReflectionQuality->AddEditDependencyData(CreatedOverallQuality);
		CreatedOverallQuality->AddEditDependencyData(ReflectionQuality);
		GraphicsCategoryCollection->AddChildListData(ReflectionQuality);
		
		UListDataObject_StringInteger* PostProcessingQuality = NewObject<UListDataObject_StringInteger>();
		PostProcessingQuality->SetDataId(FName("PostProcessingQuality"));
		PostProcessingQuality->SetDataDisplayName(FText::FromString(TEXT("Post Processing Quality")));
		PostProcessingQuality->SetDescriptionRichText(GET_DESCRIPTION("PostProcessingQualityDescKey"));
		PostProcessingQuality->AddIntegerOption(0, FText::FromString(TEXT("Low")));
		PostProcessingQuality->AddIntegerOption(1, FText::FromString(TEXT("Medium")));
		PostProcessingQuality->AddIntegerOption(2, FText::FromString(TEXT("High")));
		PostProcessingQuality->AddIntegerOption(3, FText::FromString(TEXT("Ultra")));
		PostProcessingQuality->AddIntegerOption(4, FText::FromString(TEXT("Cinematic")));
		PostProcessingQuality->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetPostProcessingQuality));
		PostProcessingQuality->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetPostProcessingQuality));
		PostProcessingQuality->SetShouldApplySettingsImmediately(true);
		PostProcessingQuality->AddEditDependencyData(CreatedOverallQuality);
		CreatedOverallQuality->AddEditDependencyData(PostProcessingQuality);
		GraphicsCategoryCollection->AddChildListData(PostProcessingQuality);
	}
	
	{
		UListDataObjectCollection* AdvancedGraphicsCategoryCollection = NewObject<UListDataObjectCollection>();
		AdvancedGraphicsCategoryCollection->SetDataId(FName("AdvancedGraphicsCategoryCollection"));
		AdvancedGraphicsCategoryCollection->SetDataDisplayName(FText::FromString(TEXT("Advanced Graphics")));
		VideoTabCollection->AddChildListData(AdvancedGraphicsCategoryCollection);
		
		UListDataObject_StringBool* VerticalSync = NewObject<UListDataObject_StringBool>();
		VerticalSync->SetDataId(FName("VerticalSync"));
		VerticalSync->SetDataDisplayName(FText::FromString(TEXT("V-Sync")));
		VerticalSync->SetDescriptionRichText(GET_DESCRIPTION("VerticalSyncDescKey"));
		VerticalSync->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(IsVSyncEnabled));
		VerticalSync->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetVSyncEnabled));
		VerticalSync->SetFalseAsDefaultValue();
		VerticalSync->SetShouldApplySettingsImmediately(true);
		
		FOptionsDataEditConditionDescriptor FullScreenOnlyCondition;
		FullScreenOnlyCondition.SetEditConditionFunc([CreatedWindowMode]()->bool
		{
			return CreatedWindowMode && CreatedWindowMode->GetCurrentValueAsEnum<EWindowMode::Type>() == EWindowMode::Type::Fullscreen;
		});
		FullScreenOnlyCondition.SetDisabledRichReason(TEXT("\n\n<Disabled>This setting can only be adjusted when the window mode is set to Fullscreen</>"));
		FullScreenOnlyCondition.SetDisabledForcedStringValue(TEXT("false"));
		VerticalSync->AddEditCondition(FullScreenOnlyCondition);
		
		AdvancedGraphicsCategoryCollection->AddChildListData(VerticalSync);
		
		UListDataObject_String* FrameRateLimit = NewObject<UListDataObject_String>();
		FrameRateLimit->SetDataId(FName("FrameRateLimit"));
		FrameRateLimit->SetDataDisplayName(FText::FromString(TEXT("Frame Rate Limit")));
		FrameRateLimit->SetDescriptionRichText(GET_DESCRIPTION("FrameRateLimitDescKey"));
		FrameRateLimit->AddDynamicOption(LexToString(30.f), FText::FromString(TEXT("30 FPS")));
		FrameRateLimit->AddDynamicOption(LexToString(60.f), FText::FromString(TEXT("60 FPS")));
		FrameRateLimit->AddDynamicOption(LexToString(90.f), FText::FromString(TEXT("90 FPS")));
		FrameRateLimit->AddDynamicOption(LexToString(120.f), FText::FromString(TEXT("120 FPS")));
		FrameRateLimit->AddDynamicOption(LexToString(0.f), FText::FromString(TEXT("No limit")));
		FrameRateLimit->SetDefaultValueFromString(LexToString(0.f));
		FrameRateLimit->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetFrameRateLimit));
		FrameRateLimit->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetFrameRateLimit));
		FrameRateLimit->SetShouldApplySettingsImmediately(true);
		
		AdvancedGraphicsCategoryCollection->AddChildListData(FrameRateLimit);
	}
	
	RegisteredOptionsTabCollections.Add(VideoTabCollection);
}

void UOptionsDataRegistry::InitControlCollectionTab(ULocalPlayer* InOwningLocalPlayer)
{
	UListDataObjectCollection* ControlTabCollection = NewObject<UListDataObjectCollection>(this);
	ControlTabCollection->SetDataId(FName("ControlTabCollection"));
	ControlTabCollection->SetDataDisplayName(FText::FromString(TEXT("Control")));
	
	auto InputSubsystem = InOwningLocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	check(InputSubsystem);
	
	auto InputUserSettings = InputSubsystem->GetUserSettings();
	
	UListDataObjectCollection* KeyboardMouseCategoryCollection = NewObject<UListDataObjectCollection>();
	KeyboardMouseCategoryCollection->SetDataId(FName("KeyboardMouseCategoryCollection"));
	KeyboardMouseCategoryCollection->SetDataDisplayName(FText::FromString(TEXT("Keyboard & Mouse")));
	ControlTabCollection->AddChildListData(KeyboardMouseCategoryCollection);
	
	{
		FPlayerMappableKeyQueryOptions KeyboardMouseOnly;
		KeyboardMouseOnly.KeyToMatch = EKeys::S;
		KeyboardMouseOnly.bMatchBasicKeyTypes = true;
		
		for (const auto& ProfilePair : InputUserSettings->GetAllAvailableKeyProfiles())
		{
			UEnhancedPlayerMappableKeyProfile* MappableKeyProfile = ProfilePair.Value;
			check(MappableKeyProfile);
			
			for (const TPair<FName, FKeyMappingRow>& MappingRowPair : MappableKeyProfile->GetPlayerMappingRows())
			{
				for (const FPlayerKeyMapping& KeyMapping : MappingRowPair.Value.Mappings)
				{
					if (MappableKeyProfile->DoesMappingPassQueryOptions(KeyMapping, KeyboardMouseOnly))
					{
						UListDataObject_KeyRemap* KeyRemapDataObject = NewObject<UListDataObject_KeyRemap>();
						KeyRemapDataObject->SetDataId(KeyMapping.GetMappingName());
						KeyRemapDataObject->SetDataDisplayName(KeyMapping.GetDisplayName());
						KeyRemapDataObject->InitKeyRemapData(InputUserSettings, MappableKeyProfile, ECommonInputType::MouseAndKeyboard, KeyMapping);
						
						KeyboardMouseCategoryCollection->AddChildListData(KeyRemapDataObject);
					}
				}
			}
		}
	}
	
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




