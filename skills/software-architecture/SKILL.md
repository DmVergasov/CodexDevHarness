---
name: software-architecture
description: Use when designing or reviewing system boundaries, decomposing code, or changing shared policy, state ownership, public APIs, lifetimes or dependencies.
---

# Software architecture

Trace a real request from intent to result. Identify who can enforce the invariant and where it first breaks. Write the owner, the invariant and one counterexample into the design or plan the task already has, not into a new document. Keep advice and review-only work read-only.

## Simplify before splitting

Start with the existing owner and extension points. Within the scope of the task, look for simpler data, redundant state and duplicate implementations of one rule. Keep similar code separate when it changes for independent reasons.

- A local edit is enough when one cohesive operation remains easy to follow. Extract a private function to name a meaningful step or a value type to preserve related constraints.
- Introduce a boundary for a concrete gain such as independent lifetime, isolation of a volatile dependency, real reuse or a smaller contract hiding complex work. State what callers can now stop knowing. A short adapter can earn its place by keeping an optional dependency out of the core.
- Judge the whole path. Weigh new concepts, handoffs and ordering constraints against what disappears. Length, naming opportunities and hypothetical reuse alone never justify a split. Stop at the simplest sufficient design.

## Design the contract

| Decision | Test |
| --- | --- |
| Public API | Expose the intent. Define success, refusal, partial failure and retry where relevant. Prefer one operation over callers sequencing setters. Validate again at execution whatever an earlier preview or check promised, because state may have changed in between. |
| State | Derive values or define cache invalidation. Model exclusive phases separately from independent facts. Specify who can transition and how to recover. |
| Mechanism and policy | Keep a fixed, known set of cases inside the component that owns it. Let optional features supply policy through a narrow contract. Connect a feature to the mechanism in a third place that already knows both, so that neither has to know the other. Prefer composition. Use inheritance when implementations honor the same guarantees. |
| Communication | Call a known executor directly for a result. Publish completed changes to independent observers. Late subscribers need current state. Count a callback as a dependency between the code that fires it and the code it runs, even where no import shows it. |

Example: a dispatcher runs jobs. Each job decides eligibility. Both UI and dispatcher ask the job. Removing the subscription plugin should leave ordinary jobs usable without importing subscription code.

## Review the actual diff

Imagine adding a second feature of the same kind as the one in the diff, and imagine removing the first: note what shared code would have to change in each case. For optional modules include a case with the module absent. If a part can be removed at runtime, check what happens to its work still in flight. Revisit the counterexample through real callers, including completion inside the starting call, cancellation and late results. Establish state before callbacks and recheck operation identity afterwards. Check for new writers and reversed dependencies. Compare public surface, mutable copies, handoffs and runtime cost with the simplest alternative. Flag concrete consequences and verification gaps within the scope of the task.
