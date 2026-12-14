---
name: unreal-architecture
description: Use when designing or reviewing Unreal Engine gameplay systems, choosing state ownership across Actors, components, assets or subsystems, or changing replication, Blueprint extension points or plugin boundaries.
---

# Unreal architecture

Prefer the existing owner when identity, authority, visibility and lifetime fit. Check in the project at hand when the owner you pick is actually created and destroyed. When the existing owner does not fit, pick from the options below the one that matches the need.

## What must survive what?

| Need | Starting point and limit |
| --- | --- |
| Value, shared definition, running operation | Keep simple data by value. Share authored definitions where useful. Isolate mutable progress per run. Justify a separate UObject by its identity or engine integration and identify what retains it. |
| World entity or capability | An independent world identity suggests an Actor. Consider a component for a capability with separate lifecycle or reuse. A method on the actor often suffices. |
| Respawn or possession change | Separate match rules (GameMode), shared match facts (GameState), player facts across pawns (PlayerState), control (Controller) and embodiment (Pawn). Verify which instances actually persist. |
| Shared service | Use a subsystem for a service genuinely shared at that scope. Match the scope to what is shared: a registry for one world, preferences for one local player, or a game-instance service that outlives worlds. Check two players or worlds. Keep the state of one view (a widget, a screen) in that view, not in the shared service. |

## Check the relevant boundary

- **Execution.** Keep transitions and cleanup with the operation owner. For Blueprint hooks, define what can change and whether completion may be synchronous. Subscribe to completion before calling the hook, and after the call returns check again whether that run is still active. Test immediate finish and delayed abort. A run releases only the handles it acquired itself, also when its owner has been replaced in the meantime.
- **Readiness.** List prerequisites. Retry the same guarded transition when each becomes available. Replace arbitrary delays with a readiness signal. Detach the old binding on replacement.
- **Presentation.** Reconcile current state by stable ID and observe changes. Cover the gap between snapshot and subscription. If callbacks can mutate the source, iterate a snapshot of IDs and revalidate after callbacks. Unbind on teardown. Handle items appearing and disappearing separately from values that change continuously, such as position. Choose update frequency by visibility and required accuracy.
- **Networking.** Separate authoritative facts, local prediction and transient effects. Reconstruct persistent results on late join without replaying effects. Test an event arriving before, after or without a matching state change.
- **Modules.** Keep gameplay usable without editor tools or a particular UI: authoring tools and presentation depend on gameplay, not the other way round. Keep reusable plugins independent of the host game.
- **Cost.** For hot paths, multiply instances by update rate. Compare allocations, retained memory, Tick and delegate work, and replicated data per recipient. Measure on the relevant workload before claiming a gain.

Example: two NPCs running one dialogue graph share the definition. Each conversation owns its cursor and cancellation. An old completion cannot advance a replacement conversation on the same NPC.
