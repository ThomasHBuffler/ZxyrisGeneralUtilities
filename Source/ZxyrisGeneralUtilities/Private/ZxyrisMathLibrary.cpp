// Fill out your copyright notice in the Description page of Project Settings.

#include "ZxyrisMathLibrary.h"

UZxyrisMathLibrary::UZxyrisMathLibrary(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

//////////////////////////////////////////////////////////////////////////
// Roll Value Functions
//////////////////////////////////////////////////////////////////////////

int32 UZxyrisMathLibrary::RollValueInt(int32 Value, int32 Min, int32 Max)
{
	if (Min > Max)
	{
		// Swap if Min/Max are reversed
		Swap(Min, Max);
	}

	if (Min == Max)
	{
		return Min;
	}

	const int32 Range = Max - Min + 1; // +1 to make it inclusive
	
	// Normalize to 0-based range, apply modulo, then shift back
	int32 Normalized = Value - Min;
	
	// Handle negative wraparound properly
	Normalized = Normalized % Range;
	if (Normalized < 0)
	{
		Normalized += Range;
	}
	
	return Normalized + Min;
}

float UZxyrisMathLibrary::RollValueFloat(float Value, float Min, float Max)
{
	if (Min > Max)
	{
		// Swap if Min/Max are reversed
		Swap(Min, Max);
	}

	if (FMath::IsNearlyEqual(Min, Max))
	{
		return Min;
	}

	const float Range = Max - Min;
	
	// Normalize to 0-based range, apply modulo, then shift back
	float Normalized = Value - Min;
	
	// FMath::Fmod handles the wrapping
	Normalized = FMath::Fmod(Normalized, Range);
	if (Normalized < 0.0f)
	{
		Normalized += Range;
	}
	
	return Normalized + Min;
}

//////////////////////////////////////////////////////////////////////////
// Quantization Functions
//////////////////////////////////////////////////////////////////////////

float UZxyrisMathLibrary::RoundTo(float Value, float Quantum)
{
	if (FMath::IsNearlyZero(Quantum))
	{
		return Value;
	}
	return FMath::RoundToFloat(Value / Quantum) * Quantum;
}

float UZxyrisMathLibrary::CeilTo(float Value, float Quantum)
{
	if (FMath::IsNearlyZero(Quantum))
	{
		return Value;
	}
	return FMath::CeilToFloat(Value / Quantum) * Quantum;
}

float UZxyrisMathLibrary::FloorTo(float Value, float Quantum)
{
	if (FMath::IsNearlyZero(Quantum))
	{
		return Value;
	}
	return FMath::FloorToFloat(Value / Quantum) * Quantum;
}

float UZxyrisMathLibrary::TruncateTo(float Value, float Quantum)
{
	if (FMath::IsNearlyZero(Quantum))
	{
		return Value;
	}
	return FMath::TruncToFloat(Value / Quantum) * Quantum;
}

int32 UZxyrisMathLibrary::RoundToInt(int32 Value, int32 Quantum)
{
	if (Quantum == 0)
	{
		return Value;
	}
	
	// Use float division for proper rounding behavior
	return FMath::RoundToInt(static_cast<float>(Value) / static_cast<float>(Quantum)) * Quantum;
}

int32 UZxyrisMathLibrary::CeilToInt(int32 Value, int32 Quantum)
{
	if (Quantum == 0)
	{
		return Value;
	}
	
	if (Quantum < 0)
	{
		Quantum = -Quantum;
	}
	
	// Integer ceil division: (Value + Quantum - 1) / Quantum
	if (Value >= 0)
	{
		return ((Value + Quantum - 1) / Quantum) * Quantum;
	}
	else
	{
		return (Value / Quantum) * Quantum;
	}
}

int32 UZxyrisMathLibrary::FloorToInt(int32 Value, int32 Quantum)
{
	if (Quantum == 0)
	{
		return Value;
	}
	
	if (Quantum < 0)
	{
		Quantum = -Quantum;
	}
	
	// Integer floor division
	if (Value >= 0)
	{
		return (Value / Quantum) * Quantum;
	}
	else
	{
		return ((Value - Quantum + 1) / Quantum) * Quantum;
	}
}

//////////////////////////////////////////////////////////////////////////
// Angle Interpolation
//////////////////////////////////////////////////////////////////////////

float UZxyrisMathLibrary::RInterpAngle(float Current, float Target, float DeltaTime, float InterpSpeed)
{
	// Normalize angles to 0-360 range
	Current = FMath::Fmod(Current, 360.0f);
	if (Current < 0.0f)
	{
		Current += 360.0f;
	}
	
	Target = FMath::Fmod(Target, 360.0f);
	if (Target < 0.0f)
	{
		Target += 360.0f;
	}

	// Find the shortest angular distance
	float DeltaAngle = Target - Current;
	
	// Wrap around if the difference is greater than 180 degrees
	if (DeltaAngle > 180.0f)
	{
		DeltaAngle -= 360.0f;
	}
	else if (DeltaAngle < -180.0f)
	{
		DeltaAngle += 360.0f;
	}

	// Calculate the maximum step for this frame
	const float MaxStep = InterpSpeed * DeltaTime;
	
	// Clamp the delta to the max step
	if (FMath::Abs(DeltaAngle) <= MaxStep)
	{
		// Close enough, just return target
		return Target;
	}
	
	// Interpolate with constant speed
	float Result = Current + FMath::Sign(DeltaAngle) * MaxStep;
	
	// Normalize result to 0-360 range
	Result = FMath::Fmod(Result, 360.0f);
	if (Result < 0.0f)
	{
		Result += 360.0f;
	}
	
	return Result;
}

//////////////////////////////////////////////////////////////////////////
// Network Quantized Vector Conversions
//////////////////////////////////////////////////////////////////////////

FVector_NetQuantize UZxyrisMathLibrary::VectorToNetQuantize(const FVector& Vector)
{
	return FVector_NetQuantize(Vector.X, Vector.Y, Vector.Z);
}

FVector_NetQuantize10 UZxyrisMathLibrary::VectorToNetQuantize10(const FVector& Vector)
{
	return FVector_NetQuantize10(Vector.X, Vector.Y, Vector.Z);
}

FVector_NetQuantize100 UZxyrisMathLibrary::VectorToNetQuantize100(const FVector& Vector)
{
	return FVector_NetQuantize100(Vector.X, Vector.Y, Vector.Z);
}

FVector_NetQuantizeNormal UZxyrisMathLibrary::VectorToNetQuantizeNormal(const FVector& Vector)
{
	return FVector_NetQuantizeNormal(Vector.X, Vector.Y, Vector.Z);
}

FVector UZxyrisMathLibrary::NetQuantizeToVector(const FVector_NetQuantize& Vector)
{
	return FVector(Vector.X, Vector.Y, Vector.Z);
}

FVector UZxyrisMathLibrary::NetQuantize10ToVector(const FVector_NetQuantize10& Vector)
{
	return FVector(Vector.X, Vector.Y, Vector.Z);
}

FVector UZxyrisMathLibrary::NetQuantize100ToVector(const FVector_NetQuantize100& Vector)
{
	return FVector(Vector.X, Vector.Y, Vector.Z);
}

FVector UZxyrisMathLibrary::NetQuantizeNormalToVector(const FVector_NetQuantizeNormal& Vector)
{
	return FVector(Vector.X, Vector.Y, Vector.Z);
}