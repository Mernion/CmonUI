// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleInterface.h"

/**
 * Editor-only module for the CmonUI plugin.
 * Home for editor tooling around the data-driven options system:
 * asset categories/definitions, detail customizations (e.g. getter/setter pickers), etc.
 * Runtime validation (IsDataValid) stays in the CmonUI runtime module under WITH_EDITOR.
 */
class FCmonUIEditorModule : public IModuleInterface
{
public:
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
};
