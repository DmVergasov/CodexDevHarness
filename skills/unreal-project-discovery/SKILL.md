---
name: unreal-project-discovery
description: Map an unfamiliar Unreal Engine project or plugin host, resolve toolchain and target ambiguity, and find local build, test and editor tooling. Use on onboarding or when environment assumptions are uncertain.
---

# Inspect an Unreal workspace

Start at the relevant .uproject or the host of the selected plugin. Read local instructions. When the project is already understood, verify only facts that can drift. Skip full discovery for trivial edits.

Run the read-only [inventory](scripts/inspect_project.py) from the skill directory with Python 3.9+. Use the absolute project path. For example

    python scripts/inspect_project.py "D:\Project\Game.uproject"

Use --details for local plugin module descriptors, literal dependency candidates from Build.cs and commandlet filenames. Use --engine with a known custom root. Redirect large JSON to a temporary file or filter in memory. Report only relevant findings.

- Compare EngineAssociation with Build.version. On Windows lookup uses registered builds and D:\Games\UE_<version>. If missing, inspect project overrides, launcher installs or source builds. Never silently substitute another engine.
- Confirm target identity, configuration and platform in Target.cs. Verify module dependencies, plugin enablement and loading phases in source. The output is a static inventory. Conditional C# rules, comments, generated targets, engine plugins, ignored directories, links and nonstandard layouts can produce gaps or false positives.
- Use tools as candidate paths. Inspect runner arguments, CI and MCP configuration before selecting commands. Avoid exposing credentials. A test filename count is not a runnable test count.
- Windows editor classification compares absolute project paths. A null list means unavailable. Unknown, relative paths and aliases need inspection. Refresh process state before build, tests or live editor operations. Keep other projects and sessions intact.
- For plugin-only work, inspect its .uplugin first. Use an existing compatible host or a disposable test host when execution is needed. Do not create a permanent host just to run discovery.
