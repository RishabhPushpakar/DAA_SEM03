# Presentation and Viva Notes

Use this as a speaking guide, not as a script to recite word-for-word. The recommended evaluation format in the supplied DAA guideline is an 8-minute project demonstration followed by a 4-minute technical viva.

## Eight-minute presentation flow

### Slide 1 — Project and problem (about 35 seconds)
“Cybersecurity systems generate many event logs. A single failed login may be normal, but repeated failures or suspicious sequences can indicate an attack. My project is an offline C++17 prototype that processes structured security logs, detects known patterns, correlates events, and creates explainable alerts. It also demonstrates DAA algorithms for sorting, searching, graph analysis, and algorithm comparison.”

### Slide 2 — Objectives and user (about 45 seconds)
“The target user is a student security analyst or SOC trainee inspecting a local dataset. The application validates log records, searches for known signatures, detects selected event sequences, ranks alerts, analyses a host graph, and exports results. The system is rule-based and deterministic so each alert can be traced to its triggering evidence.”

### Slide 3 — Architecture and data model (about 55 seconds)
“Input is read from CSV files. Each row becomes a LogEvent record. The detection engine scans event text and correlates records within source-based time windows. Matching rules produce Alert records containing a rule ID, evidence, score, and suggested response. Hosts and directed weighted edges form the graph used for Dijkstra. The interface calls the same engine functions as the portable CLI.”

### Slide 4 — Detection and correlation (about 75 seconds)
“The first detection method searches each event's normalized text for known signatures such as SQL_INJECTION, PORT_SCAN, or SUSPICIOUS_POWERSHELL. The matcher can be switched between Naive, Rabin–Karp, finite automaton, and KMP. Two correlation rules look beyond one message: five or more failed logins from the same source within 60 seconds, and six or more distinct destination ports from the same source within 30 seconds. An alert includes the reason and related event evidence. These are demonstration rules, not a complete intrusion detector.”

### Slide 5 — DAA algorithm mapping (about 70 seconds)
“KMP is O(n+m) for text length n and pattern length m; the naive matcher is O(nm) in the worst case. Merge Sort guarantees O(A log A) time for A alerts and uses O(A) temporary space. Quick Sort is O(A log A) on average but O(A squared) in the worst case. Binary Search requires sorted IDs and takes O(log n). Dijkstra is used on non-negative directed edge weights. The reusable DAA library also provides the other syllabus topics, which are exercised through small sample instances and automated tests.”

### Slide 6 — Application workflow (about 65 seconds)
“On Windows, the desktop interface lets the user select Mixed, Normal, Capacity Shock, or Large-data Stress input. Load displays the records. Detect Threats generates alerts. Sort by Risk orders them. Dijkstra Paths shows minimum abstract movement costs from a host. Benchmarks compare strategies, Export CSV writes the alert report, and DAA Algorithm Lab demonstrates further syllabus algorithms. The package also includes a portable CLI using the same engine.”

### Slide 7 — Scenarios and evidence (about 75 seconds)
“The normal dataset contains 100 events and is expected to produce zero alerts. The capacity-shock dataset contains 58 events and produces five alerts. The stress dataset contains 10,000 events and produces 47 alerts. The benchmark values shown are one measured sample run on the development container, not universal performance claims. All compared matchers returned the same match positions as the naive reference, and both sorting implementations produced validated sorted output. Results should be re-measured on the presentation laptop.”

### Slide 8 — Limitations and conclusion (about 30 seconds)
“This prototype uses synthetic offline CSV data and fixed rules. It does not monitor live traffic, train a classifier, or block or isolate devices. The risk score is a prioritization heuristic, not a probability. The project demonstrates how DAA techniques can support explainable log screening and provides a reusable algorithm library with tests and explicit limitations.”

## Recommended live-demo sequence

1. Start the desktop GUI from the extracted project root.
2. Select **Mixed demonstration**; click **Load** and then **Detect Threats**.
3. Select **Sort by Risk** and point to the rule/evidence columns.
4. Click **Dijkstra Paths** and explain that edge weights are abstract movement costs.
5. Click **Benchmarks**; state that timings depend on the machine.
6. Open **DAA Algorithm Lab** and show a few short results (Knapsack, LCS, N-Queens, CRT, branch-and-bound).
7. Load **Normal operation**, **Capacity shock**, and **Large-data stress** in turn; state their expected event/alert counts.
8. Click **Export CSV** and show the results folder.

If the Windows GUI build is unavailable on the evaluation computer, run `run_cli_windows.bat` and demonstrate the same engine through the console menu.

## Likely viva questions and concise answers

**Why C++17?** The brief permits C or C++. C++17 provides standard containers and modular source organization while still allowing explicit implementation of the DAA algorithms. The desktop shell uses Win32 controls without an external GUI runtime.

**Why KMP?** KMP preprocesses the pattern into a prefix/failure table and avoids restarting comparisons after a mismatch. Its matching time is O(n+m).

**What is the difference between a signature and correlation?** A signature searches one event's text for a known pattern. Correlation evaluates relationships among multiple events, such as repeated failed logins from one source during a time window.

**Why can a false positive occur?** A legitimate message or administrative action may contain a signature, or normal users may exceed a simple threshold. Production systems need richer context and analyst review.

**Is the risk score an attack probability?** No. It is a transparent heuristic for sorting analyst attention. It is not calibrated against labelled incidents.

**What does Dijkstra require?** Edge weights must be non-negative. It computes minimum path cost in the graph supplied to it.

**Does a Dijkstra path prove an attacker can move between hosts?** No. The graph is a simplified model with abstract weights. A path is only a model result, not proof of exploitability.

**Why compare Naive and KMP?** Both solve exact pattern matching. Comparing them on the same text and patterns demonstrates the practical impact of their different time complexities.

**Why is Merge Sort useful?** It guarantees O(n log n) worst-case time and is stable, at the cost of O(n) auxiliary memory.

**Which parts are not production-ready?** Live log ingestion, authentication, persistent indexed storage, calibrated alert scores, role-based access, audit trails, and approved response integrations.

**What is the test evidence?** The Make and CMake test targets passed in the development environment. They cover representative DAA routines, CSV validation, all three scenarios, threat detection, and host-path analysis.
