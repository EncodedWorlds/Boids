#pragma once

#include "CoreMinimal.h"


struct FBoidData
{
	TArray<FVector> Positions;
	TArray<FVector> Velocities;
	TArray<FVector> SteeringForces;
	
	// TODO: Add Forward Vector.
	
	int32 Num() const
	{
		return Positions.Num();
	}
	
	bool IsValidIndex(const int32 Index) const
	{
		return Positions.IsValidIndex(Index);
	}
	
	void Reserve(const int32 Capacity)
	{
		if (Capacity < 0 ) return;
		
		Positions.Reserve(Capacity);
		Velocities.Reserve(Capacity);
		SteeringForces.Reserve(Capacity);
	}
	
	int32 Add(const FVector& Position, const FVector& Velocity)
	{
		const int32 Index = Positions.Add(Position);
		
		Velocities.Add(Velocity);
		SteeringForces.Add(FVector::ZeroVector);
		
		return Index;
	}
	
	void Remove(const int32 Index)
	{
		if (!IsValidIndex(Index)) return;
		
		Positions.RemoveAtSwap(Index, 1, EAllowShrinking::No);
		Velocities.RemoveAtSwap(Index, 1, EAllowShrinking::No);
		SteeringForces.RemoveAtSwap(Index, 1, EAllowShrinking::No);
	}
	
	void Reset()
	{
		Positions.Reset();
		Velocities.Reset();
		SteeringForces.Reset();
	}
	
};
