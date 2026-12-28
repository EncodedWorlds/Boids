// Copyright ©2020 Samuel Harrison

#include "DOD/BoidManager.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "DrawDebugHelpers.h"
#include "DOD/BoidFlocking.h"
#include "DOD/FlockingAccumulator.h"


ABoidManager::ABoidManager()
{
	PrimaryActorTick.bCanEverTick = true;
	
	BoidISM = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("BoidISM"));
	SetRootComponent(BoidISM);
	BoidISM->SetMobility(EComponentMobility::Movable);
	BoidISM->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	BoidISM->SetGenerateOverlapEvents(false);
	BoidISM->SetCanEverAffectNavigation(false);
	BoidISM->SetRemoveSwap();
	
}

void ABoidManager::BeginPlay()
{
	Super::BeginPlay();
	
	BoidData.Reserve(InitialCapacity);
	InstanceTransforms.Reserve(InitialCapacity);
	
	SpatialGrid.SetCellSize(SpatialCellSize);
	
}

void ABoidManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (BoidData.Num() == 0) return;
	
	UpdateSimulation(DeltaTime);
	UpdateRendering();
	
}

int32 ABoidManager::AddBoid(const FVector& Position, const FVector& Velocity)
{
	const FVector InitialVelocity = Velocity.GetClampedToMaxSize(BoidSettings.MaxSpeed);
	
	const int32 Index = BoidData.Add(Position, InitialVelocity);
	
	const FTransform Transform(
		InitialVelocity.Rotation(), 
		Position, 
		FVector::OneVector
		);
	
	InstanceTransforms.Add(Transform);
	
	BoidISM->AddInstance(Transform, true);
	
	return Index;
}

void ABoidManager::RemoveBoid(int32 Index)
{
	if (!BoidData.IsValidIndex(Index)) return;
	if (!BoidISM->RemoveInstance(Index)) return;
	
	BoidData.Remove(Index);
	
	InstanceTransforms.RemoveAtSwap(Index, 1, EAllowShrinking::No);
}

void ABoidManager::ClearBoids()
{
	BoidData.Reset();
	InstanceTransforms.Reset();
	
	BoidISM->ClearInstances();
}

int32 ABoidManager::GetBoidCount() const
{
	return BoidData.Num();
}

void ABoidManager::CalculateSteeringForces()
{
	for (int32 i = 0; i < BoidData.Num(); ++i)
	{
		const FFlockingAccumulator FlockingForces = BoidFlocking::AccumulateFlocking(i,	BoidData, Flockmates, SpatialGrid, BoidSettings);
		
		// TODO: Calculate separation steering.
		// TODO: Calculate alignment steering.
		// TODO: Calculate cohesion steering.
		// TODO: Calculate final steering force.
	
	}
}

void ABoidManager::UpdateSimulation(float DeltaTime)
{
	RebuildSpatialGrid();
	DrawSpatialGrid();
	// TestSpatialQuery();	// Tests Boid neighbor Query system in spatial grid.
	
	CalculateSteeringForces();
	
	UpdateMovement(DeltaTime);
}

void ABoidManager::UpdateMovement(float DeltaTime)
{
	const int32 BoidCount = BoidData.Num();
	
	for (int32 Index = 0; Index < BoidCount; ++Index)
	{
		FVector& Position = BoidData.Positions[Index];
		FVector& Velocity = BoidData.Velocities[Index];
		const FVector& SteeringForce = BoidData.SteeringForces[Index];
		
		Velocity += SteeringForce * DeltaTime;
		Velocity = Velocity.GetClampedToMaxSize(BoidSettings.MaxSpeed);
		
		Position += Velocity * DeltaTime;
	}
}

void ABoidManager::UpdateRendering()
{
	const int32 BoidCount = BoidData.Num();
	
	for (int32 Index = 0; Index < BoidCount; ++Index)
	{
		const FVector& Position = BoidData.Positions[Index];
		const FVector& Velocity = BoidData.Velocities[Index];
		FTransform& Transform = InstanceTransforms[Index];
		
		Transform.SetLocation(Position);
		
		if (!Velocity.IsNearlyZero())
		{
			Transform.SetRotation(Velocity.ToOrientationQuat());
		}
		
	}
	
	BoidISM->BatchUpdateInstancesTransforms(
		0,
		InstanceTransforms,
		true,
		true,
		false
		);
}

void ABoidManager::RebuildSpatialGrid()
{
	TRACE_CPUPROFILER_EVENT_SCOPE(BoidManager::RebuildSpatialGrid);
	
	SpatialGrid.SetCellSize(SpatialCellSize);
	SpatialGrid.Reset();
	
	int32 BoidCount = BoidData.Positions.Num();
	
	for (int32 Index = 0; Index < BoidCount; ++Index)
	{
		SpatialGrid.Insert(Index, BoidData.Positions[Index]);
	}
}

void ABoidManager::DrawSpatialGrid() const
{
#if ENABLE_DRAW_DEBUG
	if (bHideSpatialGrid) return;
	
	UWorld* World = GetWorld();
	
	const FVector CellExtent(SpatialGrid.GetCellSize() * 0.5f);
	
	for (const auto& CellData : SpatialGrid.GetGridCells())
	{
		const FIntVector& CellLocalPosition = CellData.Key;
		
		const FVector CellWorldPosition = SpatialGrid.CellToWorld(CellLocalPosition);
		
		DrawDebugBox(
			World,
			CellWorldPosition,
			CellExtent,
			FColor::Cyan,
			false,
			-1.0f,
			0,
			3.0f
			);
	}
#endif
	
}

void ABoidManager::TestSpatialQuery()
{
	if (BoidData.Num() == 0) return;
	
	const float Radius = 500.0f;
	const FVector Position = BoidData.Positions[0];
	TArray<int32> BoidsFound;
	
	SpatialGrid.Query(Position, Radius, BoidsFound);
	
	const int32 NumNeighbors = BoidsFound.Num();
	
	UE_LOG(
		LogTemp, 
		Warning, 
		TEXT("Neighbors found! %d"), 
		NumNeighbors
		);
	
	UWorld* World = GetWorld();
	const FVector TestBoidPosition = BoidData.Positions[0];
	const float BoidRadius = 100.0f;
	
	DrawDebugSphere(
		World,
		TestBoidPosition,
		BoidRadius,
		16,
		FColor::Green,
		false,
		-1,
		0,
		4.0f
		);
	
	for (const auto& Index : BoidsFound)
	{
		if (Index == 0) return;
		
		const FVector OtherBoidPosition = BoidData.Positions[Index];
		
		DrawDebugSphere(
		World,
		OtherBoidPosition,
		BoidRadius,
		16,
		FColor::Red,
		false,
		-1,
		0,
		4.0f
		);
		
	}
}

