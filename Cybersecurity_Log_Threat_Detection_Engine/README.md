# Cybersecurity Log Threat Detection Engine

**DAA Project | C++17 | Windows desktop GUI + portable CLI | Offline-first**

A student-built, rule-based security analytics prototype. It loads synthetic event logs, searches for known attack indicators, correlates related events, calculates explainable alert-priority scores, analyses a directed host graph, benchmarks alternative algorithms, and exports a CSV alert report.

> This is an educational simulation, not a production SIEM, endpoint detector, IDS, or incident-response platform. Its input is synthetic CSV data; it does not monitor real network interfaces or block traffic.

## What is included

- Native Windows desktop GUI using Win32/GDI and common controls (no third-party GUI dependency), styled as a dark Security Operations Center dashboard with a compact navigation rail, KPI cards, prioritized event table, signature insights, and host-network summary.
- Portable console application for Linux/macOS or environments without Win32.
- Data files: `data/sample_logs.csv` (mixed demo), `data/scenario_normal.csv`, `data/scenario_shock.csv`, `data/stress_logs.csv` (10,000 rows), `data/hosts.csv`, and `data/edges.csv`.
- Threat detection by four interchangeable string matchers: naive, KMP, Rabin–Karp, and finite automaton.
- Explainable rule alerts for SQL injection indicators, suspicious command execution, malware strings, privilege escalation, data-exfiltration indicators, repeated failed logins, and port-scan-like connection bursts.
- Risk-priority heuristic, Merge Sort / Quick Sort comparison, Binary Search lookup, and Dijkstra path analysis.
- Reusable DAA implementations in `src/algorithms.cpp` covering the algorithms listed in the assignment brief (see `docs/ALGORITHM_CATALOG.md`).
- Stress-data generator, benchmark runner, CSV export, and unit/integration tests.

## Build and run on Windows

**Verification note:** the Win32 desktop source and Windows build script are included, but this package was assembled and tested in a Linux container. The native GUI executable was not compiled or launched in that environment. Build it on Windows with MinGW-w64 using the steps below. The portable CLI, reusable algorithm library, Make/CMake builds, and automated tests were compiled and run successfully.

Requirements: MinGW-w64 GCC with C++17 support, or Visual Studio C++ Build Tools. Add the compiler to `PATH`.

1. Extract the complete ZIP.
2. Open the extracted project folder in VS Code.
3. Double-click `build_windows.bat` or run it from a terminal. It builds `build/CyberLogEngine.exe` and launches the desktop GUI.
4. The desktop opens in the dark CyberLog SOC dashboard. Choose a scenario from the drop-down (Mixed demonstration, Normal operation, Capacity shock, or Large-data stress), click **Load**, then **Detect threats**. KPI cards summarize events and alerts; the central table shows event/alert evidence; the insight cards summarize triggered signatures and host topology. Toolbar controls sort alerts, display Dijkstra host paths, run benchmarks, export CSV, and open the DAA Algorithm Lab. The left navigation shortcuts open the event explorer, threat analytics, pattern-matcher comparison, graph analysis, and performance lab.

The GUI expects its working directory to be the project root so the relative `data/` and `results/` folders resolve correctly. The supplied batch file satisfies this when run from the root.

### Portable CLI build on Windows

Run `run_cli_windows.bat`. It builds a console edition from the same engine and algorithm library.

## Build on Linux / macOS

```bash
make
./CyberLogEngine
make test
```

Or use CMake:

```bash
cmake -S . -B build
cmake --build build -j
ctest --test-dir build --output-on-failure
```

On non-Windows systems, the same application logic is exposed through the CLI because the GUI is a native Win32 desktop interface.

## Desktop interface

The Windows desktop now uses a dark SOC-style dashboard: a left navigation rail, scenario selector and action toolbar, KPI cards for events/alerts/severity/priority, a dark event-and-alert stream, signature breakdowns, and a host-network summary. Sidebar shortcuts provide quick access to the event explorer, threat analytics, pattern matcher comparison, graph analysis, and performance lab. The styling is implemented directly with Win32/GDI and the common controls library; it does not use a browser or remote service.

## Main workflow

1. Load CSV records with the 8-column schema shown below.
2. Validate record fields and retain event IDs, timestamps, source/target hosts, destination port, severity, type, and message.
3. Search event text for known signatures with a selected string-matching algorithm.
4. Correlate failed logins from a source within 60 seconds and distinct-port connection bursts within 30 seconds.
5. Calculate a rule-based risk-priority score and sort alerts.
6. Use Dijkstra over the directed, weighted host graph to display minimum abstract movement costs from a chosen host.
7. Compare matching and sorting approaches on identical inputs; export alerts to `results/security_alerts.csv`.

