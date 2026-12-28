#include "DOD/BoidFlocking.h"
#include "DOD/FlockingAccumulator.h"
#include "DOD/BoidData.h"
#include "DOD/BoidSettings.h"
#include "DOD/BoidSpatialGrid.h"


namespace
{
	void AddSeparationForce(
		FFlockingAccumulator& Accumulator, 
		const double DistanceSquared,
		const double SeparationRadiusSquared,
		const float SeparationRadius,
		const FVector& ToFlockmate)
	{
		if (SeparationRadius <= 0.0f) return;
		if (DistanceSquared >= SeparationRadiusSquared) return;
		
		// TODO: Deterministic diverting forces when Boids are in the same location.
		//		The concept is to generate the same direction using a hash of the two Boid identifiers and the simulation seed, then negate that direction for one of the Boids.
		// Randomly divert away from very close flockmates.
		if (DistanceSquared <= UE_SMALL_NUMBER)
		{
			Accumulator.SeparationSum += FMath::VRand();
			++Accumulator.SeparationCount;
			return;
		}
		
		const double Distance = FMath::Sqrt(DistanceSquared);
		const FVector FromFlockmate = -ToFlockmate;
		const FVector FromFlockmateNormalized = FromFlockmate / Distance;
		
		const double ProximityFactor = 1.0f - (Distance / SeparationRadius);
		
		Accumulator.SeparationSum += (FromFlockmateNormalized * ProximityFactor);
		
		++Accumulator.SeparationCount;
	}

	void AddAlignmentForce(
		FFlockingAccumulator& Accumulator,
		const double DistanceSquared,
		const double AlignmentRadiusSquared,
		const float AlignmentRadius, 
		const FVector& OtherBoidVelocity)
	{
		if (AlignmentRadius <= 0.0f) return;
		if (DistanceSquared > AlignmentRadiusSquared) return;
		
		Accumulator.AlignmentSum += OtherBoidVelocity;
		++Accumulator.AlignmentCount;
	}

	void AddCohesionForce(
		FFlockingAccumulator& Accumulator, 
		const double DistanceSquared, 
		const double CohesionRadiusSquared, 
		const float CohesionRadius, 
		const FVector& OtherBoidPosition)
	{
		if (CohesionRadius <= 0.0f) return;
		if (DistanceSquared > CohesionRadiusSquared) return;
		
		Accumulator.CohesionSum += OtherBoidPosition;
		++Accumulator.CohesionCount;
	}
}

namespace BoidFlocking
{
	FFlockingAccumulator AccumulateFlocking(
		int32 BoidIndex,
		const FBoidData& Boids,
		TArray<int32>& Flockmates,
		const FBoidSpatialGrid& SpatialGrid,
		const FBoidSettings& BoidSettings)
	{
		FFlockingAccumulator Accumulator;
		
		Flockmates.Reset();
		
		if (!Boids.IsValidIndex(BoidIndex))
		{
			UE_LOG(LogTemp, Warning, TEXT("Current Boid is invalid. Unable to calculate Flock Steering. Boid index: %i"), BoidIndex);
			return Accumulator;
		}
		
		// Clamp perception radii to safe values.
		const double SafeSeparationRadius = FMath::Max(0.0, static_cast<double>(BoidSettings.SeparationRadius));
		const double SafeAlignmentRadius = FMath::Max(0.0, static_cast<double>(BoidSettings.AlignmentRadius));
		const double SafeCohesionRadius = FMath::Max(0.0, static_cast<double>(BoidSettings.CohesionRadius));
		
		// Set query for largest perception radius.
		const double QueryRadius = FMath::Max3(SafeSeparationRadius, SafeAlignmentRadius, SafeCohesionRadius);
		
		// Exit early if perception radius is disabled or 0.
		if (QueryRadius <= 0.0f) return Accumulator;
		
		const double SeparationRadiusSquared = FMath::Square(SafeSeparationRadius);
		const double AlignmentRadiusSquared = FMath::Square(SafeAlignmentRadius);
		const double CohesionRadiusSquared = FMath::Square(SafeCohesionRadius);
		const double QueryRadiusSquared = FMath::Square(QueryRadius);
		
		const FVector BoidLocation = Boids.Positions[BoidIndex];
		
		// Get Flockmates from Spatial Grid.
		SpatialGrid.Query(
			BoidLocation,
			QueryRadius,
			Flockmates
		);
		
		// Calculate flocking forces from neighbors.
		for (const int32 Flockmate : Flockmates)
		{
			// Skip self.
			if (Flockmate == BoidIndex) continue;
			
			if (!Boids.IsValidIndex(Flockmate))
			{
				UE_LOG(LogTemp, Warning, TEXT("Other Boid is invalid. Unable to calculate Flock Steering. Current Boid: %i, Other Boid index: %i"), BoidIndex, Flockmate);
				continue;
			}
			
			// Remove Boids outside Query radius.
			const FVector ToFlockmate = Boids.Positions[Flockmate] - BoidLocation;
			const double DistanceSquared = ToFlockmate.SizeSquared();
			if (DistanceSquared > QueryRadiusSquared) continue;
			
			// TODO: Remove Boids outside FOV angles.
			// TODO: How to calculate Forward Vector for each Boid? Velocity? Doesn't work if Velocity is zero...
			// const FVector DirectionToFlockmate = ToFlockmate.GetSafeNormal();
			// const FVector BoidVelocity = Boids.Velocities[BoidIndex];
			// const double DotProduct = FVector::DotProduct(GetActorForwardVector(), DirectionToFlockmate);
			
			// TODO: Skip when flock steering strength is zero.
			
			// Accumulate Separation.
			AddSeparationForce(Accumulator, DistanceSquared, SeparationRadiusSquared, SafeSeparationRadius, ToFlockmate);
			AddAlignmentForce(Accumulator, DistanceSquared, AlignmentRadiusSquared, SafeAlignmentRadius, Boids.Velocities[Flockmate]);
			AddCohesionForce(Accumulator, DistanceSquared, CohesionRadiusSquared, SafeCohesionRadius, Boids.Positions[Flockmate]);
		}
		
		return Accumulator;
	}
}


