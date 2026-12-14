#include "HarnessExample.h"

#if WITH_DEV_AUTOMATION_TESTS && WITH_EDITOR
#include "GameFramework/Actor.h"
#include "Misc/AutomationTest.h"
#include "TimerManager.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FExampleStandaloneTest, "HarnessExample.GameInstance",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FExampleStandaloneTest::RunTest(const FString& Parameters)
{
    UTEST_TRUE(TEXT("Run with -saveddirsuffix=AutomationTests"), HarnessExample::HasIsolatedSavedDir());
    const int32 Before = GEngine->GetWorldContexts().Num();
    {
        HarnessExample::FStandaloneInstance Fixture;
        UGameInstance* Instance = Fixture.Get();
        UTEST_NOT_NULL(TEXT("Standalone context"), Instance->GetWorldContext());
        UTEST_NOT_NULL(TEXT("Placeholder world"), Instance->GetWorld());
        TestTrue(TEXT("Context points to the same world"),
            Instance->GetWorldContext()->World() == Instance->GetWorld());
        // Check a project subsystem here with Instance->GetSubsystem<UMySubsystem>().
    }
    TestEqual(TEXT("Context released"), GEngine->GetWorldContexts().Num(), Before);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FExampleActorTest, "HarnessExample.GameWorld.Actor",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FExampleActorTest::RunTest(const FString& Parameters)
{
    UTEST_TRUE(TEXT("Run with -saveddirsuffix=AutomationTests"), HarnessExample::HasIsolatedSavedDir());
    HarnessExample::FGameWorld Fixture;
    UWorld* World = Fixture.Get();
    TestTrue(TEXT("Instance bound before play"), World->GetGameInstance() == Fixture.GetInstance());
    AActor* Actor = World->SpawnActor<AActor>();
    UTEST_NOT_NULL(TEXT("Spawned actor"), Actor);
    TestFalse(TEXT("Waiting for play"), Actor->HasActorBegunPlay());

    UTEST_TRUE(TEXT("World started"), Fixture.BeginPlay());
    TestTrue(TEXT("Actor received BeginPlay"), Actor->HasActorBegunPlay());
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FExampleTimerTest, "HarnessExample.GameWorld.Timer",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FExampleTimerTest::RunTest(const FString& Parameters)
{
    UTEST_TRUE(TEXT("Run with -saveddirsuffix=AutomationTests"), HarnessExample::HasIsolatedSavedDir());
    const uint64 Before = GFrameCounter;
    for (int32 Run = 0; Run < 2; ++Run)
    {
        int32 Calls = 0;
        HarnessExample::FGameWorld Fixture;
        UTEST_TRUE(TEXT("World started"), Fixture.BeginPlay());
        FTimerHandle Handle;
        Fixture.Get()->GetTimerManager().SetTimer(Handle,
            FTimerDelegate::CreateLambda([&Calls]() { ++Calls; }), 0.1f, false);

        Fixture.Tick(); // A pending timer may only become active at frame end.
        TestEqual(TEXT("Not due yet"), Calls, 0);
        for (int32 Frame = 0; Frame < 10; ++Frame)
        {
            Fixture.Tick();
        }
        TestEqual(TEXT("One-shot timer fired once"), Calls, 1);
    }
    TestTrue(TEXT("Frame counter restored"), GFrameCounter == Before);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FExampleEditorTest, "HarnessExample.EditorWorld",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FExampleEditorTest::RunTest(const FString& Parameters)
{
    UTEST_TRUE(TEXT("Run with -saveddirsuffix=AutomationTests"), HarnessExample::HasIsolatedSavedDir());
    HarnessExample::FEditorWorld Fixture;
    AActor* Actor = Fixture.Get()->SpawnActor<AActor>();
    UTEST_NOT_NULL(TEXT("Editor actor"), Actor);
    TestFalse(TEXT("Editor world"), Actor->GetWorld()->IsGameWorld());
    TestFalse(TEXT("No BeginPlay"), Actor->HasActorBegunPlay());
    return true;
}
#endif
