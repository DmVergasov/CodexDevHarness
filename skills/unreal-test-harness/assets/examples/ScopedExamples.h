#pragma once
#include "CoreMinimal.h"

#if WITH_DEV_AUTOMATION_TESTS && WITH_EDITOR
#include "HAL/IConsoleManager.h"
#include "Misc/CoreDelegates.h"
#include "Misc/OutputDevice.h"
#include "Misc/OutputDeviceRedirector.h"
#include "Misc/ScopeLock.h"

namespace HarnessExample
{
// Requires editor CVar history and ECVF_SetByTemp. Check the override took effect.
class FScopedInt
{
public:
    FScopedInt(IConsoleVariable& InVariable, int32 Value)
        : Variable(InVariable), Tag(*FGuid::NewGuid().ToString())
    {
        Variable.Set(Value, ECVF_SetByTemp, Tag);
    }
    ~FScopedInt() { Variable.Unset(ECVF_SetByTemp, Tag); }
    FScopedInt(const FScopedInt&) = delete;
    FScopedInt& operator=(const FScopedInt&) = delete;
private:
    IConsoleVariable& Variable;
    FName Tag;
};

class FLogProbe final : public FOutputDevice
{
public:
    FLogProbe(FName InCategory, FString InNeedle)
        : Category(InCategory), Needle(MoveTemp(InNeedle)) { GLog->AddOutputDevice(this); }
    ~FLogProbe() override { GLog->RemoveOutputDevice(this); }
    FLogProbe(const FLogProbe&) = delete;
    FLogProbe& operator=(const FLogProbe&) = delete;
    void Serialize(const TCHAR* Line, ELogVerbosity::Type Level, const FName& Source) override
    {
        if (Source == Category && Level == ELogVerbosity::Log && FCString::Strstr(Line, *Needle))
        {
            FScopeLock Lock(&Mutex);
            ++Count;
        }
    }
    int32 Read()
    {
        GLog->Flush();
        FScopeLock Lock(&Mutex);
        return Count;
    }
private:
    FName Category;
    FString Needle;
    FCriticalSection Mutex;
    int32 Count = 0;
};

// Game-thread capture only. A warm package can hide a synchronous load.
class FSyncLoadProbe
{
public:
    FSyncLoadProbe()
    {
        Handle = FCoreDelegates::OnSyncLoadPackage.AddLambda([this](const FString& Package)
        {
            if (IsInGameThread()) { Packages.Add(Package); }
        });
    }
    ~FSyncLoadProbe() { FCoreDelegates::OnSyncLoadPackage.Remove(Handle); }
    FSyncLoadProbe(const FSyncLoadProbe&) = delete;
    FSyncLoadProbe& operator=(const FSyncLoadProbe&) = delete;
    bool Saw(const FString& Package) const { return Packages.Contains(Package); }
private:
    FDelegateHandle Handle;
    TSet<FString> Packages;
};
}
#endif

