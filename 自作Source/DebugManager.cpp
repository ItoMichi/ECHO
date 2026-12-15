// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/DebugManager.h"

#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerStart.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "Component/EnemyAIController.h"
#include "AIController.h"
#include "BrainComponent.h"
#include "GameFramework/Pawn.h"
#include "Actor/EchoPuzzlePillar.h"
#include "Subsystem/VROperatorSubsystem.h"


#include "Component/VRSpectatorComponent.h"

// Sets default values
ADebugManager::ADebugManager()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

}

// Called when the game starts or when spawned
void ADebugManager::BeginPlay()
{
	Super::BeginPlay();


	// =========================================
	// Enemy初期位置保存
	// =========================================

	if (IsValid(TargetEnemy))
	{
		EnemyInitialTransform =
			TargetEnemy->GetActorTransform();
	}


	// =========================================
	// Debugキー入力登録
	// =========================================

	APlayerController* PlayerController =
		GetWorld()->GetFirstPlayerController();

	if (IsValid(PlayerController))
	{
		EnableInput(PlayerController);

		if (InputComponent)
		{
			InputComponent->BindKey(
				EKeys::One,
				IE_Pressed,
				this,
				&ADebugManager::DebugToggleUI
			);

			InputComponent->BindKey(
				EKeys::Two,
				IE_Pressed,
				this,
				&ADebugManager::DebugPlayerRespawn
			);

			InputComponent->BindKey(
				EKeys::Three,
				IE_Pressed,
				this,
				&ADebugManager::DebugEnemyRespawn
			);

			InputComponent->BindKey(
				EKeys::Four,
				IE_Pressed,
				this,
				&ADebugManager::DebugToggleEnemyAI
			);

			InputComponent->BindKey(
				EKeys::Five,
				IE_Pressed,
				this,
				&ADebugManager::DebugActivateNearestPillar
			);

			InputComponent->BindKey(
				EKeys::Six,
				IE_Pressed,
				this,
				&ADebugManager::DebugActivateAllPillars
			);

			InputComponent->BindKey(
				EKeys::Seven,
				IE_Pressed,
				this,
				&ADebugManager::DebugToggleOperatorWindow
			);
		}
	}


	// =========================================
	// EnemyAIをOperatorSubsystemへ登録
	// =========================================

	if (!IsValid(TargetEnemy))
	{
		return;
	}

	APawn* EnemyPawn =
		Cast<APawn>(TargetEnemy);

	if (!IsValid(EnemyPawn))
	{
		return;
	}

	AEnemyAIController* EnemyAI =
		Cast<AEnemyAIController>(
			EnemyPawn->GetController()
		);

	if (!IsValid(EnemyAI))
	{
		return;
	}

	UGameInstance* GameInstance =
		GetGameInstance();

	if (!IsValid(GameInstance))
	{
		return;
	}

	UVROperatorSubsystem* OperatorSubsystem =
		GameInstance->GetSubsystem<UVROperatorSubsystem>();

	if (!IsValid(OperatorSubsystem))
	{
		return;
	}

	OperatorSubsystem->SetDebugEnemyAI(
		EnemyAI
	);
}


void ADebugManager::DebugPlayerRespawn()
{
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);

	if (!IsValid(PlayerPawn))
	{
		UE_LOG(LogTemp, Warning, TEXT("Debug : PlayerPawn not found"));
		return;
	}

	AActor* PlayerStart = UGameplayStatics::GetActorOfClass(
		GetWorld(),
		APlayerStart::StaticClass()
	);

	if (!IsValid(PlayerStart))
	{
		UE_LOG(LogTemp, Warning, TEXT("Debug : PlayerStart not found"));
		return;
	}

	PlayerPawn->SetActorLocationAndRotation(
		PlayerStart->GetActorLocation(),
		PlayerStart->GetActorRotation()
	);

	UE_LOG(LogTemp, Warning, TEXT("Debug : Player Respawn"));
}

void ADebugManager::DebugEnemyRespawn()
{
	if (!IsValid(TargetEnemy))
	{
		UE_LOG(LogTemp, Warning, TEXT("Debug : Enemy not found"));
		return;
	}

	TargetEnemy->SetActorTransform(EnemyInitialTransform);

	UE_LOG(LogTemp, Warning, TEXT("Debug : Enemy Respawn"));
}

