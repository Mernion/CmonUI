// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "CmonPlayerController.generated.h"

/**
 * 
 */
UCLASS()
class CMONUI_API ACmonPlayerController : public APlayerController
{
	GENERATED_BODY()
	
protected:

	virtual void OnPossess(APawn* InPawn) override;
	
	
};
