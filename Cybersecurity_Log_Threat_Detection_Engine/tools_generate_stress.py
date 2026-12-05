#!/usr/bin/env python3
"""Generate deterministic synthetic security logs for benchmark sizes."""
import csv, sys
from pathlib import Path
n = int(sys.argv[1]) if len(sys.argv) > 1 else 10000
out = Path(sys.argv[2]) if len(sys.argv) > 2 else Path('data/stress_logs.csv')
if n < 1:
    raise SystemExit('number of records must be positive')
out.parent.mkdir(parents=True, exist_ok=True)
with out.open('w', newline='', encoding='utf-8') as f:
    w = csv.writer(f)
    w.writerow(['event_id','timestamp','source_host','destination_host','destination_port','severity','event_type','message'])
    for i in range(n):
        # Inject a deterministic incident every 97 rows to make the dataset non-trivial.
        if i % 97 == 0:
            row = [200000+i, 1800000000+i, 7, 2, 443, 3, 'LOGIN_FAILED', 'LOGIN_FAILED invalid password for test account']
        elif i % 211 == 0:
            row = [200000+i, 1800000000+i, 1, 3, 5432, 5, 'WEB_REQUEST', 'SQL_INJECTION pattern UNION SELECT']
        else:
            row = [200000+i, 1800000000+i, 1+(i%8), 2+(i%3), [443,445,5432,8080][i%4], 1+(i%2), 'LOGIN_SUCCESS', 'Routine synthetic authenticated request']
        w.writerow(row)
print(f'Wrote {n} synthetic events to {out}')
