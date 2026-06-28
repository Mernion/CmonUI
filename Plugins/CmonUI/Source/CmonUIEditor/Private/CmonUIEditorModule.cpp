// Copyright Epic Games, Inc. All Rights Reserved.

#include "CmonUIEditorModule.h"
#include "Modules/ModuleManager.h"

#define LOCTEXT_NAMESPACE "FCmonUIEditorModule"

void FCmonUIEditorModule::StartupModule()
{
	// Extension points for CmonUI editor tooling:
	// - Register a "CmonUI" advanced asset category and UAssetDefinitions for
	//   UDataAsset_Option* / UDataAsset_OptionsTabConfig* (grouping + icons).
	// - Register IDetailCustomization / IPropertyTypeCustomization for getter/setter pickers.
}

void FCmonUIEditorModule::ShutdownModule()
{
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FCmonUIEditorModule, CmonUIEditor)
