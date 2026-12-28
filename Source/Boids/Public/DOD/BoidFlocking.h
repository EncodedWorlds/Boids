#pragma once

#include "CoreMinimal.h"
#include "FlockingAccumulator.h"


struct FBoidSettings;
struct FBoidData;
struct FBoidSpatialGrid;
struct FFlockingAccumulator;

namespace BoidFlocking
{
	FFlockingAccumulator AccumulateFlocking(
		int32 BoidIndex,
		const FBoidData& Boids,
		TArray<int32>& Flockmates,
		const FBoidSpatialGrid& SpatialGrid,
		const FBoidSettings& BoidSettings
	);
}

// namespace 
// {
// 	void AddSeparationForce(
// 		FFlockingAccumulator& Accumulator,
// 		const double DistanceSquared,
// 		const double SeparationRadiusSquared,
// 		const float SeparationRadius,
// 		const FVector& ToFlockmate
// 	);
// 	
// 	void AddAlignmentForce(
// 		FFlockingAccumulator& Accumulator,
// 		const double DistanceSquared,
// 		const double AlignmentRadiusSquared,
// 		const float AlignmentRadius,
// 		const FVector& OtherBoidVelocity
// 	);
// 	
// 	void AddCohesionForce(
// 		FFlockingAccumulator& Accumulator,
// 		const double DistanceSquared,
// 		const double CohesionRadiusSquared,
// 		const float CohesionRadius,
// 		const FVector& OtherBoidPosition
// 	);
// }
