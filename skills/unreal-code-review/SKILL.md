---
name: unreal-code-review
description: Review Unreal Engine changes, diffs, commits or implementations against requirements and identify concrete UE regressions. Use for requested reviews and focused self-review of substantial UE changes.
---

# Review Unreal changes

Respect the requested scope. For a standalone review without a target inspect staged, unstaged and relevant untracked changes. Review a named commit against its parent or a PR against its actual base. Keep review-only tasks read-only. For implementation self-review inspect only the task delta.

## Check requirements first

Map each requirement to changed code and observable evidence. Identify omitted scenarios and unrelated behavior changes. Follow every new enum to its switches, a new persisted field to initialization and serialization, and new subscriptions to teardown. Compare the previous behavior at the same call sites. Distinguish existing defects from regressions introduced here.

Compare the final implementation with the planned ownership and failure case. Check whether Blueprint overrides or replicated paths bypass the same decision.

## Follow reachable failures

Select only relevant checks. Read implementations, callers, local engine source and project settings before claiming a defect.

- Lifetime and ownership. Can GC, world travel, player removal, actor reuse or a delayed callback invalidate assumptions? Check weak captures, request ordering, delegate removal and timer cancellation.
- Reflection and content. Check Blueprint references and overrides, renamed serialized properties, default values, config, existing assets and save compatibility. Use editor evidence where binary references matter.
- Build boundaries. Check dependencies, public headers, export macros, UHT, editor-only data, cooked targets and plugin portability. A successful editor build covers only its target.
- Runtime. Check thread access, replication ownership, server paths, late join, blocking loads and repeated work. Quantify performance claims when possible.
- Verification. Could a test pass with the old bug, warmed assets, stale binaries, an empty filter or missing RHI? Use unreal-test-harness for UE test review. Distinguish an observed failure from missing evidence.

## Report

Lead with actionable findings in severity order. For each give the location, concrete trigger, cause and impact. Use a small reproducer or targeted test when helpful. Keep unconfirmed concerns in a separate short section with the missing evidence. If no defects are found, say so and identify significant verification gaps. Avoid a boilerplate checklist in the response.
