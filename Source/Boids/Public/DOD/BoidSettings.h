#pragma once

#include "CoreMinimal.h"
#include "BoidSettings.generated.h"

USTRUCT(BlueprintType)
struct FBoidSettings
{
	GENERATED_BODY()
	
	// TODO: ADD GETTERS AND Integrate into AOD FlockManager.
	
	// MOVEMENT.
	UPROPERTY(EditAnywhere, Category = "Boid|Movement", meta = (ClampMin = "0.0", UIMin = "0.0"))
	float MaxSpeed = 700.0f;
	
	UPROPERTY(EditAnywhere, Category = "Boid|Movement", meta = (ClampMin = "0.0", UIMin = "0.0"))
	float MinSpeed = 100.0f;
	
	UPROPERTY(EditAnywhere, Category = "Boid|Movement", meta = (ClampMin = "0.0", UIMin = "0.0"))
	float MaxAcceleration = 1000.0f;
	
	
	// STEERING.
	UPROPERTY(EditAnywhere, Category = "Boid|Steering", meta = (ClampMin = "0.0", UIMin = "0.0"))
	float SeparationStrength = 1.5f;
	
	UPROPERTY(EditAnywhere, Category = "Boid|Steering", meta = (ClampMin = "0.0", UIMin = "0.0"))
	float AlignmentStrength = 0.5f;
	
	UPROPERTY(EditAnywhere, Category = "Boid|Steering", meta = (ClampMin = "0.0", UIMin = "0.0"))
	float CohesionStrength = 0.5f;
	
	UPROPERTY(EditAnywhere, Category = "Boid|Steering", meta = (ClampMin = "0.0", UIMin = "0.0"))
	float AvoidanceStrength = 2.0f;
	
	
	// PERCEPTION.
	UPROPERTY(EditAnywhere, Category = "Boid|Perception", meta = (ClampMin = "-1.0", ClampMax = "1.0", UIMin = "-1.0", UIMax = "1.0"))
	float SeparationFOV = 0.0f;
	
	UPROPERTY(EditAnywhere, Category = "Boid|Perception", meta = (ClampMin = "-1.0", ClampMax = "1.0", UIMin = "-1.0", UIMax = "1.0"))
	float AlignmentFOV = 0.2f;
	
	UPROPERTY(EditAnywhere, Category = "Boid|Perception", meta = (ClampMin = "-1.0", ClampMax = "1.0", UIMin = "-1.0", UIMax = "1.0"))
	float CohesionFOV = 0.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boid|Perception", meta = (ClampMin = "0.0", UIMin = "0.0"))
	float SeparationRadius = 300.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boid|Perception", meta = (ClampMin = "0.0", UIMin = "0.0"))
	float AlignmentRadius = 300.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boid|Perception", meta = (ClampMin = "0.0", UIMin = "0.0"))
	float CohesionRadius = 300.0f;
	
	
	// AVOIDANCE.
	UPROPERTY(EditAnywhere, Category = "Boid|Avoidance", meta = (ClampMin = "0", UIMin = "0", UIMax = "1000"))
	int32 NumSensors = 100;
	
	UPROPERTY(EditAnywhere, Category = "Boid|Avoidance", meta = (ClampMin = "0", UIMin = "0"))
	float SensorLength = 600;
	
	UPROPERTY(EditAnywhere, Category = "Boid|Avoidance", meta = (ClampMin = "0", UIMin = "0"))
	float SensorSize = 30;
	
	
};
