// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ScalableFloat.h"
#include "EnemySpawner.generated.h"

UCLASS()
class FPS_GAME_API AEnemySpawner : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AEnemySpawner();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	

	// 要生成的敌人蓝图类
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
	TSubclassOf<class ABasicCharacter> EnemyClassToSpawn;

	// 每次刷新的间隔时间 (秒)，例如每 10 秒刷一波
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
	float SpawnInterval = 10.0f;

	// 随时间变化的生成数量曲线(X轴为分钟，Y轴为数量)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
	FScalableFloat SpawnCountCurve;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class UTextRenderComponent* SpawnCountText;

	// 定时器句柄
	FTimerHandle SpawnTimerHandle;

	// 核心刷怪函数
	UFUNCTION(BlueprintCallable, Category = "Spawning")
	void SpawnEnemyWave();
};
