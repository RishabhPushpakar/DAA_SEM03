from docx import Document
from docx.shared import Inches, Pt, RGBColor
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.enum.table import WD_TABLE_ALIGNMENT, WD_CELL_VERTICAL_ALIGNMENT
from docx.enum.section import WD_SECTION
from docx.oxml import OxmlElement
from docx.oxml.ns import qn
from PIL import Image, ImageDraw, ImageFont
from pathlib import Path

ROOT=Path('/mnt/data/Cybersecurity_Log_Threat_Detection_Engine')
OUT=ROOT/'Project_Report_Cybersecurity_Log_Threat_Detection_Engine.docx'

# Make a clean architecture diagram for the report.
W,H=1500,350
im=Image.new('RGB',(W,H),'#0b1424'); d=ImageDraw.Draw(im)
font_path='/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf'
bold_path='/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf'
try:
    f=ImageFont.truetype(font_path,22); fb=ImageFont.truetype(bold_path,24); fs=ImageFont.truetype(font_path,17)
except:
    f=fb=fs=ImageFont.load_default()
nodes=[('CSV INPUT','Events / Hosts / Edges'),('VALIDATION','Typed records'),('DETECTION','KMP / other matchers'),('CORRELATION','Time-window rules'),('ALERT ENGINE','Risk + Merge Sort'),('OUTPUT','GUI / CSV / Benchmarks')]
x0=25; gap=24; bw=220; by=105; bh=145
for i,(head,desc) in enumerate(nodes):
    x=x0+i*(bw+gap)
    fill='#17354a' if i<5 else '#16423e'
    d.rounded_rectangle((x,by,x+bw,by+bh),radius=18,fill=fill,outline='#37c8b5' if i==5 else '#35516e',width=3)
    d.text((x+18,by+30),head,font=fb,fill='#54ddc8' if i!=5 else '#8ce2b0')
    # wrap descriptor
    words=desc.split(); line=''; yy=by+82
    for word in words:
        test=(line+' '+word).strip()
        if d.textbbox((0,0),test,font=fs)[2] > bw-32:
            d.text((x+18,yy),line,font=fs,fill='#c0cfdf'); yy+=28; line=word
        else: line=test
    if line:d.text((x+18,yy),line,font=fs,fill='#c0cfdf')
    if i<5:
        ax=x+bw+5; ay=by+bh//2
        d.line((ax,ay,ax+gap-10,ay),fill='#39cfbc',width=4)
        d.polygon([(ax+gap-10,ay),(ax+gap-19,ay-7),(ax+gap-19,ay+7)],fill='#39cfbc')
ARCH=ROOT/'docs'/'architecture_diagram.png'
im.save(ARCH)

doc=Document()
sec=doc.sections[0]
sec.top_margin=Inches(0.66);sec.bottom_margin=Inches(0.68);sec.left_margin=Inches(0.72);sec.right_margin=Inches(0.72)
sec.header_distance=Inches(0.3);sec.footer_distance=Inches(0.3)

# Palette
NAVY='152941'; TEAL='087F78'; LIGHT='EAF1F6'; PALE='F4F7FA'; GREY='526477'; WHITE='FFFFFF'; GOLD='BD7A12'

# Base styles
styles=doc.styles
styles['Normal'].font.name='Aptos'; styles['Normal']._element.rPr.rFonts.set(qn('w:eastAsia'),'Aptos'); styles['Normal'].font.size=Pt(9.2); styles['Normal'].font.color.rgb=RGBColor.from_string('243447')
styles['Normal'].paragraph_format.space_after=Pt(5);styles['Normal'].paragraph_format.line_spacing=1.12
for sty,sz,col in [('Title',28,NAVY),('Heading 1',18,NAVY),('Heading 2',12,TEAL),('Heading 3',10,GREY)]:
    s=styles[sty];s.font.name='Aptos Display' if sty in ['Title','Heading 1'] else 'Aptos';s._element.rPr.rFonts.set(qn('w:eastAsia'),s.font.name);s.font.size=Pt(sz);s.font.bold=True;s.font.color.rgb=RGBColor.from_string(col);s.paragraph_format.space_before=Pt(9);s.paragraph_format.space_after=Pt(5);s.paragraph_format.keep_with_next=True

