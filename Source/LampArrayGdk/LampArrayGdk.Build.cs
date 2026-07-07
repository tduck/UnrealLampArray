// Copyright (c) Microsoft Corporation. All Rights Reserved.

using System;
using System.IO;
using UnrealBuildTool;

public class LampArrayGdk : ModuleRules
{
    public LampArrayGdk(ReadOnlyTargetRules target) : base(target)
    {
        bool LoadWinAppSDK(ReadOnlyTargetRules targetRules)
        {
            string projectDir = Path.GetFullPath(Path.Combine(ModuleDirectory, "..\\..\\..\\.."));
            string packagesDir = Path.GetFullPath(Path.Combine(projectDir, "packages"));

            // Update this if WinAppSDK package version changes.
            string winAppSdkPackagePrefix = "Microsoft.WindowsAppSDK.";
            string winAppSdkVersion = "1.4.230913002";
            string winAppSdkDir = Path.Combine(packagesDir, winAppSdkPackagePrefix + winAppSdkVersion);

            string winAppSdkLibDir = Path.Combine(winAppSdkDir, "lib\\win10-x64");

            Console.WriteLine("-------------------");
            Console.WriteLine(winAppSdkDir);
            Console.WriteLine("-------------------");

            PrivateIncludePaths.AddRange(
                new string[]
                {
                    // ... add other private include paths required here ...
                    Path.Combine(winAppSdkDir, "include")
                });

            PrivateRuntimeLibraryPaths.AddRange(
                new string[]
                {
                    // ... add other private runtime library paths required here ...
                    winAppSdkLibDir
                });

            PublicAdditionalLibraries.AddRange(
                new string[]
                {
                    // ... add other public additional library paths required here ...
                    Path.Combine(winAppSdkLibDir, "DWriteCore.lib"),
                    Path.Combine(winAppSdkLibDir, "Microsoft.WindowsAppRuntime.lib"),
                    Path.Combine(winAppSdkLibDir, "Microsoft.WindowsAppRuntime.Bootstrap.lib")
                });

            PublicDelayLoadDLLs.AddRange(
                new string[]
                {
                    "dwritecore.dll",
                    "Microsoft.WindowsAppRuntime.dll",
                    "Microsoft.WindowsAppRuntime.Bootstrap.dll"
                });

            RuntimeDependencies.Add(
                "$(TargetOutputDir)\\Microsoft.WindowsAppRuntime.Bootstrap.dll",
                "$(ProjectDir)\\packages\\Microsoft.WindowsAppSDK.1.4.230913002\\runtimes\\win10-x64\\native\\Microsoft.WindowsAppRuntime.Bootstrap.dll");

            return true;
        }

        PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicIncludePaths.AddRange(
            new string[]
            {
                // ... add public include paths required here ...
            });

        PublicSystemIncludePaths.AddRange(
            new string[]
            {
                // ... add public system include paths required here ...
            });

        PrivateIncludePaths.AddRange(
            new string[]
            {
                // ... add other private include paths required here ...
            });

        PrivateRuntimeLibraryPaths.AddRange(
            new string[]
            {
                // ... add other private runtime library paths required here ...
            });

        PublicAdditionalLibraries.AddRange(
            new string[]
            {
                // ... add other public additional library paths required here ...
            });

        PublicDependencyModuleNames.AddRange(
            new string[]
            {
                "Core",
                // ... add other public dependencies that you statically link with here ...
            });

        PrivateDependencyModuleNames.AddRange(
            new string[]
            {
                "CoreUObject",
                "Engine",
                "Slate",
                "SlateCore",
                // ... add private dependencies that you statically link with here ...
            });

        DynamicallyLoadedModuleNames.AddRange(
            new string[]
            {
                // ... add any modules that your module loads dynamically here ...
            });

        if (target.Platform == UnrealTargetPlatform.Win64)
        {
            LoadWinAppSDK(target);
        }
    }
}
