// Fill out your copyright notice in the Description page of Project Settings.


#include "EngineComponent.h"

// Sets default values for this component's properties
UEngineComponent::UEngineComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UEngineComponent::BeginPlay()
{
	Super::BeginPlay();
	if (AActor* owner = GetOwner(); owner)
	{
		FuelTank = owner->FindComponentByClass<UFuelTankComponent>();
	}
	
	TemperatureCelsius = InitialTemperatureCelsius;
	SetLoadPercent(InitialLoadPercent);
	
	FuelConsumptionAt0 = FMath::Max(FuelConsumptionAt0, 0.0f);
	FuelConsumptionAt100 = FMath::Max(FuelConsumptionAt100, 0.0f);
	
	MaxHeatingSpeedCelsiusSecond = FMath::Max(MaxHeatingSpeedCelsiusSecond, 0.0f);	
	CoolingSpeedCelsiusSecond = FMath::Max(CoolingSpeedCelsiusSecond, 0.0f);	
	
	NoOverheatTemperature = FMath::Min(NoOverheatTemperature, OverheatTemperature);
}


// Called every frame
void UEngineComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
	bool oldRunning = bIsRunning;
	bool oldOverheating = bIsOverheating;
	float oldTemperatureCelsius = TemperatureCelsius;
	
	if (bIsRunning && !IsValid(FuelTank))
	{
		bIsRunning = false;
	}
	if (bIsRunning)
	{
		float load = LoadPercent / 100.0f;	
		float fuelConsumption = FuelConsumptionAt0 + load * (FuelConsumptionAt100 - FuelConsumptionAt0);
		float temperatureSpeed = load * MaxHeatingSpeedCelsiusSecond;
		
		TemperatureCelsius += temperatureSpeed * DeltaTime;
		if (!FuelTank->UseTankFuel(fuelConsumption * DeltaTime))
		{
			bIsRunning = false;
		}
		if (TemperatureCelsius >= OverheatTemperature) {
			bIsRunning = false;
			bIsOverheating = true;
		}
	} else if (TemperatureCelsius > InitialTemperatureCelsius) {
		TemperatureCelsius = FMath::Max(
			TemperatureCelsius - CoolingSpeedCelsiusSecond * DeltaTime,
			InitialTemperatureCelsius);
	}
	if (bIsOverheating && TemperatureCelsius <= NoOverheatTemperature)
	{
		bIsOverheating = false;	
	}
	
	if (oldRunning != bIsRunning || oldOverheating != bIsOverheating || oldTemperatureCelsius != TemperatureCelsius)
	{
		OnEngineStateChanged.Broadcast();
	}
}

void UEngineComponent::StartEngine()
{
	if (!bIsRunning && IsValid(FuelTank) && !bIsOverheating && FuelTank->GetTankFuel() > 0.0f)
	{
		bIsRunning = true;
		OnEngineStateChanged.Broadcast();
	}
}

void UEngineComponent::StopEngine()
{	
	if (bIsRunning)
	{
		bIsRunning = false;
		OnEngineStateChanged.Broadcast();
	}
}

void UEngineComponent::SetLoadPercent(float Load)
{
	float oldLoadPercent = LoadPercent;
	LoadPercent = FMath::Clamp(Load, 0.0f, 100.0f);
	if (oldLoadPercent != LoadPercent)
	{
		OnEngineStateChanged.Broadcast();
	}	
}

float UEngineComponent::GetLoadPercent() const
{
	return LoadPercent;
}

float UEngineComponent::GetTemperatureCelsius() const
{
	return TemperatureCelsius;
}

bool UEngineComponent::GetRunningState() const
{
	return bIsRunning;
}

bool UEngineComponent::GetOverheatingState() const
{
	return bIsOverheating;
}

