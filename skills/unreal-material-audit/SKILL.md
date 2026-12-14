---
name: unreal-material-audit
description: Audit Unreal materials, material instances and functions for shader cost, feature-level differences, expensive graph paths and regressions. Use when investigating rendering performance or comparing material changes.
---

# Material audit

Resolve asset paths, saved versus unsaved state, target platform, feature level, renderer, quality, preview device and relevant permutation. For a selection confirm which objects were inspected. Prefer a project's material audit CLI or editor tools. Inspect their summary first and retrieve individual findings with the local explain command when supported.

## Inventory

Run [inspect_material.py](scripts/inspect_material.py) inside Unreal Python in a trusted host. Pass a material or instance package path.

    import runpy
    inspect_mat = runpy.run_path(r"<skill-path>/scripts/inspect_material.py")["inspect_material"]
    result = inspect_mat("/Engine/EngineMaterials/DefaultMaterial")

The result lists the instance chain, base properties, expression count and available base parameter names. Inspect instance overrides, static switches, quality switches and material layers separately. For functions find consuming materials and trace the relevant output pins. This helper does not compile shaders or measure GPU time.

## Audit the active path

1. Follow connected outputs through functions, static branches and overrides. Check texture reads, dependent UVs, repeated work, per-pixel versus per-vertex calculations, expensive shading paths, masked or translucent overdraw and screen coverage. Rank by actual usage and target constraints.
2. Verify candidates in the target permutation using platform stats, shader output or project tooling. Distinguish sampler count from sample operations and graph node count from compiled instructions. Flag unavailable target compilers. Never extrapolate one platform's costs to another.
3. Compare equivalent views, asset revisions, settings and warm-up state. Use measured timings when available. A static warning is a candidate until confirmed. Separate master-wide changes from instance-specific opportunities.
4. Give the material, active path, evidence, likely impact, confidence and a way to verify any suggested change. Keep an audit read-only. For requested edits verify visual parity and affected permutations. Avoid persisting temporary annotations or bulk resaves.
