---
name: unreal-development
description: Implement, debug or refactor Unreal Engine C++, Blueprints, subsystems, modules and gameplay. Apply engine-aware change analysis to UE behavior. Skip unrelated tools, infrastructure and routine text edits.
---

# Unreal implementation

Read local conventions and nearby implementations first. For an unfamiliar host or ambiguous target use unreal-project-discovery. For a substantial feature with manually authored content use unreal-asset-validation during design. Use unreal-test-harness for behavior changes and verification.

Carry any architectural decision into a test of the owner's invariant through a real caller.

## Trace the change

- State the user-visible outcome and the invariant. For a bug identify which values diverge, all relevant writers, consumers and invalidation paths. Check similar callers before narrowing the fix. Cover the same defect in scope and flag unrelated issues separately.
- Trace the actual engine or plugin implementation at the selected version when correctness depends on defaults, lifecycle, configuration or call order. Distinguish verified behavior from assumptions. Prefer an existing engine or project mechanism when it fits.
- Before reusing a function inspect its resets, loads, persistence, dispatched delegates and listeners. Check Blueprint descendants, bindings, class defaults, placed overrides, data assets and config when relevant. Binary string matches are leads only. Use available editor inspection or asset tools to confirm.
- Compare old and intended outcomes across relevant states such as first use, repeated events, reconnect, cancellation, map travel and destruction. Avoid inventing new fallback behavior or broadening a fix into a redesign.

## Implement within the actual boundaries

- Follow nearby style and ownership. Prefer clear native APIs. Keep comments about non-obvious constraints self-contained. Avoid unnecessary global state and test-only production APIs.
- Check the owning module, Build.cs visibility, loading phase, exported types, UHT and target guards. Keep editor dependencies out of runtime code. For module changes, verify affected targets that the project provides.
- Verify subsystem creation conditions, dependencies and teardown at the chosen scope. Expect multiple worlds in PIE. Bind and unbind at matching lifecycle points.
- For UObject references decide whether the owner retains, observes or defers loading. Verify the GC reference chain, nested containers and target engine pointer conventions. Check reentrancy and outstanding delegates, handles and timers on every exit.
- For async work identify callback thread, cancellation and stale completion after reuse. Revalidate lifetime and request identity before applying results. Keep thread-owned state separated. Avoid accidental synchronous asset loads in hot paths.
- For multiplayer check authority, ownership, late joining and dedicated server behavior. For persisted or reflected changes inspect existing saves, serialized defaults, Blueprint callers, redirects and migration needs before renaming.
- Verify the affected path with the smallest representative test and relevant group. Identify any remaining content, platform, network or packaged-build gaps. Apply the focused checks in unreal-code-review for substantial changes.
