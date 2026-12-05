# 8-minute presentation outline

## Slide 1 — Title and problem (45 sec)
Cybersecurity Log Threat Detection Engine. Explain that manual log review is difficult and the prototype helps identify suspicious signatures and correlated patterns in offline event data.

## Slide 2 — Product and user workflow (60 sec)
Show the Win32 desktop window. Walk through loading CSV, detecting threats, inspecting evidence, sorting, running Dijkstra, and exporting a report.

## Slide 3 — Data model and architecture (60 sec)
Show LogEvent, Alert, Host, HostEdge and the two processing paths. Explain arrays/vectors, maps/sets, and adjacency lists.

## Slide 4 — Threat detection and correlation (90 sec)
Explain KMP against a signature such as `SQL_INJECTION`; explain the 5-failed-login/60-second correlation and 6-ports/30-second correlation. Point out evidence IDs.

## Slide 5 — Algorithm choice and complexity (75 sec)
KMP O(n+m) vs naive O(nm); Merge Sort O(A log A) vs Quick Sort average O(A log A), worst O(A²); Dijkstra O((V+E) log V) with non-negative weights.

## Slide 6 — Demonstration and benchmark evidence (75 sec)
Use normal, injected-threat and stress CSV datasets. Show measured times generated locally, not invented or hard-coded. Confirm all matching strategies produce equivalent match positions.

## Slide 7 — Validation and limitations (60 sec)
Mention unit/integration tests, invalid inputs, edge cases. State clearly that this is a fixed-rule educational simulation, not a production SIEM and not an automated blocking tool.

## Slide 8 — Conclusion and next steps (35 sec)
Summarize explainable offline detection, algorithm comparison and reusable DAA library. Future work: persistent indexes, configurable signatures, richer event correlations, calibrated severity, and analyst review.

## Suggested 4-minute viva preparation

1. Why C++17? Standard containers, modular source, algorithms, and ability to build a native Windows GUI without third-party runtime dependencies.
2. Why KMP? Its prefix table prevents repeated comparisons and gives O(n+m) matching time.
3. What is a false positive? Benign activity that matches a rule; fixed signatures and thresholds can do this.
4. What assumptions does Dijkstra require? Non-negative edge weights.
5. Is the risk score a probability? No; it is a transparent heuristic for ordering alerts.
6. What happens with a malformed CSV row? The parser rejects the load and reports the row error.
7. What is the stress scenario? A larger synthetic log file generated with `tools_generate_stress.py`.
8. What is not implemented? Live network capture, endpoint monitoring, real containment, authentication, and production-grade SIEM features.
