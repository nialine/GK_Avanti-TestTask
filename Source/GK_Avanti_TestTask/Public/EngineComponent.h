// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Components/ActorComponent.h"
#include "CoreMinimal.h"
#include "FuelTankComponent.h"
#include "EngineComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnEngineStateChanged);

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class GK_AVANTI_TESTTASK_API UEngineComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UEngineComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void
	TickComponent(float DeltaTime, ELevelTick TickType,
	              FActorComponentTickFunction* ThisTickFunction) override;

private:
	UPROPERTY(VisibleInstanceOnly, Transient, Category="Engine")
	bool bIsRunning;

	UPROPERTY(VisibleInstanceOnly, Transient, Category="Engine")
	bool bIsOverheating;

	UPROPERTY(VisibleInstanceOnly, Transient, Category="Engine")
	float TemperatureCelsius;

	UPROPERTY(VisibleInstanceOnly, Transient, Category="Engine")
	float LoadPercent;

	UPROPERTY(Transient)
	TObjectPtr<UFuelTankComponent> FuelTank = nullptr;


	UPROPERTY(EditAnywhere, Category="Engine")
	float InitialTemperatureCelsius = 20.0f;

	UPROPERTY(EditAnywhere, Category="Engine", meta=(ClampMin="0.0", ClampMax="100.0"))
	float InitialLoadPercent = 0.0f;

	UPROPERTY(EditAnywhere, Category="Engine", meta=(ClampMin="0.0"))
	float FuelConsumptionAt0 = 0.2f;
	UPROPERTY(EditAnywhere, Category="Engine", meta=(ClampMin="0.0"))
	float FuelConsumptionAt100 = 1.0f;

	UPROPERTY(EditAnywhere, Category="Engine", meta=(ClampMin="0.0"))
	float MaxHeatingSpeedCelsiusSecond = 10.0f;
	UPROPERTY(EditAnywhere, Category="Engine", meta=(ClampMin="0.0"))
	float CoolingSpeedCelsiusSecond = 5.0f;

	UPROPERTY(EditAnywhere, Category="Engine")
	float OverheatTemperature = 100.0f;
	UPROPERTY(EditAnywhere, Category="Engine")
	float NoOverheatTemperature = 80.0f;

public:
	UPROPERTY(BlueprintAssignable, Category="Engine")
	FOnEngineStateChanged OnEngineStateChanged;
	
	UFUNCTION(BlueprintCallable, Category="Engine")
	void StartEngine();

	UFUNCTION(BlueprintCallable, Category="Engine")
	void StopEngine();

	UFUNCTION(BlueprintCallable, Category="Engine")
	void SetLoadPercent(float Load);
	
	UFUNCTION(BlueprintCallable, Category="Engine")
	float GetLoadPercent() const;
	
	UFUNCTION(BlueprintCallable, Category="Engine")
	float GetTemperatureCelsius() const;
	
	UFUNCTION(BlueprintCallable, Category="Engine")
	bool GetRunningState() const;
	
	UFUNCTION(BlueprintCallable, Category="Engine")
	bool GetOverheatingState() const;
};
