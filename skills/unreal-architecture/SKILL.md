---
name: unreal-architecture
description: Use when designing or reviewing Unreal Engine gameplay systems, choosing state ownership across Actors, components, assets or subsystems, or changing replication, Blueprint extension points or plugin boundaries.
---

# Unreal architecture

Prefer the existing owner when identity, authority, visibility and lifetime fit. Verify creation and teardown in the target project. The choices below are alternatives.

## What must survive what?

| Need | Starting point and limit |
| --- | --- |
| Value, shared definition, running operation | Keep simple data by value. Share authored definitions where useful. Isolate mutable progress per run. Justify a separate UObject by its identity or engine integration and identify what retains it. |
| World entity or capability | An independent world identity suggests an Actor. Consider a component for a capability with separate lifecycle or reuse. A method on the actor often suffices. |
| Respawn or possession change | Separate match rules (GameMode), shared match facts (GameState), player facts across pawns (PlayerState), control (Controller) and embodiment (Pawn). Verify which instances actually persist. |
| Shared service | Use a subsystem for a service genuinely shared at that scope. Compare world registry, local player preferences and game instance across worlds. Check two players or worlds. Keep view state per view. |

## Check the relevant boundary

- **Execution.** Keep transitions and cleanup with the operation owner. For Blueprint hooks, define what can change and whether completion may be synchronous. Bind first and check the run again on return. Test immediate finish and delayed abort. Release only handles acquired by that run, even after an owner swap.
- **Readiness.** List prerequisites. Retry the same guarded transition when each becomes available. Replace arbitrary delays with a readiness signal. Detach the old binding on replacement.
- **Presentation.** Reconcile current state by stable ID and observe changes. Cover the gap between snapshot and subscription. If callbacks can mutate the source, iterate a snapshot of IDs and revalidate after callbacks. Unbind on teardown. Separate membership changes from continuous motion. Choose update frequency by visibility and required accuracy.
- **Networking.** Separate authoritative facts, local prediction and transient effects. Reconstruct persistent results on late join without replaying effects. Test an event arriving before, after or without a matching state change.
- **Modules.** Keep gameplay usable without editor tools or a particular UI. Place authoring and presentation dependencies on the consuming side. Keep reusable plugins independent of the host game.
- **Cost.** For hot paths, multiply instances by update rate. Compare allocations, retained memory, Tick and delegate work, and replicated data per recipient. Measure on the relevant workload before claiming a gain.

Example: two NPCs running one dialogue graph share the definition. Each conversation owns its cursor and cancellation. An old completion cannot advance a replacement conversation on the same NPC.
