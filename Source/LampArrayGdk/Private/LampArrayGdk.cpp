// Copyright (c) Microsoft Corporation.  All rights reserved.

#include "LampArrayGdk.h"

#include <windows.h>
#include <MddBootstrap.h>

#define LOCTEXT_NAMESPACE "FLampArrayGdkModule"

void FLampArrayGdkModule::StartupModule()
{
    // This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module}

void FLampArrayGdkModule::ShutdownModule()
{
    // This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
    // we call this function before unloading the module.
}

#undef LOCTEXT_NAMESPACE
    
IMPLEMENT_MODULE(FLampArrayGdkModule, LampArrayGdk)
