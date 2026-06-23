// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "OptionsDataRegistry.generated.h"

class UListDataObjectCollection;
class UListDataObjectBase;
/**
 * 
 */
UCLASS()
class CMONUI_API UOptionsDataRegistry : public UObject
{
	GENERATED_BODY()
	
public:
	void InitOptionsDataRegistry(ULocalPlayer* InOwningLocalPlayer);
	
	const TArray<UListDataObjectCollection*>& GetRegisteredOptionsTabCollections() const {return RegisteredOptionsTabCollections;};
	
	TArray<UListDataObjectBase*> GetListSourceItemsBySelectedTabId(const FName& InSelectedTabId) const;
	
private:
	
	void FindChildListDataRecursively(UListDataObjectBase* InParentData, TArray<UListDataObjectBase*>& OutFoundChildListData) const;
	
	void InitGameplayCollectionTab();
	void InitAudioCollectionTab();
	void InitVideoCollectionTab();
	void InitControlCollectionTab(ULocalPlayer* InOwningLocalPlayer);
	
	UPROPERTY(Transient)
	TArray<UListDataObjectCollection*> RegisteredOptionsTabCollections;
	
};
