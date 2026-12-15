#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "VROperatorSubsystem.generated.h"


class UVRSpectatorComponent;

class UTextureRenderTarget2D;
class UMaterialInterface;
class UMaterialInstanceDynamic;
class AEnemyAIController;

class SWindow;
class SVerticalBox;

struct FSlateBrush;


UCLASS()
class TEST_VRPROJECT_API UVROperatorSubsystem
	: public UGameInstanceSubsystem
{
	GENERATED_BODY()


public:

	// GameInstance終了時
	virtual void Deinitialize() override;


	// 現在のLevelのVRSpectatorComponentを登録
	void RegisterSpectator(
		UVRSpectatorComponent* InSpectator
	);


	// 現在登録されているVRSpectatorComponentを解除
	void UnregisterSpectator(
		UVRSpectatorComponent* InSpectator
	);


	// OperatorWindow作成
	void CreateOperatorWindow(
		UTextureRenderTarget2D* RenderTarget,
		UMaterialInterface* DisplayMaterial,
		int32 WindowWidth,
		int32 WindowHeight
	);


	// OperatorWindow破棄
	void DestroyOperatorWindow();


	// Debugキー一覧表示切り替え
	void ToggleDebugPanel();

	void SetDebugEnemyAI(
		AEnemyAIController* InEnemyAI
	);
	//OperatorWindowの表示・非表示
	void ToggleOperatorWindowMinimize();
private:

	// 現在のLevelに存在するVRSpectatorComponent
	TWeakObjectPtr<UVRSpectatorComponent> CurrentSpectator;


	// PCオペレーター用Window
	TSharedPtr<SWindow> OperatorWindow;


	// RenderTarget表示用Brush
	TSharedPtr<FSlateBrush> OperatorBrush;


	// RenderTarget表示用MaterialInstance
	UPROPERTY()
	TObjectPtr<UMaterialInstanceDynamic> OperatorDisplayMID;


	// Debugキー一覧
	TSharedPtr<SVerticalBox> DebugKeyPanel;

	// Debugキー一覧の表示状態
	bool bDebugPanelVisible = true;

	//OperatorWindowが表示しているか
	bool bOperatorWindowMinimized = false;
	TWeakObjectPtr<AEnemyAIController> DebugEnemyAI;
};