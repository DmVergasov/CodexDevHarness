#include "ScopedExamples.h"

#if WITH_DEV_AUTOMATION_TESTS && WITH_EDITOR
#include "HarnessExample.h"
#include "AssetRegistry/IAssetRegistry.h"
#include "Engine/Texture2D.h"
#include "HAL/FileManager.h"
#include "Misc/AutomationTest.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Misc/ScopeExit.h"

DEFINE_LOG_CATEGORY_STATIC(LogHarnessSample, Log, All);

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FHarnessVarTest, "HarnessExample.Scopes.CVar",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FHarnessVarTest::RunTest(const FString&)
{
    TAutoConsoleVariable<int32> Value(TEXT("HarnessExample.LocalInt"), 7, TEXT("Test only"));
    IConsoleVariable* Var = Value.AsVariable();
    const auto Priority = Var->GetFlags() & ECVF_SetByMask;
    {
        HarnessExample::FScopedInt Change(*Var, 42);
        TestEqual(TEXT("Override active"), Var->GetInt(), 42);
    }
    TestEqual(TEXT("Value restored"), Var->GetInt(), 7);
    TestTrue(TEXT("Priority restored"), (Var->GetFlags() & ECVF_SetByMask) == Priority);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FHarnessLogTest, "HarnessExample.Scopes.Log",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FHarnessLogTest::RunTest(const FString&)
{
    HarnessExample::FLogProbe Probe(TEXT("LogHarnessSample"), TEXT("Item ready"));
    UE_LOG(LogHarnessSample, Log, TEXT("Loading"));
    UE_LOG(LogHarnessSample, Log, TEXT("Item ready"));
    TestEqual(TEXT("Only the requested message"), Probe.Read(), 1);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FHarnessFilesTest, "HarnessExample.Scopes.Files",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FHarnessFilesTest::RunTest(const FString&)
{
    UTEST_TRUE(TEXT("Require isolated storage"), HarnessExample::HasIsolatedSavedDir());
    const FString File = FPaths::Combine(FPaths::AutomationTransientDir(), FGuid::NewGuid().ToString() + TEXT(".txt"));
    {
        ON_SCOPE_EXIT { IFileManager::Get().Delete(*File); };
        const FString Payload = TEXT("fixture \u03A9");
        UTEST_TRUE(TEXT("Write"), FFileHelper::SaveStringToFile(Payload, *File, FFileHelper::EEncodingOptions::ForceUTF8WithoutBOM));
        FString Actual;
        UTEST_TRUE(TEXT("Read"), FFileHelper::LoadFileToString(Actual, *File));
        TestEqual(TEXT("UTF-8 round trip"), Actual, Payload);
    }
    TestFalse(TEXT("Removed only our temporary file"), FPaths::FileExists(File));
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FHarnessLoadTest, "HarnessExample.Scopes.SyncLoad",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FHarnessLoadTest::RunTest(const FString&)
{
    FARFilter Filter;
    Filter.ClassPaths.Add(UTexture2D::StaticClass()->GetClassPathName());
    Filter.PackagePaths.Add(TEXT("/Engine/EngineResources"));
    Filter.bRecursivePaths = true;
    TArray<FAssetData> Assets;
    IAssetRegistry::GetChecked().GetAssets(Filter, Assets);
    const FAssetData* Cold = Assets.FindByPredicate([](const FAssetData& Candidate)
    {
        return !Candidate.IsAssetLoaded() && !FindPackage(nullptr, *Candidate.PackageName.ToString());
    });
    UTEST_NOT_NULL(TEXT("Need an unloaded texture in a fresh process"), Cold);
    const FString Package = Cold->PackageName.ToString();
    HarnessExample::FSyncLoadProbe Probe;
    const FSoftObjectPath Path = Cold->GetSoftObjectPath();
    TestFalse(TEXT("Reading a path does not load its package"), Probe.Saw(Package));
    UTEST_NOT_NULL(TEXT("Positive control loads a real texture"), Path.TryLoad());
    TestTrue(TEXT("Observed the synchronous package load"), Probe.Saw(Package));
    return true;
}
#endif