# Header / footer
header=sec.header.paragraphs[0];header.alignment=WD_ALIGN_PARAGRAPH.RIGHT
r=header.add_run('CSEG3053  |  DESIGN AND ANALYSIS OF ALGORITHMS');r.font.size=Pt(8);r.font.bold=True;r.font.color.rgb=RGBColor.from_string(TEAL)
footer=sec.footer.paragraphs[0];footer.alignment=WD_ALIGN_PARAGRAPH.CENTER
rr=footer.add_run('PROJECT 03  •  CYBERSECURITY LOG THREAT DETECTION ENGINE     |     PAGE ');rr.font.size=Pt(8);rr.font.color.rgb=RGBColor.from_string(GREY)
fld=OxmlElement('w:fldSimple');fld.set(qn('w:instr'),'PAGE');footer._p.append(fld)

def shade(cell, fill):
    tcPr=cell._tc.get_or_add_tcPr();shd=OxmlElement('w:shd');shd.set(qn('w:fill'),fill);tcPr.append(shd)
def set_cell_text(cell, txt, bold=False, color='243447', size=8.5):
    cell.text='';p=cell.paragraphs[0];p.paragraph_format.space_after=Pt(1);p.paragraph_format.space_before=Pt(1)
    r=p.add_run(str(txt));r.bold=bold;r.font.name='Aptos';r.font.size=Pt(size);r.font.color.rgb=RGBColor.from_string(color)
    cell.vertical_alignment=WD_CELL_VERTICAL_ALIGNMENT.CENTER

def table(headers, rows, widths=None, fs=8.2):
    t=doc.add_table(rows=1, cols=len(headers));t.alignment=WD_TABLE_ALIGNMENT.CENTER;t.style='Table Grid'
    t.autofit=False
    for i,h in enumerate(headers):
        set_cell_text(t.rows[0].cells[i],h,True,WHITE,fs);shade(t.rows[0].cells[i],NAVY)
    for ri,row in enumerate(rows):
        cells=t.add_row().cells
        for i,v in enumerate(row):
            set_cell_text(cells[i],v,False,'243447',fs)
            if ri%2==1:shade(cells[i],PALE)
    if widths:
        for row in t.rows:
            for i,w in enumerate(widths): row.cells[i].width=Inches(w)
    doc.add_paragraph().paragraph_format.space_after=Pt(1)
    return t

def para(text, boldlead=None):
    p=doc.add_paragraph()
    if boldlead and text.startswith(boldlead):
        p.add_run(boldlead).bold=True;p.add_run(text[len(boldlead):])
    else:p.add_run(text)
    return p

def bullet(text):
    p=doc.add_paragraph(style='List Bullet');p.paragraph_format.space_after=Pt(2);p.add_run(text);return p

def code(text):
    p=doc.add_paragraph();p.paragraph_format.left_indent=Inches(0.18);p.paragraph_format.right_indent=Inches(0.12);p.paragraph_format.space_before=Pt(2);p.paragraph_format.space_after=Pt(6)
    r=p.add_run(text);r.font.name='Consolas';r.font.size=Pt(8);r.font.color.rgb=RGBColor.from_string('185A63')
    pPr=p._p.get_or_add_pPr();shd=OxmlElement('w:shd');shd.set(qn('w:fill'),'EEF4F6');pPr.append(shd)
    return p

