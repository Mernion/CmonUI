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
	
	UCmonGameUserSettings();
	
	static UCmonGameUserSettings* Get();
	
	UFUNCTION()
	FString GetCurrentGameDifficulty() const { return CurrentGameDifficulty; }
	
	UFUNCTION()
	void SetCurrentGameDifficulty(const FString& InNewDifficulty) { CurrentGameDifficulty = InNewDifficulty; }
	
	UFUNCTION()
	float GetOverallVolume() const { return OverallVolume; }
	
	UFUNCTION()
	void SetOverallVolume(float InNewVolume) { OverallVolume = InNewVolume; }
	
	UFUNCTION()
	float GetMusicVolume() const { return MusicVolume; }
	
	UFUNCTION()
	void SetMusicVolume(float InNewVolume) { MusicVolume = InNewVolume; }
	
	UFUNCTION()
	float GetSoundFXVolume() const { return SoundFXVolume; }
	
	UFUNCTION()
	void SetSoundFXVolume(float InNewVolume) { SoundFXVolume = InNewVolume; }
	
	UFUNCTION()
	bool GetAllowBackgroundAudio() const { return bAllowBackgroundAudio; }
	
	UFUNCTION()
	void SetAllowBackgroundAudio(bool InNewVolume) { bAllowBackgroundAudio = InNewVolume; }
	
	UFUNCTION()
	bool GetUseHDRAudioMode() const { return bUseHDRAudioMode; }
	
	UFUNCTION()
	void SetUseHDRAudioMode(bool InNewVolume) { bUseHDRAudioMode = InNewVolume; }
	
	UFUNCTION()
	float GetDisplayGamma() const;
	
	UFUNCTION()
	void SetDisplayGamma(float InNewVolume);

private:
	
	UPROPERTY(Config)
	FString CurrentGameDifficulty;
	
	UPROPERTY(Config)
	float OverallVolume;
	
	UPROPERTY(Config)
	float MusicVolume;
	
	UPROPERTY(Config)
	float SoundFXVolume;
	
	UPROPERTY(Config)
	bool bAllowBackgroundAudio;
	
	UPROPERTY(Config)
	bool bUseHDRAudioMode;
	
	UPROPERTY(Config)
	float DisplayGamma = 2.2f;
};
