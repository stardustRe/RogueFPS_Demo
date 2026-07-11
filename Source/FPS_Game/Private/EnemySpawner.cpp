// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemySpawner.h"
#include "TimerManager.h"
#include "BasicCharacter.h"
#include "Engine/World.h"
#include "Components/TextRenderComponent.h"
// Sets default values
AEnemySpawner::AEnemySpawner()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("DefaultSceneRoot"));

	// 2. 创建文字组件并挂载
	SpawnCountText = CreateDefaultSubobject<UTextRenderComponent>(TEXT("SpawnCountText"));
	SpawnCountText->SetupAttachment(RootComponent);

	// 3. 设置文字的默认样式 (居中、大小、颜色)
	SpawnCountText->SetHorizontalAlignment(EHTA_Center);
	SpawnCountText->SetWorldSize(80.0f); // 字号大小
	SpawnCountText->SetTextRenderColor(FColor::Red);
	SpawnCountText->SetText(FText::FromString(TEXT("Waiting...")));
}

// Called when the game starts or when spawned
void AEnemySpawner::BeginPlay()
{
	Super::BeginPlay();
	// 游戏开始时，启动循环定时器，每隔 SpawnInterval 秒调用一次 SpawnEnemyWave
	GetWorld()->GetTimerManager().SetTimer(SpawnTimerHandle, this, &AEnemySpawner::SpawnEnemyWave, SpawnInterval, true);
}


void AEnemySpawner::SpawnEnemyWave()
{
	if (!EnemyClassToSpawn) return;

	// 获取当前游戏经过的时间（秒），并换算成“分钟”
	float CurrentTimeInMinutes = GetWorld()->GetTimeSeconds() / 60.0f;

	// 获取当前时间应该生成多少个怪物
	float CurveValue = SpawnCountCurve.GetValueAtLevel(CurrentTimeInMinutes);
	int32 SpawnCount = FMath::RoundToInt(CurveValue);
	FString Msg = FString::Printf(TEXT("Wave Spawn: %d"), SpawnCount);
	SpawnCountText->SetText(FText::FromString(Msg));
	// 循环生成怪物
	for (int32 i = 0; i < SpawnCount; i++)
	{
		FVector SpawnLocation = GetActorLocation() + FVector(FMath::RandRange(-300.0f, 300.0f), FMath::RandRange(-300.0f, 300.0f), 0.0f);
		FRotator SpawnRotation = FRotator::ZeroRotator;

		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

		GetWorld()->SpawnActor<ABasicCharacter>(EnemyClassToSpawn, SpawnLocation, SpawnRotation, SpawnParams);
	}
}

