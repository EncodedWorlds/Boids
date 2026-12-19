#include "DOD/BoidSpatialGrid.h"

FBoidSpatialGrid::FBoidSpatialGrid(float InCellSize)
{
	SetCellSize(InCellSize);
}

void FBoidSpatialGrid::SetCellSize(float InCellSize)
{
	if (!FMath::IsFinite(InCellSize) || InCellSize <= 0.0f)
	{
		UE_LOG(LogTemp, Warning, TEXT("Spatial grid cell size must be positive and finite."))
		return;
	}
	
	if (CellSize == InCellSize) return;
	
	CellSize = InCellSize;
	InvCellSize = 1.0 / static_cast<double>(CellSize);
	
	Reset();
}

void FBoidSpatialGrid::Reset()
{
	GridCells.Reset();
}

void FBoidSpatialGrid::Reserve(int32 ExpectedCellCount)
{
	GridCells.Reserve(ExpectedCellCount);
}

void FBoidSpatialGrid::Insert(int32 BoidIndex, const FVector& Position)
{
	const FIntVector Cell = WorldToCell(Position);
	
	GridCells.FindOrAdd(Cell).Add(BoidIndex);
}

void FBoidSpatialGrid::Query(const FVector& Position, float Radius, TArray<int32>& OutCandidates) const
{
	OutCandidates.Reset();
	
	if (!FMath::IsFinite(Radius) || Radius < 0.0f)
	{
		UE_LOG(LogTemp, Warning, TEXT("Spacial query radius must be non-negative and finite."));
		return;
	}
	
	const FVector Extent(Radius);
	
	const FIntVector MinCell = WorldToCell(Position - Extent);
	const FIntVector MaxCell = WorldToCell(Position + Extent);
	
	for (int32 X = MinCell.X; X <= MaxCell.X; ++X)
	{
		for (int32 Y = MinCell.Y; Y <= MaxCell.Y; ++Y)
		{
			for (int32 Z = MinCell.Z; Z <= MaxCell.Z; ++Z)
			{
				const FIntVector Cell(X, Y, Z);
				
				const TArray<int32>* CellIndices = GridCells.Find(Cell);
				
				if (CellIndices)
				{
					OutCandidates.Append(*CellIndices);
				}
			}
			
		}
	}
}

FIntVector FBoidSpatialGrid::WorldToCell(const FVector& Position) const
{
	return FIntVector(
		FMath::FloorToInt(Position.X * InvCellSize),
		FMath::FloorToInt(Position.Y * InvCellSize),
		FMath::FloorToInt(Position.Z * InvCellSize)
		);
}

FVector FBoidSpatialGrid::CellToWorld(const FIntVector& Cell) const
{
	return FVector(
		(static_cast<double>(Cell.X) + 0.5) * CellSize,
		(static_cast<double>(Cell.Y) + 0.5) * CellSize,
		(static_cast<double>(Cell.Z) + 0.5) * CellSize
	);
}
