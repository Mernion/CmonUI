// Fill out your copyright notice in the Description page of Project Settings.


#include "CmonUI/Public/Controllers/CmonPlayerController.h"

#include "Camera/CameraActor.h"
#include "Kismet/GameplayStatics.h"
#include "Settings/CmonGameUserSettings.h"

void ACmonPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	TArray<AActor*> FoundCameras;
	UGameplayStatics::GetAllActorsOfClassWithTag(this, ACameraActor::StaticClass(), FName("Default"), FoundCameras);

	if (FoundCameras.Num() > 0)
	{
		SetViewTarget(FoundCameras[0]);
	}
	
	UCmonGameUserSettings* GameUserSettings =  UCmonGameUserSettings::Get();
	if (GameUserSettings->GetLastCPUBenchmarkResult() == -1.f || GameUserSettings->GetLastGPUBenchmarkResult() == -1.f) 
	{
		GameUserSettings->RunHardwareBenchmark();
		GameUserSettings->ApplyHardwareBenchmarkResults();
	}
}



