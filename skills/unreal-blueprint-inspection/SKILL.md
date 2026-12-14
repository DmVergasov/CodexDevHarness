---
name: unreal-blueprint-inspection
description: Inspect Unreal Blueprints, generated defaults, asset references, event bindings and C++ callers affected by reflected API changes. Use for BP debugging, dependency checks and comparing revisions.
---

# Blueprint inspection

Identify the host, engine version, asset package, parent class and question. Prefer the project's editor bridge or asset tooling. Check whether the task concerns unsaved editor state, a saved package, a placed instance or runtime behavior. Never infer graph execution from a binary string match.

## Read defaults and dependencies

Run [inspect_blueprint.py](scripts/inspect_blueprint.py) through an available Unreal Python environment. It needs a loaded editor Python plugin. Use a trusted project and confirm the path belongs to the intended host. Avoid saving, compiling, renaming or changing selection during inspection.

    import runpy
    inspect_bp = runpy.run_path(r"<skill-path>/scripts/inspect_blueprint.py")["inspect_blueprint"]
    result = inspect_bp("/Engine/EngineSky/BP_Sky_Sphere", ["tags", "replicates"])

Request only relevant fields by Python property name. The helper reads the generated class default object and registry package links. Unavailable properties are reported individually. If running in an isolated commandlet with an incomplete registry, pass full_scan=True for a synchronous registry search when justified. Check registration and package paths before interpreting an empty result.

## Follow behavior

- Compare the native constructor, parent Blueprint, child defaults, component templates, construction script and instance overrides. Distinguish inherited values from explicit overrides. Check compile status before trusting generated defaults.
- For delegates trace the broadcaster, dynamic bindings, Blueprint event nodes and unbinding. Inspect the graph using local editor tools or exported node text. For widgets inspect designer bindings and animation events. For interfaces check implementers and overrides.
- Registry links identify candidate packages. Confirm actual call sites through graph or source evidence. For revisions compare equivalent exported data from compatible hosts. Check LFS placeholders before loading a binary. Never overwrite a working asset to inspect history.
- State the asset path, observed layer, verified caller or value, and gaps. If only registry data was available, leave graph behavior unconfirmed.
