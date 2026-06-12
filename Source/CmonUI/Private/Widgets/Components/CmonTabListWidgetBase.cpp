// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/Components/CmonTabListWidgetBase.h"

#include "Editor/WidgetCompilerLog.h"
#include "Widgets/Components/CmonButtonBase.h"

#if WITH_EDITOR
void UCmonTabListWidgetBase::ValidateCompiledDefaults(class IWidgetCompilerLog& CompileLog) const
{
	Super::ValidateCompiledDefaults(CompileLog);
	
	if (!TabButtonEntryWidgetClass)
	{
		CompileLog.Error(FText::FromString(TEXT("TabButtonEntryWidgetClass is not set")));
	}
}
#endif

void UCmonTabListWidgetBase::RequestRegisterTab(const FName& InTabId, const FText& InTabDisplayName)
{
	RegisterTab(InTabId, TabButtonEntryWidgetClass, nullptr);
	
    if (UCmonButtonBase* FoundButton = Cast<UCmonButtonBase>(GetTabButtonBaseByID(InTabId)))
    {
	    FoundButton->SetButtonText(InTabDisplayName);
    }
}

