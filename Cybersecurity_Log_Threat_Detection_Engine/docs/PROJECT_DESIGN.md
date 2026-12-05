# Project Design — Cybersecurity Log Threat Detection Engine

## 1. Problem statement

Security devices produce large volumes of event records. Manual inspection is slow and makes it difficult to notice repeated or coordinated behaviour. This project builds an offline educational prototype that reads structured event logs, detects fixed suspicious signatures, correlates repeated events, prioritizes explainable alerts, and explores possible movement through a simplified host graph.

## 2. Target user

A student analyst / security operations trainee using a local workstation to inspect a supplied or synthetic log dataset and understand why an event group was flagged.

## 3. Inputs, outputs, constraints

**Inputs:** CSV events with event ID, timestamp, source and destination host, destination port, severity, event type, and message. Separate host and directed-edge CSV files describe the simplified network.

**Outputs:** sorted alerts with rule ID, evidence event IDs, risk score, explanation, recommended next action; host shortest-path costs; benchmark measurements; exported CSV.

**Constraints:** offline execution, C++17 standard library, no external database or cloud service, deterministic synthetic test data, Dijkstra edge weights are non-negative, algorithm-specific size limits documented in code.

## 4. Architecture

`CSV files → validation/parser → LogEvent records → signature matcher → correlation rules → Alert records → risk ordering → GUI table / CSV export`

A separate topology path is:

`Host + Edge records → indexed directed graph → Dijkstra → movement-cost listing`

The algorithm library is independent of Win32 UI code. The Windows GUI is a thin presentation layer over the same engine used by the portable CLI.

## 5. Data structures

- `LogEvent`: typed record for a single event.
- `Alert`: rule result, source/target, evidence, score, and recommendation.
- `Host`, `HostEdge`: host inventory and directed weighted connections.
- `vector`: contiguous event and alert collections.
- `map` / `set`: grouping by source and distinct port tracking.
- priority queue: graph shortest-path and Huffman/greedy utilities.
- adjacency lists: Dijkstra/Prim graph utilities.

## 6. Detection rules and correctness reasoning

- Signature matching: each event is converted to uppercase text and checked against fixed patterns. A match produces an alert with the source event ID. The KMP matcher uses a prefix table to avoid rechecking already matched prefixes; it finds the same occurrences as the naive matcher.
- Failed-login correlation: events are time-sorted and grouped by source. A window of 60 seconds is examined; at least five failed-login events trigger a correlation alert.
- Port-scan correlation: connection/probe events are grouped by source and a 30-second interval. Six or more unique destination ports trigger an alert.
- Alert ranking: descending risk score, then timestamp tie-break. The heuristic is deterministic and explainable, but is not calibrated probability.
- Host-path analysis: Dijkstra is correct for non-negative directed edge costs; it does not prove a real attack route.

## 7. Complexity

Let N be number of events, P the number of signature patterns, L the average event-text length, A the number of alerts, V hosts, and E directed edges.

- Event sorting for correlation: O(N log N).
- Signature matching using KMP: O(P(NL + total pattern length)) for this direct per-event scan; the supplied signature catalogue is fixed and small.
- Source grouping via ordered maps adds O(N log N) bookkeeping.
- Alert sorting via Merge Sort: O(A log A), O(A) auxiliary memory.
- Dijkstra with adjacency lists and a binary heap: O((V+E) log V), O(V+E) storage.
- Event lookup uses a sorted ID list then Binary Search: O(N log N) to prepare plus O(log N) query in this helper; a persistent index could amortize preparation.

## 8. Test strategy

Unit tests cover representative algorithm outputs. Integration checks load/use synthetic events and assert that known signatures create alerts. Further manual tests should include malformed CSV rows, empty files, no matches, exactly threshold vs below-threshold windows, unreachable graph nodes, duplicate event IDs, and high-volume data.

## 9. Limitations / production strategy

This prototype is not a live SIEM. It uses deterministic synthetic records, a fixed signature list, illustrative scoring weights, and a hand-built graph. It does not collect telemetry, authenticate users, preserve tamper-resistant audit trails, enforce containment, or use trained anomaly models. A production system would need secure ingestion, normalized event schemas, asset inventory, configurable detection rules, deduplication, analyst workflow, access control, persistence, monitoring, incident playbooks, and extensive evaluation on labeled traffic.

## 10. Reduction mapping and complexity-class positioning

For each event message `T` and known signature `P`, signature detection is an exact substring-search instance: map the event record to its text field and map the rule to the pattern string. The mapping takes O(|T|+|P|) to assemble/normalize the input, and a reported match exists exactly when the original event contains the signature. This is a solution-preserving reduction from the product's per-event signature query to the standard pattern-matching problem. The decision version (“does any event contain this fixed signature?”) is solvable in polynomial time with KMP; this project does not claim the core detector is NP-hard. Exact optimization utilities such as bounded TSP are exponential in the worst case, so the application caps those demonstration instances and uses polynomial-time heuristics/rules for its operational path.

## 11. Complexity-class analysis

The operational pipeline is polynomial-time: CSV ingestion is linear in file size, pattern matching is polynomial (KMP is linear in text plus pattern length), correlation uses sorting plus linear window scans, alert ordering is O(A log A), and Dijkstra is O((V+E) log V). The algorithm library also demonstrates harder combinatorial optimization problems. The decision versions of 0/1 Knapsack and Subset Sum are NP-complete; bounded TSP is NP-hard and uses exponential subset dynamic programming. N-Queens is explored by exponential backtracking. The application constrains these exact demonstrations to small educational instances rather than placing them in the online detection pipeline.
