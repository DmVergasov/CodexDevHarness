---
name: unreal-asset-validation
description: Propose Unreal Engine Data Validation rules when designing or implementing substantial features with hand-authored content. Use for requested asset validators, IsDataValid, UEditorValidatorBase, validation on save, maps, World Partition and commandlet checks. Skip unrelated runtime guards and routine code-only tasks.
---

# Unreal asset validation

## Decide scope before coding

Inspect the feature's actual data, consumers, local validation conventions, engine version and existing checks. Distinguish a broken invariant from a legitimate design choice. Look for silent failures such as missing references, duplicate IDs or inconsistent assets.

- For a medium or large feature with manually configured data (Data Assets, tables, Blueprints, placed actors), proactively propose 1–3 concrete rules during design or before implementation. Explain the observable consequence of each violation and where the check would live. Skip the proposal when no useful rule exists.
- Ask which rules to include. Wait for agreement before adding optional validators, tests for them, plugins or CI changes. Continue independent feature work where possible. A direct request for a specific validator or a previously accepted plan already authorizes that rule. Keep unapproved constraints out of scope.
- For review or explanation, report findings only. Respect local tooling and explicit project decisions. Keep unrelated runtime behavior unchanged.

## Select the mechanism

| Scope | Preferred starting point |
| --- | --- |
| Fields owned by one class | IsDataValid with Super result preserved, WITH_EDITOR in runtime code |
| Foreign classes, relations, maps and external actors | UEditorValidatorBase in a discoverable editor module |
| Rules maintained by content authors | Existing project Blueprint validator framework if supported |
| Paths and names | Existing validation and repository checks where appropriate |

Before implementation, show a compact Save / Manual / Commandlet coverage table with the assets checked, dependencies consulted and blind spots. For World Partition, CI, or editor registration read [coverage and rollout](references/coverage.md). Verify the relevant APIs and configuration in the project's engine. Do not assume a particular module, loading phase, commandlet, CI selection or severity policy.

## Implement and prove

1. Reuse project examples. For a minimal C++ reference see [classes](assets/examples/ValidationExample.h), [rules](assets/examples/ValidationExample.cpp) and [automation tests](assets/examples/ValidationExampleTests.cpp). See [integration notes](references/coverage.md#example-host) before adapting them.
2. Narrow the asset filter. Report the asset, field or entry, bad value and fix through validation diagnostics. Distinguish warnings from blocking errors. Preserve the parent failure and emit a consistent verdict on every applicable path. Avoid incidental warning logs from lookups.
3. Follow the project's isolated test workflow. Cover invalid data, repaired data and relevant edge cases. Exercise actual discovery through the validation subsystem where possible. Check the real save, manual and batch entry points relevant to the rule. Report any unverified mode separately.
4. Before enforcing a new blocking rule on existing content, measure affected violations. If legacy content fails, report the count and discuss cleanup or a warning rollout. Never silently enable a failing gate, resave content, or publish to external documentation as a side effect.
