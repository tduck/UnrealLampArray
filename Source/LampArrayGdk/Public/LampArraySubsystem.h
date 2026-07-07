// Copyright (c) Microsoft Corporation.  All rights reserved.

#pragma once

#include "Windows/AllowWindowsPlatformTypes.h"
#include "Windows/COMPointer.h"
#include "Windows/WindowsCriticalSection.h"

#include "Math/Color.h"

#include "stdint.h"
#include "LampArray.h"

#include "LampArraySubsystem.generated.h"

// This should be kept in sync with LampArrayKind in LampArray.h
UENUM(BlueprintType)
enum ULampArrayKind
{
    Undefined = 0 		UMETA(DisplayName = "Undefined"),
    Keyboard = 1        UMETA(DisplayName = "Keyboard"),
    Mouse = 2           UMETA(DisplayName = "Mouse"),
    GameController = 3  UMETA(DisplayName = "Game Controller"),
    Peripheral = 4      UMETA(DisplayName = "Peripheral"),
    Scene = 5           UMETA(DisplayName = "Scene"),
    Notification = 6    UMETA(DisplayName = "Notification"),
    Chassis = 7         UMETA(DisplayName = "Chassis"),
    Wearable = 8        UMETA(DisplayName = "Wearable"),
    Furniture = 9       UMETA(DisplayName = "Furniture"),
    Art = 10            UMETA(DisplayName = "Art"),
    Headset = 11        UMETA(DisplayName = "Headset")
};

UCLASS(DisplayName = "LampArraySubsystem")
class ULampArraySubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    ULampArraySubsystem();

    // Begin USubsystem
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;
    virtual void Deinitialize() override;
    // End USubsystem

    bool SetAffinityMask(uint64_t affinityMask) noexcept;

    bool IsLampArraySupported() noexcept;

    UFUNCTION(BlueprintCallable, Category = LampArraySubsystem)
    void SetColorForAll(FColor color) noexcept;

    UFUNCTION(BlueprintCallable, Category = LampArraySubsystem)
    void SetColorForKind(FColor color, ULampArrayKind LampArrayKind) noexcept;

    UFUNCTION(BlueprintCallable, Category = LampArraySubsystem)
    void SetColorsForScanCodes(TArray<FColor> colors, TArray<int32> scanCodes) noexcept;

protected:
    ~ULampArraySubsystem();

    static void LampArrayCallback(
        _In_opt_ void* context,
        bool isAttached,
        _In_ ILampArray* lampArray);

    static LampArrayColor GetLampArrayColor(FColor color) noexcept;

    LampArrayCallbackToken m_callbackToken = LAMPARRAY_INVALID_CALLBACK_TOKEN_VALUE;

    decltype(&::RegisterLampArrayCallback) m_registerCallbackFunc = nullptr;
    decltype(&::UnregisterLampArrayCallback) m_unregisterCallbackFunc = nullptr;
    decltype(&::TrySetLampArrayWorkerThreadAffinityMask) m_threadAffinityFunc = nullptr;

    HMODULE m_hModule = nullptr;
    TArray<TComPtr<ILampArray>> m_lampArrays;
    FWindowsCriticalSection m_lampArraysLock;

    bool m_isLampArraySupported{ false };
};