# Page 1 — Cover
p=doc.add_paragraph();p.alignment=WD_ALIGN_PARAGRAPH.CENTER;p.paragraph_format.space_before=Pt(78)
r=p.add_run('DESIGN AND ANALYSIS OF ALGORITHMS');r.bold=True;r.font.size=Pt(13);r.font.color.rgb=RGBColor.from_string(TEAL)
p=doc.add_paragraph();p.alignment=WD_ALIGN_PARAGRAPH.CENTER;p.paragraph_format.space_before=Pt(30)
r=p.add_run('PROJECT 03');r.bold=True;r.font.size=Pt(15);r.font.color.rgb=RGBColor.from_string(GOLD)
p=doc.add_paragraph();p.alignment=WD_ALIGN_PARAGRAPH.CENTER;p.paragraph_format.space_before=Pt(10)
r=p.add_run('CYBERSECURITY LOG\nTHREAT DETECTION ENGINE');r.bold=True;r.font.size=Pt(28);r.font.color.rgb=RGBColor.from_string(NAVY)
p=doc.add_paragraph();p.alignment=WD_ALIGN_PARAGRAPH.CENTER;p.paragraph_format.space_before=Pt(18)
r=p.add_run('Offline security analytics prototype using C++17 and DAA algorithms');r.font.size=Pt(13);r.font.color.rgb=RGBColor.from_string(GREY)
p=doc.add_paragraph();p.alignment=WD_ALIGN_PARAGRAPH.CENTER;p.paragraph_format.space_before=Pt(44)
r=p.add_run('COURSE  CSEG3053\nIMPLEMENTATION  C++17\nINTERFACE  Native Windows GUI + portable CLI\nMODE  Individual student product\nPROJECT DURATION  8 Weeks (as specified in the project brief)');r.font.size=Pt(11);r.font.color.rgb=RGBColor.from_string('31465B')
p=doc.add_paragraph();p.alignment=WD_ALIGN_PARAGRAPH.CENTER;p.paragraph_format.space_before=Pt(55)
r=p.add_run('Student Name: ________________________________\nSAP ID: _______________________________________');r.font.size=Pt(10);r.font.color.rgb=RGBColor.from_string(GREY)
p=doc.add_paragraph();p.alignment=WD_ALIGN_PARAGRAPH.CENTER;p.paragraph_format.space_before=Pt(30)
r=p.add_run('ACADEMIC PROJECT REPORT');r.bold=True;r.font.size=Pt(9);r.font.color.rgb=RGBColor.from_string(TEAL)

doc.add_page_break()
# Page 2 overview

doc.add_heading('Abstract',level=1)
para('This project implements an offline cybersecurity log analytics prototype. It loads structured synthetic event records, searches event text for known suspicious indicators, correlates repeated activity inside time windows, produces explainable alerts, prioritizes those alerts, and analyses a simplified directed host graph. The operational workflow uses string matching, sorting, searching and Dijkstra shortest paths. A reusable DAA library also contains the wider set of algorithms listed in the project brief, including greedy, dynamic-programming, backtracking, branch-and-bound, flow, matching, matrix and number-theory routines.')
para('The application is written in C++17. The Windows edition uses native Win32 controls and requires no third-party GUI toolkit. A portable CLI build shares the same engine and algorithm library. All supplied datasets are synthetic; the project does not capture live network traffic or perform automatic containment.')

doc.add_heading('1. Problem Definition',level=1)
para('Security devices and servers generate many event records, including logins, network connections, application requests and process alerts. An individual event may be routine, while a sequence of related events can indicate suspicious behaviour. Manual inspection makes it difficult to consistently search, correlate and prioritize such records.')
para('Core problem statement: design an offline application that accepts structured event logs, detects known suspicious text signatures, correlates selected event patterns by source and time, ranks resulting alerts with a transparent rule-based score, and provides graph-path and algorithm-performance analysis.')

