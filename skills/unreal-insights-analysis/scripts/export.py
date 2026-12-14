"""Headless Timing Insights export. Refuse stale output and unbounded full event dumps."""
import argparse
from pathlib import Path
import subprocess
import re
import math

tables = {"threads":"Threads","stats":"TimerStatistics","timers":"Timers","events":"TimingEvents"}
p = argparse.ArgumentParser(description=__doc__)
p.add_argument("insights", type=Path)
p.add_argument("trace", type=Path)
p.add_argument("out", type=Path)
p.add_argument("--table", choices=tables, required=True)
p.add_argument("--thread")
p.add_argument("--timer")
p.add_argument("--window", nargs=2, type=float)
a = p.parse_args()
if not a.insights.is_file() or a.insights.name.lower() != "unrealinsights.exe":
    p.error("Specify the installed UnrealInsights.exe")
if not a.trace.is_file() or a.trace.suffix.lower() != ".utrace":
    p.error("Select a .utrace file")
dest = a.out.resolve() / (a.table + ".tsv")
log = dest.with_suffix(".log")
if dest.exists() or log.exists() or re.search(r'[\s";]',str(dest)):
    p.error("Choose a fresh scratch output directory without whitespace, quotes or semicolons")
cmd = f"TimingInsights.Export{tables[a.table]} {dest}"
if a.table == "events":
    if not a.thread or not (a.window or a.timer):
        p.error("Events require --thread and either --window START END or --timer NAME")
    for key, value in (("threads",a.thread),("timers",a.timer)):
        if value:
            if not re.fullmatch(r"[\w.:/-]+",value):
                p.error("Use a single simple thread/timer name")
            cmd += f" -{key}={value}"
    if a.window:
        lo,hi = a.window
        if not (0 <= lo < hi and math.isfinite(hi)):
            p.error("Invalid time window in seconds")
        cmd += f" -startTime={lo} -endTime={hi}"
    cmd += " -columns=ThreadId,ThreadName,TimerId,TimerName,StartTime,EndTime,Duration,Depth"
elif a.thread or a.timer or a.window:
    p.error("Filters apply only to events")
dest.parent.mkdir(parents=True,exist_ok=True)
args = (f'"{a.insights.resolve()}" -OpenTraceFile="{a.trace.resolve()}" -AutoQuit -NoUI '
        f'-ABSLOG="{log}" -ExecOnAnalysisCompleteCmd="{cmd}"')
try:
    result = subprocess.run(args,timeout=240)
except subprocess.TimeoutExpired:
    raise SystemExit(f"Export timed out. Inspect {log}")
if result.returncode or not dest.is_file():
    raise SystemExit(f"Export failed ({result.returncode}). Inspect {log}")
with dest.open("rb") as rows:
    header = rows.readline()
    if b"\t" not in header or not rows.readline().strip():
        raise SystemExit(f"No usable table. Inspect {log}")
print(dest)