## CSV schema

```csv
event_id,timestamp,source_host,destination_host,destination_port,severity,event_type,message
```

- `event_id`: positive integer, unique in supplied sample data.
- `timestamp`: integer epoch-like value used for ordering and time-window correlation.
- `source_host`, `destination_host`: positive host identifiers.
- `destination_port`: non-negative integer.
- `severity`: integer from 1 to 5.
- `event_type`, `message`: free-text event description. CSV quoting and escaped quotes are supported.

`hosts.csv` uses `host_id,host_name,critical_asset`; `edges.csv` uses `from_host,to_host,movement_cost`. Edges are directed in the Dijkstra model.

## Detection rules

| Rule | Trigger | Severity / response |
|---|---|---|
| SIG-001 | `SQL_INJECTION` or `UNION SELECT` | High; block request and inspect input handling |
| SIG-002 | `OR 1=1` | High; review authentication controls |
| SIG-003 | `PORT_SCAN` signature | High; rate-limit and inspect exposed services |
| SIG-004 | `SUSPICIOUS_POWERSHELL` | High; isolate endpoint for process inspection |
| SIG-005 | `MALWARE` signature | Critical; quarantine and preserve evidence |
| SIG-006 | `PRIVILEGE_ESCALATION` | Critical; audit unexpected privilege change |
| SIG-007 | `DATA_EXFILTRATION` | Critical; review outbound transfer |
| COR-001 | 5 or more failed logins from same source within 60 seconds | Correlation alert |
| COR-002 | 6 or more distinct destination ports from same source within 30 seconds | Correlation alert |

The risk score is a transparent prioritization heuristic:

`Risk = 10 * severity + 5 * min(event_count, 10) + critical_asset_bonus`

The critical asset bonus is 20 when the destination host is marked critical in the demo topology. The score is **not** a probability, calibrated risk model, or proof of compromise. Thresholds and signatures are deliberately simple and can generate false positives/negatives.

## DAA algorithm catalog

See `docs/ALGORITHM_CATALOG.md` for the full syllabus mapping, interface-level notes, and time/space complexity. Algorithms are exposed through `include/algorithms.hpp`; project integration is focused on matching, sorting/searching, and graph path analysis, with additional algorithms demonstrated in the DAA Algorithm Lab / showcase and tests.

## Benchmarks

- Pattern-matching benchmark repeats the same query 40 times for naive, Rabin–Karp, finite automaton, and KMP.
- Sorting benchmark repeats Merge Sort and Quick Sort 100 times on identical event-ID data.
- Times are measured with `std::chrono::steady_clock` and are machine/compiler dependent. No speed result is hard-coded.
- The detection “comparison counter” is a simple work estimate, not an instrumented exact character-comparison count. The benchmark timings are wall-clock measurements. Auxiliary-memory figures are theoretical/structural estimates, not measured process RSS; the Quick Sort figure reflects balanced recursion depth, while its worst-case stack can be O(n).

The pre-generated `data/stress_logs.csv` contains 10,000 rows and can be selected directly in the GUI. Generate another size with:

```bash
python3 tools_generate_stress.py 10000 data/stress_logs.csv
```

## Testing

```bash
make test
# or
ctest --test-dir build --output-on-failure
```

The test target validates representative sorting, searching, divide-and-conquer, greedy, graph, dynamic-programming, backtracking, branch-and-bound, flow, matching, CRT, string matching, and threat-engine behaviour.

## Limitations and responsible interpretation

- Synthetic, fixed-rule data only; no live OS, firewall, endpoint, or network telemetry is collected.
- No machine-learning classifier is trained.
- The Dijkstra graph shows abstract directed movement cost, not a claim that a path is an actual exploit path.
- No automatic blocking, host isolation, or account disabling is performed.
- The demo host-criticality map and risk weights are illustrative. A real deployment would need calibrated policies, asset inventory, authentication, access controls, secure ingestion, audit trails, and analyst review.
- Matrix algorithms use square matrices; bounded TSP intentionally limits input to 15 vertices; N-Queens limits n to 14; subset-sum DP expects non-negative values.

## Repository structure

```text
include/       Public data structures and algorithm/engine interfaces
src/           Detection engine, DAA implementation, GUI/CLI entry point
data/          Demo events, hosts, and directed host graph
tests/         Unit and integration tests
docs/          Algorithm catalog, design report, presentation notes
results/       Generated CSV output
CMakeLists.txt CMake build
Makefile       Portable make build
build_windows.bat  Windows desktop build and launch
```
