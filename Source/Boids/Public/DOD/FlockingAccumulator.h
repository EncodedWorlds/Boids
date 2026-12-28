#pragma once

// TODO: Integrate into Boid.h/.cpp file so both AOD and DOD systems can share logic.

struct FFlockingAccumulator
{
	FVector SeparationSum = FVector::ZeroVector;
	FVector AlignmentSum = FVector::ZeroVector;
	FVector CohesionSum = FVector::ZeroVector;
	
	int32 SeparationCount = 0;
	int32 AlignmentCount = 0;
	int32 CohesionCount = 0;
};