doc.add_heading('2. Target User, Objectives and Success Criteria',level=1)
para('Target user: a student security analyst or SOC trainee who needs to inspect a local synthetic dataset and understand why the engine raised an alert.')
for x in [
    'Load and validate CSV event records and host-topology files.',
    'Detect known signatures with Naive, Rabin–Karp, finite-automaton and KMP matching.',
    'Correlate repeated failed authentication and distinct-port connection bursts.',
    'Produce alerts with rule IDs, evidence event IDs, recommended actions and a risk-priority score.',
    'Sort and retrieve records using Merge Sort, Quick Sort and Binary Search.',
    'Compute directed host movement-cost paths using Dijkstra.',
    'Benchmark alternate implementations on identical input and export CSV results.',
    'Provide a reusable DAA library and automated correctness tests.'
]: bullet(x)

doc.add_page_break()
# Page 3 architecture

doc.add_heading('3. System Architecture and Workflow',level=1)
para('The application is divided into a user-interface layer, a CSV and validation layer, a threat-detection engine, a reusable algorithm library, and output/reporting functions. The Windows GUI is intentionally thin: it invokes the same engine functions used by the CLI.')
p=doc.add_paragraph();p.alignment=WD_ALIGN_PARAGRAPH.CENTER
p.add_run().add_picture(str(ARCH),width=Inches(6.95))
p=doc.add_paragraph('Figure 1. Processing pipeline from local CSV files to explainable alerts and output reports.');p.alignment=WD_ALIGN_PARAGRAPH.CENTER;p.runs[0].italic=True;p.runs[0].font.size=Pt(8);p.runs[0].font.color.rgb=RGBColor.from_string(GREY)

doc.add_heading('3.1 Main Execution Workflow',level=2)
for x in [
    'Select a scenario (mixed demonstration, normal operation, capacity shock, or large-data stress).',
    'Load event, host and directed-edge CSV files; validate column count and numeric ranges.',
    'Represent each event as a LogEvent record and scan the type/message text for signatures.',
    'Sort events by timestamp and apply source-based time-window correlation rules.',
    'Create Alert records, compute a risk score, and order alerts by descending risk.',
    'Use Dijkstra to calculate minimum abstract movement cost from a selected host.',
    'Run comparison benchmarks and export alerts/benchmarks as CSV files.'
]: bullet(x)

doc.add_heading('3.2 Main Data Models',level=2)
table(['Record','Important fields','Purpose'],[
    ('LogEvent','event ID, timestamp, source/destination host, port, severity, type, message','One observed or simulated event.'),
    ('Alert','alert ID, category, rule, source/target, severity, count, risk, evidence IDs, recommendation','One explainable detection result.'),
    ('Host','host ID, host name, critical-asset flag','Host inventory for the example network.'),
    ('HostEdge','from host, to host, movement cost','Directed weighted edge used by Dijkstra.')
],[1.0,3.0,2.9],8)

doc.add_page_break()
# Page 4 detection

doc.add_heading('4. Threat Detection and Alert Prioritization',level=1)
para('The detector scans a normalized uppercase string formed from the event type and message. The same signature catalogue can be evaluated using four interchangeable pattern-matching implementations. To avoid duplicate alerts when two aliases from one rule match the same event, the engine emits at most one alert per event ID and rule ID.')

doc.add_heading('4.1 Signature Rules',level=2)
table(['Rule','Trigger pattern','Recommended response'],[
    ('SIG-001','SQL_INJECTION or UNION SELECT','Block the request and inspect application input handling.'),
    ('SIG-002','OR 1=1','Reject the request and review authentication controls.'),
    ('SIG-003','PORT_SCAN','Rate-limit the source and inspect exposed services.'),
    ('SIG-004','SUSPICIOUS_POWERSHELL','Isolate the endpoint pending process inspection.'),
    ('SIG-005','MALWARE','Quarantine the affected host and preserve evidence.'),
    ('SIG-006','PRIVILEGE_ESCALATION','Revoke unexpected privilege changes and audit the account.'),
    ('SIG-007','DATA_EXFILTRATION','Review outbound transfer and restrict the destination.')
],[0.8,2.25,3.85],8)

