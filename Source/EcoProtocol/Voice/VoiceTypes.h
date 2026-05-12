// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "VoiceTypes.generated.h"

UENUM(BlueprintType)
enum class EVoiceVolumeState : uint8
{
	Silent UMETA(DisplayName = "Silent"),
	NormalSpeech UMETA(DisplayName = "Normal Speech"),
	Loud UMETA(DisplayName = "Loud"),
	Clipped UMETA(DisplayName = "Clipped")
};

UENUM(BlueprintType)
enum class EVoiceKeywordMatchMode : uint8
{
	Contains UMETA(DisplayName = "Contains"),
	Exact UMETA(DisplayName = "Exact")
};

USTRUCT(BlueprintType)
struct FVoiceInputDeviceInfo
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Voice")
	FString DeviceName;

	UPROPERTY(BlueprintReadOnly, Category = "Voice")
	FString DeviceId;

	UPROPERTY(BlueprintReadOnly, Category = "Voice")
	int32 InputChannels = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Voice")
	int32 PreferredSampleRate = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Voice")
	bool bSupportsHardwareAEC = false;
};

USTRUCT(BlueprintType)
struct FVoiceCalibrationSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Voice", meta = (ClampMin = "-120.0", ClampMax = "0.0"))
	float NoiseFloorDb = -60.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Voice", meta = (ClampMin = "1.0", ClampMax = "60.0"))
	float SpeechThresholdOffsetDb = 12.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Voice", meta = (ClampMin = "1.0", ClampMax = "80.0"))
	float LoudThresholdOffsetDb = 28.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Voice", meta = (ClampMin = "0.1", ClampMax = "1.0"))
	float ClippingPeak = 0.98f;
};

USTRUCT(BlueprintType)
struct FVoiceInputSnapshot
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Voice")
	bool bIsCapturing = false;

	UPROPERTY(BlueprintReadOnly, Category = "Voice")
	bool bIsCalibrating = false;

	UPROPERTY(BlueprintReadOnly, Category = "Voice")
	bool bHadCaptureOverflow = false;

	UPROPERTY(BlueprintReadOnly, Category = "Voice")
	FString ActiveDeviceName;

	UPROPERTY(BlueprintReadOnly, Category = "Voice")
	int32 SampleRate = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Voice")
	int32 NumChannels = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Voice")
	float Rms = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Voice")
	float Peak = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Voice")
	float VolumeDb = -120.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Voice")
	float NoiseFloorDb = -60.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Voice")
	float NormalizedLoudness = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Voice")
	EVoiceVolumeState VolumeState = EVoiceVolumeState::Silent;

	UPROPERTY(BlueprintReadOnly, Category = "Voice")
	FString LastTranscript;

	UPROPERTY(BlueprintReadOnly, Category = "Voice")
	FString LastError;
};

USTRUCT(BlueprintType)
struct FVoiceKeywordMatch
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Voice")
	FName KeywordId = NAME_None;

	UPROPERTY(BlueprintReadOnly, Category = "Voice")
	FString MatchedText;

	UPROPERTY(BlueprintReadOnly, Category = "Voice")
	FName EventTag = NAME_None;

	UPROPERTY(BlueprintReadOnly, Category = "Voice")
	FString Transcript;
};

USTRUCT(BlueprintType)
struct FVoiceCommandMatch
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Voice")
	FName CommandId = NAME_None;

	UPROPERTY(BlueprintReadOnly, Category = "Voice")
	FString MatchedPhrase;

	UPROPERTY(BlueprintReadOnly, Category = "Voice")
	FName EventTag = NAME_None;

	UPROPERTY(BlueprintReadOnly, Category = "Voice")
	FString Transcript;
};
