#pragma once

#include "CoreMinimal.h"


struct FBoidSpatialGrid
{
public:
	explicit FBoidSpatialGrid(float InCellSize = 500.0f);
	
	void SetCellSize(float InCellSize);
	
	void Reset();
	void Reserve(int32 ExpectedCellCount);
	
	void Insert(int32 BoidIndex, const FVector& Position);
	
	void Query(const FVector& Position, float Radius, TArray<int32>& OutCandidates) const;
	
	FIntVector WorldToCell(const FVector& Position) const;
	
	FVector CellToWorld(const FIntVector& Cell) const;
	
	float GetCellSize() const { return CellSize; }
	
	int32 GetOccupiedCellCount() const
	{
		return GridCells.Num();
	}
	
	const TMap<FIntVector, TArray<int32>>& GetGridCells() const
	{
		return GridCells;
	}
	
private:
	float CellSize = 500.0f;
	
	double InvCellSize = 1.0f / 500.0f;
	
	// Map of Cell location to Boid Indexes within that cell.
	TMap<FIntVector, TArray<int32>> GridCells;
	
};
