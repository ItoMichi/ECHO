// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "VRSpectatorComponent.generated.h"


class UTextureRenderTarget2D;
class UMaterialInterface;
struct FSlateBrush;

class AEchoPuzzlePillar;


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TEST_VRPROJECT_API UVRSpectatorComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UVRSpectatorComponent();

	void ToggleDebugPanel();
	FText GetElapsedTimeText() const;
	FText GetPillarCountText() const;
	FText GetFPSText() const;
protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;


	// PC用Window横幅
	UPROPERTY(EditAnywhere, Category = "VR Spectator")
	int32 WindowWidth = 1280;

	// PC用Window縦幅
	UPROPERTY(EditAnywhere, Category = "VR Spectator")
	int32 WindowHeight = 720;

	// PC観戦画面のFOV
	UPROPERTY(EditAnywhere, Category = "VR Spectator")
	float OperatorFOV = 90.0f;
	//Operator画面専用PostProcess
	UPROPERTY(EditAnywhere, Category = "VR Spectator")
	UMaterialInterface* OperatorPostProcessMaterial;

	UPROPERTY(EditAnywhere, Category = "VR Spectator")
	TObjectPtr<UMaterialInterface> OperatorDisplayMaterial;
private:
	// PC観戦用RenderTarget
	UPROPERTY(EditAnywhere, Category = "VR Spectator")
	TObjectPtr<UTextureRenderTarget2D> OperatorRenderTarget;

	// PC観戦用SceneCapture
	UPROPERTY()
	TObjectPtr<USceneCaptureComponent2D> SceneCaptureComponent;

	// Mainレベル開始からの経過時間
	float LevelStartTime = 0.0f;

	UPROPERTY()
	TArray<TWeakObjectPtr<AEchoPuzzlePillar>> LevelPillars;

};
