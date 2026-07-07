// Copyright (c) Microsoft Corporation.  All rights reserved.

#include "LampArraySubsystem.h"

ULampArraySubsystem::ULampArraySubsystem()
{

}

ULampArraySubsystem::~ULampArraySubsystem()
{
    if (m_hModule != nullptr)
    {
        FreeLibrary(m_hModule);
    }
}

void ULampArraySubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    // Investigation of plugin integration
    if (m_hModule == nullptr)
    {
        m_hModule = LoadLibrary(L"LampArray.dll");
        if (m_hModule == nullptr)
        {
            // TODO
            return;
        }

        m_registerCallbackFunc = reinterpret_cast<decltype(&::RegisterLampArrayCallback)>(
            GetProcAddress(m_hModule, "RegisterLampArrayCallback"));
        if (!m_registerCallbackFunc)
        {
            return;
        }

        m_unregisterCallbackFunc = reinterpret_cast<decltype(&::UnregisterLampArrayCallback)>(
            GetProcAddress(m_hModule, "UnregisterLampArrayCallback"));
        if (!m_unregisterCallbackFunc)
        {
            return;
        }

        m_threadAffinityFunc = reinterpret_cast<decltype(&::TrySetLampArrayWorkerThreadAffinityMask)>(
            GetProcAddress(m_hModule, "TrySetLampArrayWorkerThreadAffinityMask"));
        if (!m_threadAffinityFunc)
        {
            return;
        }
    }

    HRESULT hr = m_registerCallbackFunc(
        LampArrayCallback,
        this,
        &m_callbackToken);

    if (SUCCEEDED(hr))
    {
        m_isLampArraySupported = (m_callbackToken != LAMPARRAY_INVALID_CALLBACK_TOKEN_VALUE);
    }
}

void ULampArraySubsystem::Deinitialize()
{
    if (IsLampArraySupported())
    {
        m_unregisterCallbackFunc(m_callbackToken, 0);

        m_lampArraysLock.Lock();

        m_lampArrays.Empty();

        m_lampArraysLock.Unlock();
    }
}

bool ULampArraySubsystem::SetAffinityMask(uint64_t affinityMask) noexcept
{
    if (!IsLampArraySupported())
    {
        return false;
    }

    return (m_threadAffinityFunc(affinityMask) == S_OK);
}

bool ULampArraySubsystem::IsLampArraySupported() noexcept
{
    return m_isLampArraySupported;
}

void ULampArraySubsystem::SetColorForAll(FColor color) noexcept
{
    if (IsLampArraySupported())
    {
        m_lampArraysLock.Lock();

        LampArrayColor lampArrayColor = GetLampArrayColor(color);
        for (auto& lampArray : m_lampArrays)
        {
            lampArray->SetColor(lampArrayColor);
        }

        m_lampArraysLock.Unlock();
    }
}

void ULampArraySubsystem::SetColorForKind(FColor color, ULampArrayKind kind) noexcept
{
    if (IsLampArraySupported())
    {
        m_lampArraysLock.Lock();

        LampArrayColor lampArrayColor = GetLampArrayColor(color);
        for (auto& lampArray : m_lampArrays)
        {
            if (lampArray->GetLampArrayKind() == static_cast<LampArrayKind>(kind))
            {
                lampArray->SetColor(lampArrayColor);
            }
        }

        m_lampArraysLock.Unlock();
    }
}

void ULampArraySubsystem::SetColorsForScanCodes(TArray<FColor> colors, TArray<int32> scanCodes) noexcept
{
    if (IsLampArraySupported() && colors.Num() == scanCodes.Num())
    {
        /*
        uint32_t scanCodesParam[5] = {};
        LampArrayColor lampArrayColors[5] = {};

        for (int32 i = 0; i < 5; i++)
        {
            lampArrayColors[i] = GetLampArrayColor(colors[i]);
            scanCodesParam[i] = static_cast<uint32_t>(scanCodes[i]);
        }
        */

        m_lampArraysLock.Lock();

        for (auto& lampArray : m_lampArrays)
        {
            // lampArray->SetColorsForScanCodes(colors.Num(), &scanCodesParam, &lampArrayColors);
        }

        m_lampArraysLock.Unlock();
    }
}

void ULampArraySubsystem::LampArrayCallback(
    _In_opt_ void* context,
    bool isAttached,
    _In_ ILampArray* lampArray)
{
    ULampArraySubsystem* pThis = reinterpret_cast<ULampArraySubsystem*>(context);

    pThis->m_lampArraysLock.Lock();

    if (isAttached)
    {
        TComPtr<ILampArray> lampArrayPtr(lampArray);
        pThis->m_lampArrays.Add(lampArrayPtr);

        lampArray->SetColor(GetLampArrayColor(FColor::Red));
    }
    else
    {
        pThis->m_lampArrays.Remove(lampArray);
    }

    pThis->m_lampArraysLock.Unlock();
}

LampArrayColor ULampArraySubsystem::GetLampArrayColor(FColor color) noexcept
{
    LampArrayColor retVal{};
    uint32_t c2 = color.ToPackedRGBA();
    memcpy_s(&retVal, sizeof(LampArrayColor), &c2, sizeof(uint32_t));
    return retVal;
}
