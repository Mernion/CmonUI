// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "CmonLoadingScreenSubsystem.generated.h"


UCLASS()
class CMONUI_API UCmonLoadingScreenSubsystem : public UGameInstanceSubsystem, public FTickableGameObject
{
	GENERATED_BODY()

public:
	
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLoadingReasonUpdatedDelegate, const FString&, CurrentLoadingReason);
	
	UPROPERTY(BlueprintAssignable)
	FOnLoadingReasonUpdatedDelegate OnLoadingReasonUpdated;
	
	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;
	
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
	
	virtual UWorld* GetTickableGameObjectWorld() const override;
	virtual void Tick(float DeltaTime) override;
	virtual ETickableTickType GetTickableTickType() const override;
	virtual TStatId GetStatId() const override;
	virtual bool IsTickable() const override;
	
private:
	void OnMapPreLoaded(const FWorldContext& WorldContext, const FString&  MapName);
	void OnMapPostLoaded(UWorld* LoadedWorld);
	
	void TryUpdateLoadingScreen();
	bool IsPreLoadScreenActive() const;
	
	bool ShouldShowLoadingScreen();
	bool CheckTheNeedToShowLoadingScreen();
	
	void TryDisplayLoadingScreenIfNone();
	
	void TryRemoveLoadingScreen();
	
	void NotifyLoadingScreenVisibilityChanged(bool bIsVisible);
	
	bool bIsCurrentlyLoadingMap = false;
	
	float HoldLoadingScreenStartUpTime = -1.f;
	
	FString CurrentLoadingReason;
	
	TSharedPtr<SWidget> CachedCreatedLoadingScreenWidget;
};
