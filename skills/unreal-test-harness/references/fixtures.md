# Scoped Unreal fixtures

Check signatures and ownership in the selected engine source and existing test helpers before adapting these patterns. Keep game-specific startup, maps, HUD, profiles and network services inside the project.

## Pick a lifetime

- A manually constructed game instance subsystem needs a UGameInstance outer. Use a real initialized collection for dependency lookup, initialization or deinitialization.
- For game instance subsystems, use an existing standalone fixture or create the required game instance with GEngine as outer, root it and call InitializeStandalone. When project casts require a derived instance, a transient test subclass can bypass external bootstrap while preserving required base Init and Shutdown calls. Check Blueprint-only defaults. Put reflected types in a UHT-compatible test module or header following local patterns.
- Before construction, fail early if the save sandbox is missing. Example for a RunTest body using the standard suffix, with Misc/CommandLine.h and Misc/Parse.h included

    FString Suffix;
    if (!FParse::Value(FCommandLine::Get(), TEXT("-saveddirsuffix="), Suffix) || Suffix.IsEmpty())
    {
        AddError(TEXT("An isolated Saved directory is required"));
        return false;
    }

- Scope slot names and files uniquely inside isolated storage. Restore CDO fields, CVars including priority, delegates, device profiles and other globals on every return via RAII. Never delete a pre-existing slot as setup. Verify isolation and cleanup in a second run.

## World and time

Prefer engine or project test-world helpers when they supply the required semantics. For a manual synchronous game fixture on the game thread follow the selected engine's LoadMap order.

1. Keep the standalone placeholder world. Create a Game world with deferred initialization. Assign the instance and set its world context's current world before InitWorld so subsystem Initialize sees the right instance. Update components. Destroy the displaced placeholder following engine ownership rules. Enable only the services needed for the case.
2. Set DefaultGameMode and prepare pre-map state before play. Call SetGameMode, InitializeActorsForPlay and BeginPlay in order. Let the engine dispatch subsystem, game mode and actor callbacks. Spawn and possess a player explicitly if needed. Use an editor world without play for editor-only hooks. Simulated PIE net mode alone cannot verify replication.
3. In a synchronous fixture without engine frame advancement, save GFrameCounter. Step World->Tick(LEVELTICK_All, dt), then the process-wide core ticker if required, then increment GFrameCounter. Use bounded fixed steps such as 1/30 s. A pending timer can activate at the end of its first frame. Test boundaries. Physics may still tick. Keep unowned UObjects alive across GC with strong references. In latent tests let the engine drive frames and use a bounded condition instead of sleeping or double ticking.
4. Unbind listeners, restore temporary world type, begin teardown and end play for a started world. Restore the frame counter if manually advanced. Keep the current world pointer before instance Shutdown. Release owned roots, destroy the world context and destroy the world exactly once, then unroot the instance. Respect any cleanup already performed by engine wrappers.

## Special cases

- Slate layout needs a real test window, Slate ticks and a working draw path. Under NullRHI check the local headless helper. Advance by observed widget time. Use a rendering run for GPU reads.
- Async load tests need an actual unloaded package. Check the asset registry or use a fresh process. Earlier tests may retain editor assets even after GC. Observe sync loads with scoped delegates and allow deferred callbacks to run.
- Scope logs to the action and restore sinks. For global overrides test rollback on early exit. Include a fixture smoke case for valid subsystem initialization, a timer firing once, and teardown followed by recreation as applicable.

## Running the examples

In a disposable UE5 C++ host, place [HarnessExample.h](../assets/examples/HarnessExample.h) and [HarnessExampleTests.cpp](../assets/examples/HarnessExampleTests.cpp) together under a loaded module's Private/Tests. Its Build.cs needs Core, CoreUObject and Engine. Build the Development Editor target, then run the HarnessExample group using the isolated project runner or the [fallback](../scripts/run_ue.py) with --map /Engine/Maps/Entry. The samples require -saveddirsuffix=AutomationTests. Adapt the guard to the host's verified storage isolation when integrating.

| Case | What to adapt |
| --- | --- |
| GameInstance | Query an initialized subsystem before the scope ends. The placeholder world has no gameplay. |
| GameWorld.Actor | Configure state and spawn the actor before BeginPlay. Assert a gameplay effect after startup. |
| GameWorld.Timer | Keep captured data alive longer than the world. Step a bounded number of frames and verify teardown between runs. |
| EditorWorld | Exercise editor-only hooks on an actor without starting gameplay or modifying the open level. |

These examples use the engine base UGameInstance. Check project subsystem startup and shutdown before adapting them to a real game. A custom subclass, default map, local player, viewport, physics or external services may require project fixtures. Keep manual ticking on the game thread in synchronous automation only.

## Scoped examples

Use the four files in assets/examples together in a disposable development editor host. The scoped tests also require AssetRegistry. Run HarnessExample.Scopes with isolated storage. These examples target UE 5.8.3. Verify the selected engine before copying code.

- CVar. A temporary tagged override requires ECVF_SetByTemp and enabled CVar history. Verify the requested value took effect and both value and priority return after scope exit. A console override may outrank the temporary value. Check subscribers and side effects.
- Log. Capture a known category and exact verbosity in a short scope. Keep unrelated warnings and errors visible. Flush before inspecting the captured count.
- Sync load. Query the registry for an unloaded object whose package is also absent. Capture only the relevant game-thread package. The sample deliberately loads it after the negative assertion as a positive control. Run in a fresh process if no suitable package remains. For a production test use a known relevant package or supported asset class.
- File. Guard the isolated Saved path before writes. Allocate a unique test file and remove that exact file on scope exit, including failed prerequisites.

## Slate and profiles

- For keyboard focus or layout tests attach TakeWidget() or a Slate widget to a test SWindow. Release the window on scope exit. Use a bounded Slate tick loop and measure widget time for animations. With NullRHI verify the local Slate drawing path and whether Slate.SkipWidgetDrawingInHeadlessMode exists. Scope any override and test actual geometry before trusting input assertions. Avoid pumping live user windows.
- For code reading device profile CVars, distinguish stored profile strings from effective console values. Duplicate the active profile into transient storage, keep it strongly referenced, prepare values before lookup caches initialize and use the project's override mechanism. Preserve any existing override or isolate the test process. Check restoration on early exit. Use an effective CVar fixture instead for code that queries the console manager.
