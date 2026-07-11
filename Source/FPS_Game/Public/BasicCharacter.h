// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameplayEffectTypes.h"
#include "BaseGameplayAbility.h"
#include "BasicCharacter.generated.h"

//DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHealthChangeEvent, float, NewValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHealthChangeEvent, float, NewValue, float, OldValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnRogueUpgradeChanged, ERogueUpgradeType, UpgradeType, int32, NewLevel);

UCLASS()
class FPS_GAME_API ABasicCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ABasicCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UPROPERTY(BlueprintAssignable, Category = "Ability")
	FOnHealthChangeEvent HPChangeEvent;
	UPROPERTY(BlueprintAssignable, Category = "Ability")
	FOnHealthChangeEvent EXPChangeEvent;
	UPROPERTY(BlueprintAssignable, Category = "Ability")
	FOnHealthChangeEvent LevelChangeEvent;
	UPROPERTY(BlueprintAssignable, Category = "Ability")
	FOnHealthChangeEvent SpeedChangeEvent;
	void OnHealthAttributeChanged(const FOnAttributeChangeData& Data);
	void OnEXPAttributeChanged(const FOnAttributeChangeData& Data);
	void OnLevelAttributeChanged(const FOnAttributeChangeData& Data);
	void OnSpeedAttributeChanged(const FOnAttributeChangeData& Data);

    // 1. 曲线数据源 (在蓝图中分别选中表格对应的行)
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Roguelike|Curves")
    FScalableFloat GetEXPCurve;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Roguelike|Curves")
    FScalableFloat BaseDamageCurve;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Roguelike|Curves")
    FScalableFloat FireRateCurve;

    // 分成两条曲线，因为表格里是两行数据
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Roguelike|Curves")
    FScalableFloat TotalAmmoCurve;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Roguelike|Curves")
    FScalableFloat MagSizeCurve;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Roguelike|Curves")
    FScalableFloat SlowDownCurve;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Roguelike|Curves")
    FScalableFloat SplashDamageCurve;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Roguelike|Curves")
    FScalableFloat VampCurve;

    // 2. 当前能力等级 (初始为 0 级)
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Roguelike|Levels")
    int32 GetEXPUpgradeLevel = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Roguelike|Levels")
    int32 DamageUpgradeLevel = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Roguelike|Levels")
    int32 FireRateUpgradeLevel = 0;

    // 弹匣和备弹共享这一个等级即可
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Roguelike|Levels")
    int32 AmmoUpgradeLevel = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Roguelike|Levels")
    int32 SlowDownUpgradeLevel = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Roguelike|Levels")
    int32 SplashUpgradeLevel = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Roguelike|Levels")
    int32 VampUpgradeLevel = 0;

    // 1. 声明一个给 UI 监听的事件
    UPROPERTY(BlueprintAssignable, Category = "Roguelike|Events")
    FOnRogueUpgradeChanged OnRogueUpgradeChangedEvent;

    // 2. 声明一个统一的升级执行函数 (UI 点按钮时只调用这个)
    UFUNCTION(BlueprintCallable, Category = "Roguelike|Upgrade")
    void ApplyRogueUpgrade(ERogueUpgradeType UpgradeType);
};
