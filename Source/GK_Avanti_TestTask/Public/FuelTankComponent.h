// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "FuelTankComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnFuelChanged, float, NewFuel);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class GK_AVANTI_TESTTASK_API UFuelTankComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UFuelTankComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

// public:
// 	// Called every frame
// 	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
// 	                           FActorComponentTickFunction* ThisTickFunction) override;
//
private:
	UPROPERTY(VisibleInstanceOnly, Transient, Category="Tank")
	float CurrentFuel;

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Tank")
	float InitialFuel = 10.0f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tank")
	float MaxFuel = 10.0f;
	
	UPROPERTY(BlueprintAssignable, Category="Tank")
	FOnFuelChanged OnFuelChanged;	

	// Returns false if there is no fuel left
	UFUNCTION(BlueprintCallable)
	bool UseTankFuel(float Fuel);

	UFUNCTION(BlueprintCallable, BlueprintPure)
	float GetTankFuel() const;

	// Returns new value of tank
	UFUNCTION(BlueprintCallable)
	float RefillTank(float Fuel);
};
