---
name: unreal-insights-analysis
description: Investigate local Unreal Insights .utrace captures, frame hitches, CPU or GPU timing, stalls, load spikes and server tick regressions. Export bounded timing tables and connect measured events to source.
---

# Unreal Insights

Use the requested trace. If multiple captures are plausible, match the host, scenario, build and time before choosing. Prefer matching engine tools. Record the capture interval, platform, trace channels and frame or server tick budget. Preserve the original capture and avoid mixing runs.

## Export

Prefer existing local analysis tools. The Windows [export helper](scripts/export.py) invokes UnrealInsights.exe headlessly. Use Python 3.9+, absolute paths and a fresh scratch directory without spaces. Each table has its own log. Use a separate directory for repeated exports of the same table.

    python scripts/export.py "<UnrealInsights.exe>" "<capture.utrace>" D:\Temp\TraceA --table threads
    python scripts/export.py "<UnrealInsights.exe>" "<capture.utrace>" D:\Temp\TraceA --table stats
    python scripts/export.py "<UnrealInsights.exe>" "<capture.utrace>" D:\Temp\TraceA --table events --thread GameThread --timer Frame
    python scripts/export.py "<UnrealInsights.exe>" "<capture.utrace>" D:\Temp\TraceB --table events --thread GameThread --window 10 10.2

Check the actual thread and timer names via threads and timers. A missing frame timer needs an appropriate track or marker for this build. Verify exported headers, units, rows, timestamps and filters. Incompatible command syntax can yield empty output despite exit code zero. Avoid full unbounded timeline exports.

## Analyze

- Separate startup, map transitions, warm-up and steady gameplay. Use full frame intervals for median, p95, p99, worst frame and count above the chosen budget. Label units and sample size. Timer event durations alone are not frame times.
- Contrast typical frames with repeated slow frames. Inspect the event tree by thread, depth and time. Avoid double counting nested inclusive costs. Use exclusive time for self cost, inclusive time for call paths and counts for frequency. Check events crossing window boundaries.
- Follow waits to the producer across game, render, RHI, workers, IO and GPU where captured. Distinguish frame limiting from CPU work. Correlate loading, GC, task dispatch and blocking calls with source at the captured revision. Leave causes unproven where channels or symbols are missing.
- Return timestamped evidence, cost in ms, recurrence, likely source location, confidence, and a focused repeat measurement. Compare equivalent scenarios and builds. Keep large tables on disk.
