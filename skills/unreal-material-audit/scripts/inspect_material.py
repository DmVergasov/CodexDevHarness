"""Read material and instance inputs in Unreal Python. No shader cost estimates."""
import unreal

def inspect_material(path):
    asset = unreal.load_asset(path)
    if not asset or not isinstance(asset, unreal.MaterialInterface):
        raise ValueError("Expected a material or material instance")
    chain = []
    base = asset
    while isinstance(base, unreal.MaterialInstance):
        if base.get_path_name() in chain:
            raise ValueError("Parent loop")
        chain.append(base.get_path_name())
        base = base.get_editor_property("parent")
    if not isinstance(base, unreal.Material):
        raise ValueError("Missing base material")
    lib = unreal.MaterialEditingLibrary
    result = {"instances":chain, "base":base.get_path_name(),
              "base_properties":{k:str(base.get_editor_property(k)) for k in
                                 ("blend_mode","shading_model","two_sided","material_domain")},
              "expressions":lib.get_num_material_expressions(base)}
    for kind in ("scalar","vector","texture","static_switch"):
        names = getattr(lib, "get_" + kind + "_parameter_names", None)
        if names:
            result[kind] = sorted(map(str, names(base)))
    return result