doc.add_heading('4.2 Event Correlation Rules',level=2)
table(['Correlation rule','Condition','Output'],[
    ('COR-001 — Failed login burst','At least 5 failed-login events from the same source within 60 seconds.','Brute-force login pattern alert with all contributing event IDs.'),
    ('COR-002 — Port scan pattern','At least 6 distinct destination ports from the same source within 30 seconds.','Port-scan behaviour alert with source and observed port count.')
],[1.45,2.8,2.65],8)

doc.add_heading('4.3 Risk-Priority Heuristic',level=2)
code('Risk = 10 × severity + 5 × min(event_count, 10) + critical_asset_bonus')
para('Severity is an integer from 1 to 5. The critical-asset bonus is 20 when the destination host is one of the critical assets in the supplied demonstration topology. The score is used only to order analyst attention. It is not a probability, a calibrated model, or proof that a compromise occurred.')

doc.add_heading('4.4 Dijkstra Host Analysis',level=2)
para('Hosts are vertices and directed HostEdge records carry non-negative movement costs. Dijkstra is run from a selected source host and returns a minimum-cost value for every reachable host. These costs are abstract demonstration weights. They do not prove that a real exploit route exists.')

doc.add_page_break()
# Page 5 algorithm mapping

doc.add_heading('5. DAA Algorithm Mapping',level=1)
para('The project separates the algorithms that directly support the security workflow from the broader reusable DAA library. The operational core is event ingestion, signature matching, time-window correlation, alert ordering/search and Dijkstra path analysis. Additional syllabus implementations are provided as utilities and exercised by tests or the Algorithm Lab; they are not all production security features.')

doc.add_heading('5.1 Sorting, Searching and Divide-and-Conquer',level=2)
table(['Algorithm','Project mapping / implementation','Time complexity'],[
    ('Merge Sort','Sort alerts by risk; generic integer sorter.','O(n log n)'),
    ('Quick Sort','Alternative sorter and benchmark comparison; median-of-three pivot.','Average O(n log n), worst O(n²)'),
    ('Iterative Binary Search','Search sorted event-ID index.','O(log n)'),
    ('Recursive Binary Search','Recursive alternative.','O(log n)'),
    ('Maximum subarray','Divide-and-conquer interval sum utility.','O(n log n)'),
    ('Fast powering','Exponentiation by squaring; optional modulus.','O(log e)'),
    ('Celebrity','Candidate elimination and verification.','O(n)'),
    ('Classical / Strassen matrix multiplication','Comparison of conventional and recursive square-matrix multiplication.','O(n³) / O(n^log₂7)')
],[1.35,3.9,1.65],7.7)

doc.add_heading('5.2 Greedy and Graph Algorithms',level=2)
table(['Algorithm','Implementation','Time complexity'],[
    ('Activity selection','Earliest-finish-time interval selection.','O(n log n)'),
    ('Interval partitioning','Min-heap of room finish times.','O(n log n)'),
    ('Huffman coding','Priority-queue tree from symbol frequencies.','O(k log k)'),
    ('Dijkstra','Directed, non-negative weighted host graph.','O((V+E) log V)'),
    ('Prim / Kruskal','Minimum spanning tree utilities.','O(E log V) / O(E log E)'),
    ('Bellman–Ford / Floyd–Warshall','Single-source with negative-edge support / all-pairs shortest paths.','O(VE) / O(V³)')
],[1.35,3.9,1.65],7.7)

doc.add_page_break()
# Page 6 algorithm mapping continued + complexity class

