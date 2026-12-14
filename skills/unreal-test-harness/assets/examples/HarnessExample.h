#pragma once

#include "CoreMinimal.h"

#if WITH_DEV_AUTOMATION_TESTS && WITH_EDITOR
#include "Containers/Ticker.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/WorldSettings.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"

namespace HarnessExample
{
inline bool HasIsolatedSavedDir()
{
    FString Suffix;
    return FParse::Value(FCommandLine::Get(), TEXT("-saveddirsuffix="), Suffix)
        && Suffix == TEXT("AutomationTests");
}

// Construct on the game thread after checking save isolation.
class FStandaloneInstance
{
public:
    FStandaloneInstance()
        : Instance(NewObject<UGameInstance>(GEngine))
    {
        Instance->AddToRoot();
        Instance->InitializeStandalone();
    }

    FStandaloneInstance(const FStandaloneInstance&) = delete;
    FStandaloneInstance& operator=(const FStandaloneInstance&) = delete;

    ~FStandaloneInstance()
    {
        // Shutdown clears the context pointer. Keep the current world first.
        UWorld* Current = Instance->GetWorld();
        Instance->Shutdown();
        Current->RemoveFromRoot();
        GEngine->DestroyWorldContext(Current);
        Current->DestroyWorld(false);
        Instance->RemoveFromRoot();
    }

    UGameInstance* Get() const { return Instance; }

private:
    UGameInstance* Instance;
};

class FGameWorld
{
public:
    FGameWorld()
    {
        UGameInstance* Instance = Owner.Get();
        UWorld* Placeholder = Instance->GetWorld();
        const auto Values = UWorld::InitializationValues()
            .ShouldSimulatePhysics(false).CreateNavigation(false).CreateAISystem(false);

        // Defer InitWorld so world subsystems see their game instance during Initialize.
        World = UWorld::CreateWorld(EWorldType::Game, false, NAME_None, nullptr,
            true, ERHIFeatureLevel::Num, &Values, true);
        World->SetGameInstance(Instance);
        Instance->GetWorldContext()->SetCurrentWorld(World);
        World->InitWorld(Values);
        World->UpdateWorldComponents(true, false);
        Placeholder->DestroyWorld(false, World);
        World->GetWorldSettings()->DefaultGameMode = AGameModeBase::StaticClass();
    }

    ~FGameWorld()
    {
        if (World->HasBegunPlay())
        {
            World->BeginTearingDown();
            World->EndPlay(EEndPlayReason::Quit);
        }
        GFrameCounter = OriginalFrame;
        // Owner destroys the replacement world after EndPlay.
    }

    UWorld* Get() const { return World; }
    UGameInstance* GetInstance() const { return Owner.Get(); }

    bool BeginPlay()
    {
        const FURL URL;
        if (!World->SetGameMode(URL))
        {
            return false;
        }
        World->InitializeActorsForPlay(URL);
        World->BeginPlay();
        return World->HasBegunPlay();
    }

    // Synchronous tests only. The core ticker drives process-wide callbacks too.
    void Tick(float DeltaSeconds = 1.f / 30.f) const
    {
        World->Tick(LEVELTICK_All, DeltaSeconds);
        FTSTicker::GetCoreTicker().Tick(DeltaSeconds);
        ++GFrameCounter;
    }

private:
    FStandaloneInstance Owner;
    const uint64 OriginalFrame = GFrameCounter;
    UWorld* World = nullptr;
};

class FEditorWorld
{
public:
    FEditorWorld()
    {
        const auto Values = UWorld::InitializationValues()
            .ShouldSimulatePhysics(false).CreateNavigation(false).CreateAISystem(false);
        World = UWorld::CreateWorld(EWorldType::Editor, false, NAME_None, nullptr,
            true, ERHIFeatureLevel::Num, &Values);
    }

    FEditorWorld(const FEditorWorld&) = delete;
    FEditorWorld& operator=(const FEditorWorld&) = delete;
    ~FEditorWorld() { World->DestroyWorld(false); }
    UWorld* Get() const { return World; }

private:
    UWorld* World;
};
}
#endif
