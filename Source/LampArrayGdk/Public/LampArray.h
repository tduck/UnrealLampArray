// Copyright (c) Microsoft Corporation.  All rights reserved.

#pragma once

#if !defined(__cplusplus)
#error C++11 required
#endif

extern "C" {

#include <stdint.h>
#include <unknwn.h>

enum class LampPurposes : uint32_t
{
    Undefined       = 0x00,
    Control         = 0x01,
    Accent          = 0x02,
    Branding        = 0x04,
    Status          = 0x08,
    Illumination    = 0x10,
    Presentation    = 0x20,
};

DEFINE_ENUM_FLAG_OPERATORS(LampPurposes);

enum class LampArrayKind : uint32_t
{
    Undefined       = 0,
    Keyboard        = 1,
    Mouse           = 2,
    GameController  = 3,
    Peripheral      = 4,
    Scene           = 5,
    Notification    = 6,
    Chassis         = 7,
    Wearable        = 8,
    Furniture       = 9,
    Art             = 10
};

typedef interface ILampArray ILampArray;
typedef interface ILampInfo ILampInfo;

typedef uint64_t LampArrayCallbackToken;

static constexpr uint64_t LAMPARRAY_INVALID_CALLBACK_TOKEN_VALUE = 0x0000000000000000ULL;

// Called when a LampArray compatible device is attached or detached from the system.
typedef void (CALLBACK * LampArrayCallback)(
    _In_opt_ void * context,
    bool isAttached,
    _In_ ILampArray * lampArray);

struct LampArrayColor
{
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;
};

struct LampArrayPosition
{
    float xInMeters;
    float yInMeters;
    float zInMeters;
};

#undef INTERFACE
#define INTERFACE ILampInfo
DECLARE_INTERFACE_IID_(INTERFACE, IUnknown, "AE82EDD1-6B75-43CF-9BEA-F600A49A320C")
{
    _Must_inspect_result_
    IFACEMETHOD(QueryInterface)(THIS_
        _In_ REFIID riid,
        _COM_Outptr_ void ** ppvObj) PURE;

    IFACEMETHOD_(ULONG, AddRef)(THIS) PURE;

    IFACEMETHOD_(ULONG, Release)(THIS) PURE;

    IFACEMETHOD_(uint32_t, GetIndex)(THIS) PURE;

    IFACEMETHOD_(LampPurposes, GetPurposes)(THIS) PURE;

    // Zero-point is uppermost, top, left corner of the logical bounding box that fully encloses the device.
    IFACEMETHOD_(void, GetPosition)(THIS_
        _Out_ LampArrayPosition * position) PURE;

    IFACEMETHOD_(uint32_t, GetRedLevelCount)(THIS) PURE;

    IFACEMETHOD_(uint32_t, GetGreenLevelCount)(THIS) PURE;

    IFACEMETHOD_(uint32_t, GetBlueLevelCount)(THIS) PURE;

    IFACEMETHOD_(uint32_t, GetGainLevelCount)(THIS) PURE;

    // Returns false if the Lamp has a programmable (dynamic) color capability.
    IFACEMETHOD_(bool, GetFixedColor)(THIS_
        _Out_ LampArrayColor * fixedColor) PURE;

    IFACEMETHOD_(LampArrayColor, GetNearestSupportedColor)(THIS_
        LampArrayColor desiredColor) PURE;

    IFACEMETHOD_(uint64_t, GetUpdateLatencyInMicroseconds)(THIS) PURE;

    // Returns 0 if this Lamp does not correspond to a keyboard scancode.
    IFACEMETHOD_(uint32_t, GetScanCode)(THIS) PURE;
};

#undef INTERFACE
#define INTERFACE ILampArray
DECLARE_INTERFACE_IID_(INTERFACE, IUnknown, "45577878-466D-40ED-AB72-C448C70E1252")
{
    _Must_inspect_result_
    IFACEMETHOD(QueryInterface)(THIS_
        _In_ REFIID riid,
        _COM_Outptr_ void ** ppvObj) PURE;

    IFACEMETHOD_(ULONG, AddRef)(THIS) PURE;

    IFACEMETHOD_(ULONG, Release)(THIS) PURE;

    // Unique identifier for each LampArray object.
    IFACEMETHOD_(void, GetDeviceId)(THIS_
        _Out_ APP_LOCAL_DEVICE_ID * deviceId) PURE;

    IFACEMETHOD_(uint16_t, GetVendorId)(THIS) PURE;

    IFACEMETHOD_(uint16_t, GetProductId)(THIS) PURE;

    IFACEMETHOD_(uint16_t, GetHardwareVersion)(THIS) PURE;

    IFACEMETHOD_(LampArrayKind, GetLampArrayKind)(THIS) PURE;

    IFACEMETHOD_(uint32_t, GetLampCount)(THIS) PURE;

    IFACEMETHOD_(uint64_t, GetMinUpdateIntervalInMicroseconds)(THIS) PURE;

    // Zero-point is upmost, top, left corner of the logical bounding box that fully encloses the device.
    IFACEMETHOD_(void, GetBoundingBox)(THIS_
        _Out_ LampArrayPosition * boundingBox) PURE;

    IFACEMETHOD_(bool, GetIsEnabled)(THIS) PURE;

    IFACEMETHOD_(void, SetIsEnabled)(THIS_
        bool isEnabled) PURE;

    // Scaled between 0 and 1. Values outside this range will be clamped.
    IFACEMETHOD_(double, GetBrightnessLevel)(THIS) PURE;

    IFACEMETHOD_(void, SetBrightnessLevel)(THIS_
        double brightnessLevel) PURE;
    
    IFACEMETHOD_(bool, SupportsScanCodes)(THIS) PURE;

    _Must_inspect_result_
    IFACEMETHOD(GetLampInfo)(THIS_
        uint32_t lampIndex,
        _COM_Outptr_ ILampInfo ** lampInfo) PURE;

    IFACEMETHOD_(uint32_t, GetIndicesCountForPurposes)(THIS_
        LampPurposes lampPurposes) PURE;

    IFACEMETHOD_(void, GetIndicesForPurposes)(THIS_
        LampPurposes lampPurposes,
        uint32_t lampIndicesCount,
        _Out_writes_(lampIndicesCount) uint32_t * lampIndices) PURE;

    IFACEMETHOD_(void, SetColor)(THIS_
        LampArrayColor desiredColor) PURE;

    IFACEMETHOD_(void, SetColorsForIndices)(THIS_
        uint32_t lampIndicesCount,
        _In_reads_(lampIndicesCount) const uint32_t * lampIndices,
        _In_reads_(lampIndicesCount) const LampArrayColor * desiredColors) PURE;

    IFACEMETHOD_(void, SetColorsForScanCodes)(THIS_
        uint32_t scanCodesCount,
        _In_reads_(scanCodesCount) const uint32_t * scanCodes,
        _In_reads_(scanCodesCount) const LampArrayColor * desiredColors) PURE;
};

#undef INTERFACE

STDAPI RegisterLampArrayCallback(
    _In_ LampArrayCallback lampArrayCallback,
    _In_opt_ void * context,
    _Out_ _Result_zeroonfailure_ LampArrayCallbackToken * callbackToken);

STDAPI_(bool) UnregisterLampArrayCallback(
    LampArrayCallbackToken callbackToken,
    uint64_t timeoutInMicroseconds);

STDAPI TrySetLampArrayWorkerThreadAffinityMask(
    uint64_t threadAffinityMask);

}       // extern "C"
