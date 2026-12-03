// Fill out your copyright notice in the Description page of Project Settings.


#include "FuelTankComponent.h"

// Sets default values for this component's properties
UFuelTankComponent::UFuelTankComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}


// Called when the game starts
void UFuelTankComponent::BeginPlay()
{
	if (MaxFuel <= 0.0f)
	{
		MaxFuel = 0.0f;
	}
	if (InitialFuel <= 0.0f)
	{
		InitialFuel = 0.0f;
	}
	Super::BeginPlay();

	CurrentFuel = FMath::Min(InitialFuel, MaxFuel);
	OnFuelChanged.Broadcast(CurrentFuel);
	// ...
}


// Called every frame
// void UFuelTankComponent::TickComponent(float DeltaTime, ELevelTick TickType,
//                                        FActorComponentTickFunction* ThisTickFunction)
// {
// 	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
//
// 	// ...
// }

bool UFuelTankComponent::UseTankFuel(float Fuel)
{
	if (Fuel < 0.0f)
	{
		return false;
	}
	float oldCurrentFuel = CurrentFuel;
	CurrentFuel = FMath::Clamp(CurrentFuel - Fuel, 0.0f, MaxFuel);
	if (FMath::IsNearlyEqual(CurrentFuel, 0.0f))
	{
		CurrentFuel = 0.0f;
	}
	if (oldCurrentFuel != CurrentFuel)
	{
		OnFuelChanged.Broadcast(CurrentFuel);
	}
	return CurrentFuel > 0.0f;
}

float UFuelTankComponent::GetTankFuel() const
{
	return CurrentFuel;
}

float UFuelTankComponent::RefillTank(float Fuel)
{
	if (Fuel < 0.0f)
	{
		return CurrentFuel;
	}
	float oldCurrentFuel = CurrentFuel;
	CurrentFuel = FMath::Min(CurrentFuel + Fuel, MaxFuel);
	if (oldCurrentFuel != CurrentFuel)
	{
		OnFuelChanged.Broadcast(CurrentFuel);
	}
	return CurrentFuel;
}
