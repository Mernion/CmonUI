// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/ActivatableWidget.h"
#include "Controllers/CmonPlayerController.h"

ACmonPlayerController* UActivatableWidget::GetOwningPlayerController()
{
	if (!CachedOwningPC.IsValid())
	{
		CachedOwningPC = GetOwningPlayer<ACmonPlayerController>();
	}

	return CachedOwningPC.IsValid() ? CachedOwningPC.Get() : nullptr;
}




