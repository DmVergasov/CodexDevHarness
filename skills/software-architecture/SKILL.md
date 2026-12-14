---
name: software-architecture
description: Use when designing or reviewing system boundaries, decomposing code, or changing shared policy, state ownership, public APIs, lifetimes or dependencies.
---

# Software architecture

Trace a real request from intent to result. Identify who can enforce the invariant and where it first breaks. Put the owner, invariant and one counterexample in the existing design or plan. Keep advice and review-only work read-only.

## Simplify before splitting

Start with the existing owner and extension points. Look for simpler data, redundant state and duplicate implementations of one rule within scope. Keep similar code separate when it changes for independent reasons.

- A local edit is enough when one cohesive operation remains easy to follow. Extract a private function to name a meaningful step or a value type to preserve related constraints.
- Introduce a boundary for a concrete gain such as independent lifetime, isolation of a volatile dependency, real reuse or a smaller contract hiding complex work. State what callers can now stop knowing. A short adapter can earn its place by keeping an optional dependency out of the core.
- Judge the whole path. Weigh new concepts, handoffs and ordering constraints against what disappears. Length, naming opportunities and hypothetical reuse alone never justify a split. Stop at the simplest sufficient design.

## Design the contract

| Decision | Test |
| --- | --- |
| Public API | Expose the intent. Define success, refusal, partial failure and retry where relevant. Prefer one operation over callers sequencing setters. Recheck stale previews at execution. |
| State | Derive values or define cache invalidation. Model exclusive phases separately from independent facts. Specify who can transition and how to recover. |
| Mechanism and policy | Keep closed cases with their owner. Let optional features supply policy through a narrow contract. Wire them where both sides are known. Prefer composition. Use inheritance when implementations honor the same guarantees. |
| Communication | Call a known executor directly for a result. Publish completed changes to independent observers. Late subscribers need current state. Include callbacks in the dependency graph. |

Example: a dispatcher runs jobs. Each job decides eligibility. Both UI and dispatcher ask the job. Removing the subscription plugin should leave ordinary jobs usable without importing subscription code.

## Review the actual diff

Mentally add a sibling and remove the original. For optional modules include a case with the module absent. Check pending work if removal is supported. Revisit the counterexample through real callers, including inline completion, cancellation and late results. Establish state before callbacks and recheck operation identity afterwards. Check for new writers and reversed dependencies. Compare public surface, mutable copies, handoffs and runtime cost with the simplest alternative. Flag concrete consequences and verification gaps within scope.
