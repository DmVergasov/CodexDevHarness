Do not create Git commits unless the user explicitly asks you to commit.

When you hit an ambiguity, a potential problem or a corner case, do not resolve it yourself: lay out 1-3 options for the user and wait for their decision.

Run medium and large tasks (a new feature, a refactoring, two or more independent systems, unclear scope) through the Superpowers process: brainstorming → plan → execution → review. Start with the brainstorming skill, then write the plan, execute it, and run the code review yourself at the end. Do not duplicate the Superpowers methodology here; follow the skills themselves. Handle small, direct tasks without that ceremony, but read the code before changing it, do not touch unrelated code, and offer a review at the end instead of running one.

Never answer from memory about how an engine, a plugin or a third-party API behaves inside (which function gets called, which config section is read, what a macro, flag or default does). Confirm such claims by reading the source. If you could not check the source, say so plainly and mark the claim as unverified. This applies both to direct "how does X work" questions and to conclusions about behavior that a change, plan or spec relies on.

Keep each rule with the component that owns it, behind a single contract for that rule. Check existing extension points before adding a new type or case. Trace all affected entry points and consumers through start, change, refusal, cancellation and completion. When one state has several independent causes, releasing one cause must leave the others in force.

For new systems, decomposition or changes to shared policy, ownership, public contracts, lifetimes or dependencies, use $software-architecture and, when the code is Unreal Engine, $unreal-architecture as well. Apply them during design, before coding and in any review, including for small changes that cross a boundary between owners or modules. Skip routine edits that stay inside one owner. The skills work inside the design, plan and review steps already in use and add no separate process. Consult outside examples (other projects, the web) only when the user asks or to resolve a specific open question.

For Unreal Engine projects and plugins, use the global $unreal-test-harness skill for behavior changes, bug fixes, test reviews and verification. Read ~/.codex/skills/unreal-test-harness/SKILL.md even if the skill is absent from the session catalog. Prefer the project's own fixtures and isolated test runner.

Use $unreal-asset-validation for Unreal asset validator work. When designing or implementing a medium or large UE feature with hand-authored data, proactively propose 1-3 relevant validation rules before implementation. Add validators only for rules the user requested or approved. Skip this proposal for features without configurable content.

For unfamiliar Unreal projects or uncertain engine, host or target selection, use $unreal-project-discovery. Use $unreal-development for UE implementation and debugging. Use $unreal-code-review for Unreal reviews and focused self-review of substantial changes. Apply these skills only to the Unreal portion of a task.

Use the relevant Unreal specialist skill when needed. Use $unreal-blueprint-inspection for Blueprint dependencies, defaults and bindings, $unreal-insights-analysis for timing traces, $unreal-material-audit for shader cost, $unreal-feature-docs for requested repository feature documentation, and $unreal-network-analysis for replication and RPC debugging with source and local captures only. Exclude production network telemetry and network reporting from this workflow.