doc.add_heading('5.3 Dynamic Programming, Backtracking and Network Algorithms',level=2)
table(['Algorithm','Implementation / constraint','Time complexity'],[
    ('0/1 Knapsack','One-dimensional capacity DP.','O(nW)'),
    ('Matrix-chain multiplication','Interval DP for minimum scalar multiplications.','O(n³)'),
    ('LCS','Two-row longest-common-subsequence DP.','O(mn)'),
    ('Optimal BST','Successful-frequency interval DP.','O(n³)'),
    ('Bounded TSP','Held–Karp subset DP; n ≤ 15.','O(n²2^n)'),
    ('N-Queens','Backtracking with column and diagonal masks; n ≤ 14.','O(n!) upper bound'),
    ('Subset Sum','1D DP and separate include/exclude backtracking implementation.','O(nT) / O(2^n)'),
    ('Branch and Bound','FIFO, LIFO and least-cost (negative fractional upper-bound) traversal for exact 0/1 knapsack.','Exponential worst case'),
    ('Ford–Fulkerson','BFS augmenting-path (Edmonds–Karp) variant.','O(VE²)'),
    ('Bipartite matching','DFS augmenting-path assignment.','O(VE)'),
    ('Chinese Remainder Theorem','Generalized CRT with consistency and overflow checks.','O(k log M) arithmetic operations'),
    ('String matching','Naive, Rabin–Karp, finite automaton, KMP.','O(nm) / expected O(n+m) / O(256m+n) / O(n+m)')
],[1.35,3.9,1.65],7.4)

doc.add_heading('6. Complexity-Class Positioning and Reduction Mapping',level=1)
para('The operational pipeline is polynomial-time: CSV ingestion is linear in file size; KMP matching is linear in text plus pattern length; time-window correlation follows sorting plus scanning; alert sorting is O(A log A); and Dijkstra is O((V+E) log V).')
para('Reduction mapping: for each event message T and known signature P, map the event record to its text field and the detection rule to the pattern string. The mapping is linear in |T|+|P| and preserves the answer: a signature is reported if and only if P occurs in T. Therefore, the per-event detector reduces to the standard exact pattern-matching problem. The decision form “does any event contain this signature?” is solvable in polynomial time by KMP. The project does not claim the core detector is NP-hard.')
para('The reusable library also demonstrates hard combinatorial optimization: decision versions of 0/1 Knapsack and Subset Sum are NP-complete; TSP is NP-hard; N-Queens is explored through exponential backtracking. Those exact demonstrations are restricted to small inputs and are not placed in the operational log-processing path.')

doc.add_page_break()
# Page 7 evaluation results

doc.add_heading('7. Demonstration Scenarios and Empirical Results',level=1)
para('Three deterministic synthetic datasets are included to satisfy the normal-operation, capacity-shock and large-data stress demonstration requirement.')
table(['Scenario','Dataset','Input size','Detected alerts','Expected observation'],[
    ('Normal operation','scenario_normal.csv','100 events','0','Routine events do not match the configured rules.'),
    ('Capacity shock','scenario_shock.csv','58 events','5','Failed-login burst, port scan and three signature indicators.'),
    ('Large-data stress','stress_logs.csv','10,000 events','47','The detector handles a larger event volume and flags injected signature rows.')
],[1.2,1.5,0.9,0.9,2.4],7.8)

doc.add_heading('7.1 Large-Data Pattern-Matching Benchmark',level=2)
para('The following values are one wall-clock sample run on the development container for 10,000 events. Each matcher is run three times on the identical combined event text and SQL_INJECTION pattern. The number of matching positions was checked against the naive reference.')
table(['Matcher','Elapsed time','Estimated auxiliary memory','Result check'],[
    ('Naive','1.84 ms','0 bytes','141 matches; reference'),
    ('Rabin–Karp','13.11 ms','24 bytes','Same match positions'),
    ('Finite Automaton','3.68 ms','14,336 bytes','Same match positions'),
    ('KMP','1.94 ms','56 bytes','Same match positions')
],[1.25,1.1,1.75,2.8],8)

