// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameUserSettings.h"
#include "CmonGameUserSettings.generated.h"

/**
 * 
 */
UCLASS()
class CMONUI_API UCmonGameUserSettings : public UGameUserSettings
{
	GENERATED_BODY()
	
public:
	
	static UCmonGameUserSettings* Get();
	
	UFUNCTION()
	FString GetCurrentGameDifficulty() const { return CurrentGameDifficulty; }
	
	UFUNCTION()
	void SetCurrentGameDifficulty(const FString& InNewDifficulty) { CurrentGameDifficulty = InNewDifficulty; }
	
private:
	
	UPROPERTY(Config)
	FString CurrentGameDifficulty;
};
