// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseAttributeSet.h"
#include "GameplayEffectExtension.h"

void UBaseAttributeSet::PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);
	if (Data.EvaluatedData.Attribute == GetHPAttribute()) {
		SetHP(FMath::Clamp(GetHP(), 0.0, GetMaxHP()));//夹值
	}
	if (Data.EvaluatedData.Attribute == GetEXPAttribute()) {
		// 如果当前经验 >= 升级所需经验
		if (GetEXP() >= GetMaxEXP()) {
			// 1. 先把溢出的经验算好并“存”起来（这时候还是旧的 MaxEXP）
			float LeftoverEXP = GetEXP() - GetMaxEXP();

			// 2. 提升等级
			SetLevel(GetLevel() + 1.0f);

			// 3. 提升最大经验值 (比如 100 变成 150)
			SetMaxEXP(GetMaxEXP() * 1.5f);

			// 4. 【最后一步】再设置当前经验值！
			// 此时会触发 UI 刷新。当 UI 刷新时去读取 MaxEXP，读取到的就是上面刚改好的 150 了！
			SetEXP(LeftoverEXP);
		}
	}
}
