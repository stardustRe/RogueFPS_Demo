// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "Engine/DataTable.h"
#include "BaseGameplayAbility.generated.h"

/**
 *
 */

 // 1. 定义一个枚举，用来区分抽到了哪种能力
UENUM(BlueprintType)
enum class ERogueUpgradeType : uint8
{
	GetEXP,
	Damage,
	FireRate,
	Ammo,
	SlowDown,
	Splash,
	Vamp
};

// 2. 定义数据表的行结构
USTRUCT(BlueprintType)
struct FRogueUpgradeRow : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ERogueUpgradeType UpgradeType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText UpgradeName; // 技能名称，例如 "火力强化"

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTexture2D* Icon; // 技能图标

	// (可选) 最高等级限制，比如这个技能最多升 5 级
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 MaxLevel = 3;
};


UCLASS()
class FPS_GAME_API UBaseGameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()
public:


};
