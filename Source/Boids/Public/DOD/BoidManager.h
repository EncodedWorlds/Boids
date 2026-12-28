// Copyright ©2020 Samuel Harrison

#pragma once

#include "CoreMinimal.h"
#include "BoidSettings.h"
#include "DOD/BoidData.h"
#include "DOD/BoidSpatialGrid.h"
#include "BoidManager.generated.h"


class UInstancedStaticMeshComponent;

UCLASS()
class BOIDS_API ABoidManager : public AActor
{
	GENERATED_BODY()

public:
	ABoidManager();

protected:
	virtual void BeginPlay() override;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Boids|Rendering")
	TObjectPtr<UInstancedStaticMeshComponent> BoidISM;
	
	UPROPERTY(EditAnywhere, Category = "Boids|Simulation", meta = (ClampMin = "0.0"))
	int32 InitialCapacity = 1000;
	
	UPROPERTY(EditAnywhere, Category = "Boids|Spatial Grid", meta = (ClampMin = "1.0", UIMin = "1.0"))
	float SpatialCellSize = 500.0f;
	
	// DEBUG
	UPROPERTY(EditAnywhere, Category = "Boids|Spatial Grid")
	bool bHideSpatialGrid = true;

public:
	virtual void Tick(float DeltaTime) override;
	
	UFUNCTION(BlueprintCallable, Category = "Boids|Simulation")
	int32 AddBoid(const FVector& Position, const FVector& Velocity);
	
	UFUNCTION(BlueprintCallable, Category = "Boids|Simulation")
	void RemoveBoid(int32 Index);
	
	UFUNCTION(BlueprintCallable, Category = "Boids|Simulation")
	void ClearBoids();
	
	UFUNCTION(BlueprintCallable, Category = "Boids|Simulation")
	int32 GetBoidCount() const;
	
protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Boids|Simulation")
	FBoidSettings BoidSettings;

private:
	FBoidData BoidData;
	TArray<int32> Flockmates;
	
	void CalculateSteeringForces();
	
	TArray<FTransform> InstanceTransforms;
	
	void UpdateSimulation(float DeltaTime);
	void UpdateMovement(float DeltaTime);
	void UpdateRendering();
	
	FBoidSpatialGrid SpatialGrid;
	
	void RebuildSpatialGrid();
	
	void DrawSpatialGrid() const;
	
	void TestSpatialQuery();
};