void ADebugManager::DebugToggleEnemyAI()
{
	APawn* EnemyPawn =
		Cast<APawn>(TargetEnemy);

	if (!IsValid(EnemyPawn))
	{
		return;
	}

	AEnemyAIController* EnemyAI =
		Cast<AEnemyAIController>(
			EnemyPawn->GetController()
		);

	if (!IsValid(EnemyAI))
	{
		return;
	}

	EnemyAI->SetDebugPaused(
		!EnemyAI->IsDebugPaused()
	);
}
void ADebugManager::DebugActivateNearestPillar()
{
	APawn* Player =
		UGameplayStatics::GetPlayerPawn(
			GetWorld(),
			0
		);

	if (!IsValid(Player))
	{
		UE_LOG(
			LogTemp,
			Warning,
			TEXT("[DEBUG] Player not found")
		);

		return;
	}


	TArray<AActor*> Pillars;

	UGameplayStatics::GetAllActorsOfClass(
		GetWorld(),
		AEchoPuzzlePillar::StaticClass(),
		Pillars
	);

	if (Pillars.IsEmpty())
	{
		UE_LOG(
			LogTemp,
			Warning,
			TEXT("[DEBUG] Pillar not found")
		);

		return;
	}
	AEchoPuzzlePillar* NearestPillar = nullptr;

	float NearestDistance =
		TNumericLimits<float>::Max();


	for (AActor* Actor : Pillars)
	{
		AEchoPuzzlePillar* Pillar =
			Cast<AEchoPuzzlePillar>(Actor);

		if (!IsValid(Pillar))
		{
			continue;
		}

		// クリア済みは対象外
		if (Pillar->IsSolved())
		{
			continue;
		}

		const float Distance =
			FVector::DistSquared(
				Player->GetActorLocation(),
				Pillar->GetActorLocation()
			);

		if (Distance < NearestDistance)
		{
			NearestDistance = Distance;
			NearestPillar = Pillar;
		}
	}

	if (!IsValid(NearestPillar))
	{
		UE_LOG(
			LogTemp,
			Warning,
			TEXT("[DEBUG] 未クリアの柱がありません")
		);

		return;
	}

	UE_LOG(
		LogTemp,
		Warning,
		TEXT(
			"[DEBUG] Nearest Pillar = %s"
		),
		*NearestPillar->GetName()
	);
	NearestPillar->DebugForceSolve();
}
void ADebugManager::DebugActivateAllPillars()
{
	TArray<AActor*> Pillars;

	UGameplayStatics::GetAllActorsOfClass(
		GetWorld(),
		AEchoPuzzlePillar::StaticClass(),
		Pillars
	);

	if (Pillars.IsEmpty())
	{
		UE_LOG(
			LogTemp,
			Warning,
			TEXT("[DEBUG] Pillar not found")
		);

		return;
	}

	int32 SolvedCount = 0;

	for (AActor* Actor : Pillars)
	{
		AEchoPuzzlePillar* Pillar =
			Cast<AEchoPuzzlePillar>(Actor);

		if (!IsValid(Pillar))
		{
			continue;
		}

		if (Pillar->IsSolved())
		{
			continue;
		}

		Pillar->DebugForceSolve();
		SolvedCount++;
	}

	UE_LOG(
		LogTemp,
		Warning,
		TEXT("[DEBUG] Force solved pillars : %d"),
		SolvedCount
	);
}

void ADebugManager::DebugToggleUI()
{
	APawn* PlayerPawn =
		UGameplayStatics::GetPlayerPawn(
			GetWorld(),
			0
		);

	if (!IsValid(PlayerPawn))
	{
		UE_LOG(
			LogTemp,
			Warning,
			TEXT("[DEBUG] PlayerPawn not found")
		);
		return;
	}

	UVRSpectatorComponent* SpectatorComponent =
		PlayerPawn->FindComponentByClass<UVRSpectatorComponent>();

	if (!IsValid(SpectatorComponent))
	{
		UE_LOG(
			LogTemp,
			Warning,
			TEXT("[DEBUG] VRSpectatorComponent not found")
		);

		return;
	}

	SpectatorComponent->ToggleDebugPanel();
}

void ADebugManager::DebugToggleOperatorWindow()
{
	UGameInstance* GameInstance =
		GetGameInstance();

	if (!IsValid(GameInstance))
	{
		return;
	}


	UVROperatorSubsystem* OperatorSubsystem =
		GameInstance->GetSubsystem<UVROperatorSubsystem>();

	if (!IsValid(OperatorSubsystem))
	{
		return;
	}


	OperatorSubsystem->ToggleOperatorWindowMinimize();
}