---
name: unreal-test-harness
description: Use for Unreal Engine gameplay, plugin or editor behavior changes, regression fixes, and writing, reviewing or running UE automation tests. Covers fixture selection, save isolation, world lifecycle and run verification.
---

# Unreal Engine automation

Inspect the relevant .uproject or plugin host, local instructions, nearby tests, test helpers, build targets and project runner first. Follow the repository's conventions. Use the smallest existing fixture that exercises the actual behavior. Keep the test and its dependencies usable by CI without this skill installed.

## Design

- For changed behavior, add or adapt focused automation coverage by default. Reproduce a bug before the fix where practical. Run the case and affected groups after the change. For review only, assess coverage without editing.
- Exercise observable behavior through real APIs in the engine. Avoid production ForTests accessors, test-only dependency injection, private access tricks and extracting UObject logic solely for a host test. Use integration evidence when a unit test cannot reach the behavior. State any coverage gap.
- Prefer a nearby <Feature>Tests.cpp guarded by WITH_DEV_AUTOMATION_TESTS and existing module or plugin test prefixes. Follow local context/filter flags. Separate setup, action and assertions. Stop on failed prerequisites before dereferencing. Expect only specific diagnostics with known counts.
- Check asset contracts, validity and relationships. Read tunable BP, DataAsset, curve, config and text values from content. Use controlled fixture values when testing mechanics.
- Start with a plain value or NewObject and a valid outer. For initialized subsystems, actors, timers, editor hooks, Slate or async loads read [fixture recipes](references/fixtures.md). Factor repeated setup into scoped local helpers. Share across modules only where dependencies permit. Verify new helpers themselves for lifecycle, isolation and repeated use.

## C++ examples

When implementing a missing fixture, consult [HarnessExample.h](assets/examples/HarnessExample.h) and [HarnessExampleTests.cpp](assets/examples/HarnessExampleTests.cpp) together. They demonstrate a standalone game instance, a game world with explicit BeginPlay, actor startup, a one-shot timer across two world lifetimes and an editor world. Adapt only the parts the project needs. See [integration notes](references/fixtures.md#running-the-examples) for dependencies and limitations.

For temporary CVar overrides, log capture, cold-package checks and file cleanup read [scoped helpers](assets/examples/ScopedExamples.h) and [their tests](assets/examples/ScopedExamplesTests.cpp). See [scope limitations](references/fixtures.md#scoped-examples) for dependencies and version checks.

## Build and run

1. Resolve EngineAssociation from the selected .uproject. Check project overrides, registered builds and D:\Games\UE_<version> on Windows. Verify tools against that engine. For a plugin use its actual host. Never silently upgrade a project.
2. Check running editors by project path before building or running. Avoid DLL, Live Coding and shared save collisions. Leave user sessions intact. For changed C++ build the actual Editor target from Target.cs using local tooling. Typical Windows arguments to Engine/Build/BatchFiles/Build.bat are <EditorTarget> Win64 Development -Project="<absolute.uproject>" -WaitMutex -NoHotReloadFromIDE when this project's editor is closed.
3. Prefer the project runner. Confirm save isolation before starting tests with side effects. Require a nonempty -saveddirsuffix=AutomationTests or equivalent verified sandbox before creating a game instance, world or writing settings, slots or files. Guard in the test before any fixture construction. Check custom save backends and disable external writes separately. Never clean real user data.
4. Without a local runner, use the bundled Windows UE5 fallback below. Resolve paths relative to this skill. Use Python 3.9+ (uv run --no-project --script also works). Inspect the dry run, then remove --dry-run. Pass --engine for custom roots and --map for a verified minimal map, otherwise project defaults load. Only run with safe project startup. Use --render for tests requiring RHI. Headless runs exclude NonNullRHI coverage.

    python scripts/run_ue.py "D:\Project\Game.uproject" "Game.Feature+Plugin.Area" --dry-run

5. Report filter, discovered, passed, failed names, missing or skipped coverage and log path. Check the requested cases actually ran. Empty matches, partial runs, crashes and nonzero exits cannot prove success. Inspect raw logs when engine formats differ. Distinguish compile failures, test failures and unrun tests.