doc.add_heading('7.2 Large-Data Sorting Benchmark',level=2)
table(['Sorter','Elapsed time','Estimated auxiliary memory','Result check'],[
    ('Merge Sort','0.44 ms','40,000 bytes','Sorted output validated'),
    ('Quick Sort','0.27 ms','60 bytes (balanced-depth estimate)','Sorted output validated')
],[1.25,1.1,1.75,2.8],8)
para('The reported time is machine-, compiler-, and workload-dependent and should be re-measured on the evaluation machine. Memory figures are algorithmic workspace estimates, not measured process RSS. Naive matching and Rabin–Karp use constant auxiliary workspace excluding the output match list; KMP stores a prefix table; finite automaton matching stores a 256-character transition table per pattern. Merge Sort uses an O(n) temporary array. Quick Sort recursion is typically O(log n), but can be O(n) in the worst case.')

doc.add_heading('7.3 Correctness and Test Evidence',level=2)
para('The automated test target passed in both Make and CMake builds. It checks sorting/searching, divide-and-conquer, greedy, graph, dynamic-programming, backtracking, branch-and-bound, flow, matching, CRT, classical and recursive Strassen matrix multiplication, and all four pattern matchers. Integration tests validate CSV loading and rejection, all three scenario datasets, event detection and host-path analysis.')

doc.add_page_break()
# Page 8 usage and limitations

doc.add_heading('8. Build, Execution and Demonstration Workflow',level=1)
doc.add_heading('8.1 Windows Desktop Build',level=2)
for x in [
    'Install MinGW-w64 GCC with C++17 support and add the compiler bin directory to PATH.',
    'Extract the complete project ZIP and open the project root in VS Code.',
    'Run build_windows.bat from the project root. It compiles the Win32 desktop application and links the Windows common-controls library.',
    'Choose a scenario in the application and click Load, then Detect Threats.',
    'Use Sort by Risk, Dijkstra Paths, Benchmarks, Export CSV and DAA Algorithm Lab during the demonstration.'
]: bullet(x)
para('The Win32 GUI source is included but could not be launched in this Linux container. The portable CLI, core engine, Make/CMake builds and tests were compiled and run here.')

doc.add_heading('8.2 Portable CLI Build',level=2)
code('make\n./CyberLogEngine\nmake test\n\n# Or use CMake\ncmake -S . -B build\ncmake --build build -j\nctest --test-dir build --output-on-failure')

doc.add_heading('8.3 Suggested Eight-Minute Demo',level=2)
table(['Time','Demonstration'],[
    ('0:00–0:45','Problem, user and project objective.'),
    ('0:45–1:45','Architecture, data structures and CSV inputs.'),
    ('1:45–3:45','Load normal, capacity-shock and stress scenarios; show detection and evidence.'),
    ('3:45–5:15','Explain KMP, correlation windows, Merge Sort and Dijkstra.'),
    ('5:15–6:45','Show benchmark CSV and compare algorithms on identical data.'),
    ('6:45–8:00','Testing evidence, limitations and future improvements.')
],[1.1,5.9],8)

doc.add_heading('9. Limitations and Production Strategy',level=1)
for x in [
    'Synthetic CSV input only; no live network or endpoint telemetry collection.',
    'Fixed signature patterns and thresholds can produce false positives and false negatives.',
    'Risk weights are illustrative and are not calibrated against labelled incidents.',
    'No automated firewall blocking, account disabling or endpoint isolation is performed.',
    'The topology graph uses abstract directed costs and does not establish a real attack path.'
]: bullet(x)
para('A production system would add authenticated ingestion, configurable rules, indexed storage, asset inventory, event deduplication, role-based access, audit trails, calibrated scoring and human-approved response playbooks.')

doc.add_heading('10. Conclusion',level=1)
para('The Cybersecurity Log Threat Detection Engine applies DAA to offline security-log screening through exact string matching, time-window correlation, alert ranking and graph analysis. Deterministic scenarios, benchmark comparisons and a tested reusable algorithm library make its behaviour traceable. It remains an educational prototype with explicit assumptions and limitations.')

# Keep tables from splitting rows across pages when possible.
for t in doc.tables:
    for row in t.rows:
        trPr=row._tr.get_or_add_trPr();cant=OxmlElement('w:cantSplit');trPr.append(cant)

# Save
doc.save(OUT)
print(OUT)
