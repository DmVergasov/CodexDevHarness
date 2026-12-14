"""Run inside the Unreal editor Python environment. Reads one Blueprint."""
import unreal

def inspect_blueprint(path, fields=(), full_scan=False):
    bp = unreal.load_asset(path)
    if not bp:
        raise ValueError(f"Cannot load {path}")
    cls = bp.generated_class()
    if not cls:
        raise ValueError("Missing generated class. Inspect compile status.")
    defaults = unreal.get_default_object(cls)
    registry = unreal.AssetRegistryHelpers.get_asset_registry()
    if registry.is_loading_assets():
        registry.wait_for_completion()
    if full_scan:
        registry.search_all_assets(True)
    options = unreal.AssetRegistryDependencyOptions(include_soft_package_references=True,
                                                    include_hard_package_references=True)
    package = bp.get_path_name().split(".", 1)[0]
    result = {"asset":bp.get_path_name(), "generated":cls.get_path_name(), "defaults":{}}
    for key in fields:
        try:
            value = defaults.get_editor_property(key)
            result["defaults"][key] = str(value)[:512]
        except Exception as exc:
            result["defaults"][key] = {"unavailable":str(exc)[:200]}
    for key, method in (("dependencies", registry.get_dependencies), ("referencers", registry.get_referencers)):
        items = method(package, options)
        result[key] = sorted(map(str, items)) if items is not None else None
    return result


