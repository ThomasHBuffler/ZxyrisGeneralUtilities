// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "ZxyrisMathLibrary.generated.h"

/**
 * Math utility functions for Blueprint
 */
UCLASS(meta=(BlueprintThreadSafe), MinimalAPI)
class UZxyrisMathLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_UCLASS_BODY()

	//////////////////////////////////////////////////////////////////////////
	// Roll Value Functions (Wrap around min/max bounds)
	//////////////////////////////////////////////////////////////////////////

	/**
	 * Wraps an integer value between Min and Max (inclusive).
	 * If Value exceeds Max, wraps to Min. If Value is less than Min, wraps to Max.
	 *
	 * @param Value		The value to wrap
	 * @param Min		The minimum bound (inclusive)
	 * @param Max		The maximum bound (inclusive)
	 * @return			The wrapped value
	 */
	UFUNCTION(BlueprintPure, Category="Zyxris|Math", meta=(DisplayName="Roll Value (Integer)", CompactNodeTitle="ROLL", BlueprintThreadSafe))
	static int32 RollValueInt(int32 Value, int32 Min, int32 Max);

	/**
	 * Wraps a float value between Min and Max (inclusive).
	 * If Value exceeds Max, wraps to Min. If Value is less than Min, wraps to Max.
	 *
	 * @param Value		The value to wrap
	 * @param Min		The minimum bound (inclusive)
	 * @param Max		The maximum bound (inclusive)
	 * @return			The wrapped value
	 */
	UFUNCTION(BlueprintPure, Category="Zyxris|Math", meta=(DisplayName="Roll Value (Float)", CompactNodeTitle="ROLL", BlueprintThreadSafe))
	static float RollValueFloat(float Value, float Min, float Max);

	//////////////////////////////////////////////////////////////////////////
	// Quantization Functions (Snap to multiples)
	//////////////////////////////////////////////////////////////////////////

	/**
	 * Rounds a value to the nearest multiple of Quantum.
	 * Example: RoundTo(157, 100) = 200, RoundTo(142, 100) = 100
	 *
	 * @param Value		The value to round
	 * @param Quantum	The multiple to round to (e.g., 100)
	 * @return			The rounded value
	 */
	UFUNCTION(BlueprintPure, Category="Zyxris|Math|Quantization", meta=(DisplayName="Round To", CompactNodeTitle="ROUND TO", BlueprintThreadSafe))
	static float RoundTo(float Value, float Quantum = 1.0f);

	/**
	 * Rounds a value up to the nearest multiple of Quantum.
	 * Example: CeilTo(142, 100) = 200, CeilTo(200, 100) = 200
	 *
	 * @param Value		The value to round up
	 * @param Quantum	The multiple to round to (e.g., 100)
	 * @return			The rounded up value
	 */
	UFUNCTION(BlueprintPure, Category="Zyxris|Math|Quantization", meta=(DisplayName="Ceil To", CompactNodeTitle="CEIL TO", BlueprintThreadSafe))
	static float CeilTo(float Value, float Quantum = 1.0f);

	/**
	 * Rounds a value down to the nearest multiple of Quantum.
	 * Example: FloorTo(157, 100) = 100, FloorTo(100, 100) = 100
	 *
	 * @param Value		The value to round down
	 * @param Quantum	The multiple to round to (e.g., 100)
	 * @return			The rounded down value
	 */
	UFUNCTION(BlueprintPure, Category="Zyxris|Math|Quantization", meta=(DisplayName="Floor To", CompactNodeTitle="FLOOR TO", BlueprintThreadSafe))
	static float FloorTo(float Value, float Quantum = 1.0f);

	/**
	 * Truncates a value to the nearest multiple of Quantum towards zero.
	 * Example: TruncateTo(157, 100) = 100, TruncateTo(-157, 100) = -100
	 *
	 * @param Value		The value to truncate
	 * @param Quantum	The multiple to truncate to (e.g., 100)
	 * @return			The truncated value
	 */
	UFUNCTION(BlueprintPure, Category="Zyxris|Math|Quantization", meta=(DisplayName="Truncate To", CompactNodeTitle="TRUNC TO", BlueprintThreadSafe))
	static float TruncateTo(float Value, float Quantum = 1.0f);

	/**
	 * Rounds an integer value to the nearest multiple of Quantum.
	 * Example: RoundTo(157, 100) = 200, RoundTo(142, 100) = 100
	 *
	 * @param Value		The value to round
	 * @param Quantum	The multiple to round to (e.g., 100)
	 * @return			The rounded value
	 */
	UFUNCTION(BlueprintPure, Category="Zyxris|Math|Quantization", meta=(DisplayName="Round To (Integer)", CompactNodeTitle="ROUND TO", BlueprintThreadSafe))
	static int32 RoundToInt(int32 Value, int32 Quantum = 1);

	/**
	 * Rounds an integer value up to the nearest multiple of Quantum.
	 * Example: CeilTo(142, 100) = 200, CeilTo(200, 100) = 200
	 *
	 * @param Value		The value to round up
	 * @param Quantum	The multiple to round to (e.g., 100)
	 * @return			The rounded up value
	 */
	UFUNCTION(BlueprintPure, Category="Zyxris|Math|Quantization", meta=(DisplayName="Ceil To (Integer)", CompactNodeTitle="CEIL TO", BlueprintThreadSafe))
	static int32 CeilToInt(int32 Value, int32 Quantum = 1);

	/**
	 * Rounds an integer value down to the nearest multiple of Quantum.
	 * Example: FloorTo(157, 100) = 100, FloorTo(100, 100) = 100
	 *
	 * @param Value		The value to round down
	 * @param Quantum	The multiple to round to (e.g., 100)
	 * @return			The rounded down value
	 */
	UFUNCTION(BlueprintPure, Category="Zyxris|Math|Quantization", meta=(DisplayName="Floor To (Integer)", CompactNodeTitle="FLOOR TO", BlueprintThreadSafe))
	static int32 FloorToInt(int32 Value, int32 Quantum = 1);

	//////////////////////////////////////////////////////////////////////////
	// Angle Interpolation
	//////////////////////////////////////////////////////////////////////////

	/**
	 * Interpolate float angle from Current to Target with a constant rate of change (InterpSpeed).
	 * Takes the shortest path and handles wrapping around 360 degrees.
	 *
	 * @param Current		Current angle in degrees
	 * @param Target		Target angle in degrees
	 * @param DeltaTime		Time since last tick
	 * @param InterpSpeed	Interpolation speed (degrees per second)
	 * @return				New interpolated angle
	 */
	UFUNCTION(BlueprintPure, Category="Zyxris|Math|Interpolation", meta=(DisplayName="Interp Angle (Constant)", CompactNodeTitle="INTERP ANGLE", BlueprintThreadSafe))
	static float RInterpAngle(float Current, float Target, float DeltaTime, float InterpSpeed);

	//////////////////////////////////////////////////////////////////////////
	// Network Quantized Vector Conversions
	//////////////////////////////////////////////////////////////////////////

	/**
	 * Convert a regular FVector to FVector_NetQuantize (1 decimal place precision).
	 * Useful for network replication with moderate precision requirements.
	 *
	 * @param Vector	The vector to convert
	 * @return			The quantized vector
	 */
	UFUNCTION(BlueprintPure, Category="Zyxris|Math|Network", meta=(DisplayName="To Net Quantize", CompactNodeTitle="TO NETQ", BlueprintThreadSafe))
	static FVector_NetQuantize VectorToNetQuantize(const FVector& Vector);

	/**
	 * Convert a regular FVector to FVector_NetQuantize10 (1 decimal place, scale 10).
	 * Useful for network replication with moderate precision requirements.
	 *
	 * @param Vector	The vector to convert
	 * @return			The quantized vector
	 */
	UFUNCTION(BlueprintPure, Category="Zyxris|Math|Network", meta=(DisplayName="To Net Quantize 10", CompactNodeTitle="TO NETQ10", BlueprintThreadSafe))
	static FVector_NetQuantize10 VectorToNetQuantize10(const FVector& Vector);

	/**
	 * Convert a regular FVector to FVector_NetQuantize100 (2 decimal places, scale 100).
	 * Useful for network replication with higher precision requirements.
	 *
	 * @param Vector	The vector to convert
	 * @return			The quantized vector
	 */
	UFUNCTION(BlueprintPure, Category="Zyxris|Math|Network", meta=(DisplayName="To Net Quantize 100", CompactNodeTitle="TO NETQ100", BlueprintThreadSafe))
	static FVector_NetQuantize100 VectorToNetQuantize100(const FVector& Vector);

	/**
	 * Convert a regular FVector to FVector_NetQuantizeNormal (for normalized direction vectors).
	 * Useful for network replication of unit vectors and directions.
	 *
	 * @param Vector	The vector to convert (should be normalized)
	 * @return			The quantized normal vector
	 */
	UFUNCTION(BlueprintPure, Category="Zyxris|Math|Network", meta=(DisplayName="To Net Quantize Normal", CompactNodeTitle="TO NETQN", BlueprintThreadSafe))
	static FVector_NetQuantizeNormal VectorToNetQuantizeNormal(const FVector& Vector);

	/**
	 * Convert FVector_NetQuantize back to a regular FVector.
	 *
	 * @param Vector	The quantized vector to convert
	 * @return			The regular vector
	 */
	UFUNCTION(BlueprintPure, Category="Zyxris|Math|Network", meta=(DisplayName="From Net Quantize", CompactNodeTitle="FROM NETQ", BlueprintThreadSafe))
	static FVector NetQuantizeToVector(const FVector_NetQuantize& Vector);

	/**
	 * Convert FVector_NetQuantize10 back to a regular FVector.
	 *
	 * @param Vector	The quantized vector to convert
	 * @return			The regular vector
	 */
	UFUNCTION(BlueprintPure, Category="Zyxris|Math|Network", meta=(DisplayName="From Net Quantize 10", CompactNodeTitle="FROM NETQ10", BlueprintThreadSafe))
	static FVector NetQuantize10ToVector(const FVector_NetQuantize10& Vector);

	/**
	 * Convert FVector_NetQuantize100 back to a regular FVector.
	 *
	 * @param Vector	The quantized vector to convert
	 * @return			The regular vector
	 */
	UFUNCTION(BlueprintPure, Category="Zyxris|Math|Network", meta=(DisplayName="From Net Quantize 100", CompactNodeTitle="FROM NETQ100", BlueprintThreadSafe))
	static FVector NetQuantize100ToVector(const FVector_NetQuantize100& Vector);

	/**
	 * Convert FVector_NetQuantizeNormal back to a regular FVector.
	 *
	 * @param Vector	The quantized normal vector to convert
	 * @return			The regular vector
	 */
	UFUNCTION(BlueprintPure, Category="Zyxris|Math|Network", meta=(DisplayName="From Net Quantize Normal", CompactNodeTitle="FROM NETQN", BlueprintThreadSafe))
	static FVector NetQuantizeNormalToVector(const FVector_NetQuantizeNormal& Vector);
};