"""Read-only UE project inventory. Project scripts and C# rules are never executed."""
import argparse
import json
import os
from pathlib import Path
import re
import subprocess

def read(path):
    return json.loads(path.read_text(encoding="utf-8-sig"))

def engine(association, explicit):
    roots = []
    if explicit:
        roots.append(explicit)
    elif os.name == "nt" and association:
        import winreg
        try:
            with winreg.OpenKey(winreg.HKEY_CURRENT_USER, r"Software\Epic Games\Unreal Engine\Builds") as key:
                roots.append(Path(winreg.QueryValueEx(key, association)[0]))
        except OSError:
            pass
        if re.fullmatch(r"\d+\.\d+", association):
            roots.append(Path("D:/Games") / ("UE_" + association))
    for root in roots:
        base = root / "Engine"
        version = base / "Build/Build.version"
        if version.is_file():
            v = read(version)
            binary = "UE4Editor-Cmd.exe" if v["MajorVersion"] == 4 else "UnrealEditor-Cmd.exe"
            return dict(root=str(root.resolve()), version=".".join(str(v[k+"Version"]) for k in ("Major","Minor","Patch")),
                        win_build=(base/"Build/BatchFiles/Build.bat").is_file(),
                        win_editor=(base/"Binaries/Win64"/binary).is_file())
    return None

def editors(project):
    if os.name != "nt":
        return None
    command = """$ErrorActionPreference='Stop'
[Console]::OutputEncoding=[Text.Encoding]::UTF8
Get-CimInstance Win32_Process -Filter "Name LIKE 'UnrealEditor%.exe' OR Name LIKE 'UE4Editor%.exe'" |
ForEach-Object {
 $state='unknown'
 if ($_.CommandLine -match '(?i)(?:"([^"]+\\.uproject)"|([^\\s"]+\\.uproject)(?=\\s|$))') {
   $path=($Matches[1]+$Matches[2]) -replace '^-project=', '' -replace '/', '\\'
   if ([IO.Path]::IsPathRooted($path)) {
     if ([IO.Path]::GetFullPath($path) -eq $env:UE_DISCOVERY_PROJECT) {$state='match'} else {$state='other'}
   }
 }
 Write-Output "$($_.ProcessId) $state"
}"""
    try:
        lines = subprocess.check_output(["powershell.exe","-NoProfile","-NonInteractive","-Command",command],
                    env=dict(os.environ, UE_DISCOVERY_PROJECT=str(project)), timeout=15, text=True)
        return [dict(pid=int(pid), project=state) for pid,state in (line.split() for line in lines.splitlines())]
    except (OSError, ValueError, subprocess.SubprocessError):
        return None

def inventory(project, explicit, details):
    root = project.parent
    data = read(project)
    association = data.get("EngineAssociation","")
    result = dict(project=str(project), association=association, engine=engine(association, explicit),
                  editors=editors(project), targets={}, modules=data.get("Modules",[]),
                  plugin_overrides={p["Name"]:p.get("Enabled") for p in data.get("Plugins",[])},
                  local_plugins=[], tools=[], test_files=0, warnings=[])
    if details:
        result.update(build_rules={}, commandlet_candidates=[], plugin_modules={})
    skip = {"intermediate","binaries","content","deriveddatacache","saved","thirdparty",
            ".git",".vs",".superpowers","node_modules","__pycache__",".venv"}
    for folder, dirs, files in os.walk(root, onerror=lambda err:result["warnings"].append(str(err))):
        dirs[:] = sorted(d for d in dirs if d.lower() not in skip and not d.lower().startswith("saved_")
                         and not (getattr((Path(folder)/d).lstat(),"st_file_attributes",0) & 1024))
        for name in sorted(files):
            path = Path(folder)/name
            if path.is_symlink():
                continue
            rel = path.relative_to(root).as_posix()
            lower = name.lower()
            if lower.endswith(".target.cs"):
                match = re.search(r"\bType\s*=\s*TargetType\.(\w+)",path.read_text(errors="replace"))
                result["targets"][rel] = match[1] if match else "inspect"
            elif lower.endswith(".uplugin"):
                result["local_plugins"].append(rel)
                if details:
                    try:
                        result["plugin_modules"][rel] = read(path).get("Modules",[])
                    except ValueError:
                        result["warnings"].append("Inspect descriptor " + rel)
            elif details and lower.endswith(".build.cs"):
                text = path.read_text(errors="replace")
                blocks = re.findall(r"(?:Public|Private)DependencyModuleNames\s*\.\s*Add(?:Range)?\s*\((.*?)\)\s*;",text,re.S)
                result["build_rules"][rel] = sorted(set(re.findall(r'"(\w+)"'," ".join(blocks))))
            elif details and lower.endswith("commandlet.h"):
                result["commandlet_candidates"].append(rel)
            elif lower.endswith(("tests.cpp","test.cpp")):
                result["test_files"] += 1
            elif lower in ("agents.md","claude.md",".mcp.json","testgameworld.h","testgameinstance.h") or re.search(
                    r"^(run[-_]?tests|automationtests|build[-_]?editor|ue[-_]?mcp|build|compile)\.(cmd|bat|sh|ps1|py|mjs)$", lower):
                result["tools"].append(rel)
    return result

if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("project", type=Path)
    p.add_argument("--engine",type=Path)
    p.add_argument("--details",action="store_true")
    a = p.parse_args()
    path = a.project.resolve()
    if path.is_dir():
        choices = list(path.glob("*.uproject"))
        if len(choices) != 1:
            p.error("Specify a single .uproject explicitly")
        path = choices[0]
    if not path.is_file() or path.suffix.lower() != ".uproject":
        p.error("Missing .uproject")
    try:
        print(json.dumps(inventory(path,a.engine,a.details),indent=2))
    except (OSError,ValueError,KeyError) as err:
        p.error(str(err))

