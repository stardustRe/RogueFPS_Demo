// Fill out your copyright notice in the Description page of Project Settings.


#include "BasicCharacter.h"
#include "AbilitySystemComponent.h"
#include "BaseAttributeSet.h"

// Sets default values
ABasicCharacter::ABasicCharacter()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ABasicCharacter::BeginPlay()
{
	Super::BeginPlay();
	UAbilitySystemComponent* MyAbilitySystemComponent = this->FindComponentByClass<UAbilitySystemComponent>();
	if (MyAbilitySystemComponent) {
		MyAbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(UBaseAttributeSet::GetHPAttribute()).AddUObject(this, &ABasicCharacter::OnHealthAttributeChanged);
		MyAbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(UBaseAttributeSet::GetEXPAttribute()).AddUObject(this, &ABasicCharacter::OnEXPAttributeChanged);
		MyAbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(UBaseAttributeSet::GetLevelAttribute()).AddUObject(this, &ABasicCharacter::OnLevelAttributeChanged);
		MyAbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(UBaseAttributeSet::GetSpeedAttribute()).AddUObject(this, &ABasicCharacter::OnSpeedAttributeChanged);

	}
}

// Called every frame
void ABasicCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ABasicCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void ABasicCharacter::OnHealthAttributeChanged(const FOnAttributeChangeData& Data)
{
	HPChangeEvent.Broadcast(Data.NewValue, Data.OldValue);

}
void ABasicCharacter::OnEXPAttributeChanged(const FOnAttributeChangeData& Data)
{
	EXPChangeEvent.Broadcast(Data.NewValue, Data.OldValue);
}

void ABasicCharacter::OnLevelAttributeChanged(const FOnAttributeChangeData& Data)
{
	LevelChangeEvent.Broadcast(Data.NewValue, Data.OldValue);
}

void ABasicCharacter::OnSpeedAttributeChanged(const FOnAttributeChangeData& Data)
{
	SpeedChangeEvent.Broadcast(Data.NewValue, Data.OldValue);
}

void ABasicCharacter::ApplyRogueUpgrade(ERogueUpgradeType UpgradeType)
{
    int32 NewLevel = 0;

    // 1. 根据类型增加对应的等级
    switch (UpgradeType)
    {
        
    case ERogueUpgradeType::GetEXP:
        GetEXPUpgradeLevel++;
        NewLevel = GetEXPUpgradeLevel;
        break;
    case ERogueUpgradeType::Damage:
        DamageUpgradeLevel++;
        NewLevel = DamageUpgradeLevel;
        break;
    case ERogueUpgradeType::FireRate:
        FireRateUpgradeLevel++;
        NewLevel = FireRateUpgradeLevel;
        break;
    case ERogueUpgradeType::Ammo:
        AmmoUpgradeLevel++;
        NewLevel = AmmoUpgradeLevel;
        break;
    case ERogueUpgradeType::SlowDown:
        SlowDownUpgradeLevel++;
        NewLevel = SlowDownUpgradeLevel;
        break;
    case ERogueUpgradeType::Splash:
        SplashUpgradeLevel++;
        NewLevel = SplashUpgradeLevel;
        break;
    case ERogueUpgradeType::Vamp:
        VampUpgradeLevel++;
        NewLevel = VampUpgradeLevel;
        break;
    }

    // 2. 核心：广播通知！告诉所有监听这个事件的人（MainUI），这个能力升到了几级
    OnRogueUpgradeChangedEvent.Broadcast(UpgradeType, NewLevel);
}

