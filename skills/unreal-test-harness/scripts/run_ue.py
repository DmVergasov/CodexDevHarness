"""Run an isolated UE5 Windows automation group. Requires a built editor target."""
import argparse
import json
from pathlib import Path
import re
import subprocess
import sys
from uuid import uuid4
import winreg


def editor_for(project, override):
    association = json.loads(project.read_text(encoding="utf-8-sig")).get("EngineAssociation")
    roots = []
    if override:
        roots.append(override)
    elif association:
        try:
            with winreg.OpenKey(winreg.HKEY_CURRENT_USER, r"Software\Epic Games\Unreal Engine\Builds") as key:
                roots.append(Path(winreg.QueryValueEx(key, association)[0]))
        except FileNotFoundError:
            pass
        if re.fullmatch(r"5\.\d+", association):
            roots.append(Path("D:/Games") / ("UE_" + association))
    for root in roots:
        editor = root / "Engine/Binaries/Win64/UnrealEditor-Cmd.exe"
        if editor.is_file():
            return editor.resolve()
    raise ValueError(f"No UE5 editor for {association!r}. Specify --engine ROOT.")


def summarize(log, process_code):
    counts = re.findall(r"LogAutomationCommandLine:.*?Found (\d+) automation tests based on", log)
    results = re.findall(r"LogAutomationController:.*?Test Completed\. Result=\{(\w+)\} Name=\{[^}\n]*\} Path=\{([^}\n]+)\}", log)
    exits = re.findall(r"LogAutomationCommandLine:.*?TEST COMPLETE\. EXIT CODE: (-?\d+)", log)
    failed = [(state, path) for state, path in results if state != "Success"]
    print(f"Found {counts}, passed {len(results)-len(failed)}, other {len(failed)}, exits {exits}, process {process_code}")
    for state, path in failed:
        print(state, path)
    if not exits:
        return 2
    if "No automation tests matched" in log or counts == ["0"]:
        return 1
    if len(counts) != 1 or int(counts[0]) != len(results) or len(set(p for _, p in results)) != len(results):
        print("Incomplete or ambiguous results. Inspect the log.")
        return 2
    return int(bool(failed or process_code or exits != ["0"]))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("project", type=Path)
    parser.add_argument("group")
    parser.add_argument("--engine", type=Path)
    parser.add_argument("--map")
    parser.add_argument("--render", action="store_true")
    parser.add_argument("--dry-run", action="store_true")
    parser.add_argument("--timeout", type=int, default=1200)
    args = parser.parse_args()
    project = args.project.resolve()
    if project.suffix.lower() != ".uproject" or not project.is_file():
        parser.error("Select an existing .uproject")
    if not re.fullmatch(r"[\w.][\w. -]*(?:\+[\w.][\w. -]*)*", args.group) or args.timeout <= 0:
        parser.error("Expected test paths joined by + and a positive timeout")
    if args.map and not re.fullmatch(r"/[\w/-]+", args.map):
        parser.error("Expected a map package path")
    editor = editor_for(project, args.engine)
    log = project.parent / "Saved_AutomationTests" / "Logs" / f"Automation-{uuid4().hex}.log"
    # UE parses quotes around the value after the equals sign.
    cmd = subprocess.list2cmdline([str(editor), str(project)] + ([args.map] if args.map else []))
    cmd += f' -ExecCmds="Automation RunTests {args.group}; Quit" -unattended -nopause -nosplash -NoSound'
    cmd += '' if args.render else ' -nullrhi'
    cmd += f' -saveddirsuffix=AutomationTests -abslog="{log}"'
    print(cmd, flush=True)
    if args.dry_run:
        return 0
    log.parent.mkdir(parents=True, exist_ok=True)
    try:
        result = subprocess.run(cmd, cwd=project.parent, timeout=args.timeout, stdout=subprocess.DEVNULL)
    except subprocess.TimeoutExpired:
        print("Timed out. Inspect", log)
        return 2
    print("Log", log)
    if not log.is_file():
        return 2
    return summarize(log.read_text(encoding="utf-8-sig", errors="replace"), result.returncode)


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (OSError, ValueError) as error:
        print(error, file=sys.stderr)
        sys.exit(3)
