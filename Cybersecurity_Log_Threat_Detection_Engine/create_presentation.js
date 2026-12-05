const pptxgen = require('pptxgenjs');
const pptx = new pptxgen();
pptx.layout = 'LAYOUT_WIDE';
pptx.author = 'Student Project';
pptx.subject = 'Design and Analysis of Algorithms project';
pptx.title = 'Cybersecurity Log Threat Detection Engine';
pptx.company = 'CSEG3053 - DAA';
pptx.lang = 'en-IN';
pptx.theme = {
  headFontFace: 'Aptos Display', bodyFontFace: 'Aptos', lang: 'en-IN'
};
pptx.defineSlideMaster({
  title: 'DARK', background: { color: '0B1424' },
  objects: [
    { line: { x: 0.45, y: 7.12, w: 12.42, h: 0, line: { color: '24364F', width: 1 } } },
    { text: { text: 'CSEG3053  |  DESIGN AND ANALYSIS OF ALGORITHMS', options: { x: 0.5, y: 7.16, w: 8.4, h: 0.18, fontFace: 'Aptos', fontSize: 8, color: '92A4BC', margin: 0 } } },
    { text: { text: 'PROJECT 03', options: { x: 11.2, y: 7.16, w: 1.65, h: 0.18, fontFace: 'Aptos', fontSize: 8, color: '92A4BC', align: 'right', margin: 0 } } }
  ],
  slideNumber: { x: 12.55, y: 0.22, color: '8295AD', fontFace: 'Aptos', fontSize: 9 }
});
const C = { bg:'0B1424', panel:'132238', panel2:'172B43', teal:'35D0BA', blue:'6EA8FF', white:'F4F7FB', muted:'AAB8CA', amber:'F6B95C', red:'F07878', green:'7AD6A0', line:'2B405A' };
function text(slide, s, x,y,w,h, opts={}) {
  slide.addText(s,{x,y,w,h,fontFace:opts.fontFace||'Aptos',fontSize:opts.fontSize||16,color:opts.color||C.white,bold:!!opts.bold,margin:opts.margin===undefined?0.04:opts.margin,breakLine: false,fit:'shrink',valign:opts.valign||'mid',align:opts.align||'left',paraSpaceAfterPt:opts.paraSpaceAfterPt||0,bullet:opts.bullet,transparency:opts.transparency||0,italic:!!opts.italic,underline:!!opts.underline, ...opts.extra});
}
function rect(slide,x,y,w,h,fill=C.panel,line=C.line,r=0.12){slide.addShape(pptx.ShapeType.roundRect,{x,y,w,h,rectRadius:r,fill:{color:fill},line:{color:line,width:1},radius:r});}
function pill(slide,s,x,y,w,fill='183A4A',color=C.teal){slide.addShape(pptx.ShapeType.roundRect,{x,y,w,h:0.28,rectRadius:0.12,fill:{color:fill},line:{color:fill,width:0.2}});text(slide,s,x+0.04,y+0.01,w-0.08,0.24,{fontSize:9,bold:true,color,align:'center'});}
function title(slide,kicker,heading,sub){pill(slide,kicker.toUpperCase(),0.58,0.42,1.55);text(slide,heading,0.58,0.83,11.8,0.52,{fontSize:27,bold:true});if(sub)text(slide,sub,0.6,1.39,11.8,0.32,{fontSize:12,color:C.muted});}
function bullet(slide, s, x,y,w, color=C.teal, fs=14){slide.addShape(pptx.ShapeType.ellipse,{x,y:y+0.10,w:0.09,h:0.09,fill:{color},line:{color,width:0.2}});text(slide,s,x+0.2,y,w-0.2,0.38,{fontSize:fs,color:C.white,valign:'top'});}
function cell(slide,s,x,y,w,h,head=false,align='left'){text(slide,s,x+0.08,y+0.02,w-0.16,h-0.04,{fontSize:head?10:10,color:head?C.teal:C.white,bold:head,align,valign:'mid'});}

// 1 — Cover
{
  const s=pptx.addSlide('DARK');
  s.addShape(pptx.ShapeType.rect,{x:0,y:0,w:13.333,h:7.5,fill:{color:C.bg},line:{color:C.bg}});
  s.addShape(pptx.ShapeType.arc,{x:8.3,y:-0.4,w:5.5,h:5.5,adjustPoint:0.3,line:{color:'1D4254',width:1.4,transparency:20},fill:{color:C.bg,transparency:100},rotate:20});
  s.addShape(pptx.ShapeType.arc,{x:9.2,y:0.2,w:4.0,h:4.0,line:{color:'286A6A',width:2,transparency:18},fill:{color:C.bg,transparency:100},rotate:70});
  pill(s,'PROJECT 03',0.78,0.72,1.42);
  text(s,'CYBERSECURITY LOG',0.78,1.56,8.0,0.67,{fontSize:34,bold:true});
  text(s,'THREAT DETECTION ENGINE',0.78,2.20,9.3,0.72,{fontSize:34,bold:true,color:C.teal});
  text(s,'An offline security analytics prototype built with C++17 and Design & Analysis of Algorithms.',0.82,3.15,7.35,0.7,{fontSize:18,color:C.muted,valign:'top'});
  rect(s,0.82,4.35,5.65,1.05,'13243A','234660');
  text(s,'C++17  •  Native Windows GUI  •  CSV ingestion  •  DAA library',1.04,4.58,5.2,0.45,{fontSize:13,bold:true,color:C.white});
  pill(s,'OFFLINE-FIRST',0.82,5.72,1.52,'173A39',C.green);
  pill(s,'EXPLAINABLE ALERTS',2.48,5.72,2.05,'183A4A',C.teal);
  pill(s,'ALGORITHM BENCHMARKS',4.68,5.72,2.18,'2E2D42',C.blue);
  text(s,'CSEG3053  |  Design and Analysis of Algorithms',0.82,6.62,6.6,0.26,{fontSize:11,color:C.muted});
  text(s,'Project demonstration',9.1,6.62,3.3,0.26,{fontSize:11,color:C.muted,align:'right'});
}
// 2 — Need and objective
{
  const s=pptx.addSlide('DARK'); title(s,'01  Problem','Why a log threat detection engine?','The project turns raw security records into traceable, prioritized findings.');
  rect(s,0.58,1.95,5.85,4.55); text(s,'THE PROBLEM',0.86,2.22,2.0,0.3,{fontSize:12,bold:true,color:C.amber});
  bullet(s,'Systems generate many separate event records: logins, requests, connections and process activity.',0.9,2.78,5.0,C.amber,14);
  bullet(s,'A single event may be harmless; a burst or sequence can reveal suspicious behaviour.',0.9,3.63,5.0,C.amber,14);
  bullet(s,'Manual inspection makes correlation, prioritization and repeatable comparison difficult.',0.9,4.48,5.0,C.amber,14);
  text(s,'Target user: a student security analyst / SOC trainee reviewing offline event data.',0.9,5.68,4.9,0.58,{fontSize:12,color:C.muted,valign:'top'});
  rect(s,6.72,1.95,6.03,4.55,'102A31','23534F'); text(s,'PROJECT OBJECTIVE',7.0,2.22,2.6,0.3,{fontSize:12,bold:true,color:C.teal});
  const nodes=[['INGEST','Validated CSV events'],['DETECT','Known text signatures'],['CORRELATE','Time-window patterns'],['PRIORITIZE','Risk score + sort'],['ANALYZE','Host graph paths']];
  nodes.forEach((n,i)=>{const yy=2.72+i*0.63;rect(s,7.02,yy,5.28,0.48,i===4?'16423E':'17374A',i===4?'286F66':'28546A');text(s,n[0],7.22,yy+0.06,1.18,0.28,{fontSize:10,bold:true,color:C.teal});text(s,n[1],8.5,yy+0.06,3.52,0.28,{fontSize:12,color:C.white});});
  text(s,'Output: explainable alerts, CSV reports, graph costs and reproducible benchmark measurements.',7.05,5.98,5.18,0.4,{fontSize:12,color:C.muted,valign:'top'});
}
// 3 — Architecture
{
  const s=pptx.addSlide('DARK'); title(s,'02  Architecture','A modular pipeline with separate algorithm services','The UI is a presentation layer; the detection and DAA code are reusable C++ modules.');
  const steps=[['01','CSV INPUT','events / hosts / edges'],['02','VALIDATION','typed records + checks'],['03','DETECTION','KMP / other matchers'],['04','CORRELATION','source + time windows'],['05','ALERT ENGINE','risk + Merge Sort'],['06','OUTPUT','GUI / CSV / benchmarks']];
  const x0=0.55, y=2.25, w=1.82, gap=0.27;
  steps.forEach((a,i)=>{let x=x0+i*(w+gap);rect(s,x,y,w,1.33,i===5?'173B37':'152940',i===5?'286F66':C.line);pill(s,a[0],x+0.14,y+0.12,0.45,'203C51',C.blue);text(s,a[1],x+0.14,y+0.56,w-0.28,0.25,{fontSize:12,bold:true,color:i===5?C.green:C.teal});text(s,a[2],x+0.14,y+0.88,w-0.28,0.28,{fontSize:9,color:C.muted});if(i<5){s.addShape(pptx.ShapeType.chevron,{x:x+w+0.025,y:y+0.53,w:0.20,h:0.27,fill:{color:C.teal},line:{color:C.teal,width:0.5}});}});
  rect(s,0.58,4.15,5.95,1.85,'13243A','28415A');text(s,'CORE RECORDS',0.86,4.4,1.75,0.27,{fontSize:11,bold:true,color:C.blue});
  text(s,'LogEvent  •  Alert  •  Host  •  HostEdge',0.86,4.91,5.15,0.38,{fontSize:17,bold:true});text(s,'Vectors, maps / sets, adjacency lists and priority queues.',0.86,5.43,5.1,0.3,{fontSize:11,color:C.muted});
  rect(s,6.78,4.15,5.98,1.85,'132D2C','28645C');text(s,'GRAPH PATH MODULE',7.06,4.4,2.5,0.27,{fontSize:11,bold:true,color:C.green});
  text(s,'Host + directed weighted edges → Dijkstra',7.06,4.91,5.3,0.38,{fontSize:16,bold:true});text(s,'Movement-cost illustration only; it does not prove a real exploit path.',7.06,5.43,5.2,0.3,{fontSize:11,color:C.muted});
  text(s,'One codebase supports a native Windows GUI and a portable command-line build.',0.72,6.35,11.8,0.28,{fontSize:12,color:C.muted,align:'center'});
}
// 4 — Threat rules
{
  const s=pptx.addSlide('DARK'); title(s,'03  Detection','Signatures plus event correlation','The engine explains which event IDs and rule caused each alert.');
  rect(s,0.58,1.95,6.05,4.62);text(s,'SIGNATURE RULES',0.86,2.2,2.4,0.26,{fontSize:12,bold:true,color:C.teal});
  const sig=[['SIG-001','SQL_INJECTION / UNION SELECT'],['SIG-002','OR 1=1 authentication bypass'],['SIG-004','SUSPICIOUS_POWERSHELL'],['SIG-005','MALWARE indicator'],['SIG-006','PRIVILEGE_ESCALATION'],['SIG-007','DATA_EXFILTRATION']];
  sig.forEach((a,i)=>{let yy=2.65+i*0.48;text(s,a[0],0.9,yy,0.9,0.28,{fontSize:10,bold:true,color:C.blue});text(s,a[1],1.9,yy,4.25,0.28,{fontSize:11,color:C.white});});
  text(s,'Four interchangeable text searchers: Naive, Rabin–Karp, Finite Automaton and KMP.',0.9,5.76,5.3,0.48,{fontSize:11,color:C.muted,valign:'top'});
  rect(s,6.9,1.95,5.85,2.15,'312A1E','6F5430');text(s,'COR-001  |  BRUTE-FORCE PATTERN',7.18,2.2,5.1,0.26,{fontSize:12,bold:true,color:C.amber});
  text(s,'≥ 5 failed logins from one source within 60 seconds',7.18,2.75,5.1,0.45,{fontSize:16,bold:true});text(s,'Evidence: event IDs + source host + time window',7.18,3.36,5.1,0.28,{fontSize:11,color:C.muted});
  rect(s,6.9,4.35,5.85,2.22,'172A3B','315A75');text(s,'COR-002  |  PORT-SCAN PATTERN',7.18,4.6,5.1,0.26,{fontSize:12,bold:true,color:C.blue});
  text(s,'≥ 6 distinct destination ports from one source within 30 seconds',7.18,5.15,5.1,0.5,{fontSize:15,bold:true});text(s,'Evidence: unique port count + related events',7.18,5.86,5.1,0.28,{fontSize:11,color:C.muted});
  text(s,'Risk score = 10 × severity + 5 × min(event count, 10) + 20 for critical asset destination. It is a prioritization heuristic, not an attack probability.',0.72,6.75,11.8,0.28,{fontSize:9,color:C.muted,align:'center'});
}
// 5 — DAA map
{
  const s=pptx.addSlide('DARK'); title(s,'04  DAA mapping','The algorithms are mapped to concrete operations','The operational workflow uses a focused subset; the remaining syllabus algorithms are in the reusable lab library.');
  const cols=[
    {x:0.58,head:'CORE PRODUCT',color:C.teal,items:['KMP / Naive / Rabin–Karp / FA','Merge Sort + Quick Sort','Iterative + recursive Binary Search','Dijkstra shortest paths']},
    {x:3.75,head:'GREEDY + GRAPHS',color:C.blue,items:['Activity selection + interval partitioning','Huffman coding','Prim + Kruskal MST','Bellman–Ford + Floyd–Warshall']},
    {x:6.92,head:'DP + BACKTRACKING',color:C.amber,items:['0/1 Knapsack + Matrix Chain','LCS + Optimal BST + bounded TSP','N-Queens + Subset Sum','FIFO / LIFO / least-cost B&B']},
    {x:10.09,head:'NETWORK + MATH',color:C.green,items:['Ford–Fulkerson max flow','Maximum bipartite matching','Chinese Remainder Theorem','Max-subarray / fast power / celebrity','Classical + Strassen matrices']}
  ];
  cols.forEach((c,i)=>{rect(s,c.x,2.02,2.7,4.55,'13243A','2A4058');text(s,c.head,c.x+0.18,2.28,2.34,0.32,{fontSize:11,bold:true,color:c.color});c.items.forEach((it,j)=>{let yy=2.95+j*0.63;slideBulletMini(s,it,c.x+0.2,yy,2.3,c.color);});});
  text(s,'Algorithm implementations are in include/algorithms.hpp and src/algorithms.cpp; tests exercise representative outputs.',0.78,6.76,11.6,0.2,{fontSize:9,color:C.muted,align:'center'});
}
function slideBulletMini(s,txt,x,y,w,color){s.addShape(pptx.ShapeType.ellipse,{x,y:y+0.1,w:0.07,h:0.07,fill:{color},line:{color,width:0.2}});text(s,txt,x+0.15,y,w-0.15,0.48,{fontSize:10,color:C.white,valign:'top'});}
// 6 — GUI workflow schematic
{
  const s=pptx.addSlide('DARK'); title(s,'05  Desktop interface','A purpose-built Windows GUI for the live demo','Native Win32 controls; the same engine can also run in a portable CLI.');
  rect(s,0.58,1.88,12.16,4.78,'0E1B2C','45627D');
  s.addShape(pptx.ShapeType.rect,{x:0.58,y:1.88,w:12.16,h:0.42,fill:{color:'1A3048'},line:{color:'1A3048'}});
  text(s,'Cybersecurity Log Threat Detection Engine',0.82,1.96,6.0,0.22,{fontSize:11,bold:true,color:C.white});
  text(s,'Scenario:',0.82,2.48,0.72,0.22,{fontSize:9,color:C.muted});
  rect(s,1.58,2.42,2.03,0.34,'1A2E43','39546D');text(s,'Capacity shock  ▾',1.72,2.48,1.72,0.18,{fontSize:9,color:C.white});
  const btns=[['Load',3.82,0.64],['Detect Threats',4.55,1.22],['Sort by Risk',5.86,1.13],['Dijkstra Paths',7.07,1.18],['Benchmarks',8.33,1.04],['Export CSV',9.45,1.0],['DAA Algorithm Lab',10.53,1.74]];
  btns.forEach((b,i)=>{rect(s,b[1],2.4,b[2],0.38,i===1?'16463F':'20364C',i===1?'2E887B':'3A5671');text(s,b[0],b[1]+0.04,2.47,b[2]-0.08,0.19,{fontSize:8.5,bold:i===1,color:i===1?C.teal:C.white,align:'center'});});
  text(s,'Scenario: Capacity shock | 58 events loaded | 5 explainable alerts',0.84,2.96,10.7,0.24,{fontSize:9,color:C.muted});
  const x=0.82,y=3.32, widths=[0.52,1.08,0.6,0.6,2.2,0.68,5.67], labels=['ID','Timestamp','Source','Target','Event / Alert','Risk','Message / Evidence'];
  let xx=x;labels.forEach((h,i)=>{s.addShape(pptx.ShapeType.rect,{x:xx,y,w:widths[i],h:0.38,fill:{color:'203A55'},line:{color:'35536E',width:0.5}});cell(s,h,xx,y,widths[i],0.38,true);xx+=widths[i];});
  const rows=[['5','1702001214','5','2','Port-scan behaviour','100','8 distinct destination ports within 30 seconds'],['4','1702001036','7','2','Brute-force pattern','95','7 failed logins from source 7 inside 60 seconds'],['1','1702001300','1','3','SQL injection attempt','75','Event 310140: UNION SELECT ...'],['2','1702001310','6','3','Malware indicator','75','Event 310141: MALWARE signature matched']];
  rows.forEach((r,j)=>{let yy=y+0.38+j*0.48,xxx=x;r.forEach((v,i)=>{s.addShape(pptx.ShapeType.rect,{x:xxx,y:yy,w:widths[i],h:0.48,fill:{color:j%2?'13243A':'102034'},line:{color:'263C53',width:0.4}});cell(s,v,xxx,yy,widths[i],0.48,false);xxx+=widths[i];});});
  text(s,'UI layout illustration (not a runtime screenshot). The ZIP contains the native GUI source and build script.',0.85,6.3,11.5,0.22,{fontSize:9,color:C.muted,italic:true});
}
// 7 — scenarios and empirical comparison
{
  const s=pptx.addSlide('DARK'); title(s,'06  Evaluation evidence','Three scenarios and measured algorithm comparisons','Counts are from the included synthetic CSV files; timings are one development-container sample run.');
  const cards=[['NORMAL OPERATION','100 events','0 alerts',C.green],['CAPACITY SHOCK','58 events','5 alerts',C.amber],['LARGE-DATA STRESS','10,000 events','47 alerts',C.blue]];
  cards.forEach((c,i)=>{let x=0.58+i*4.12;rect(s,x,1.9,3.78,1.1,'14273B','2B425B');text(s,c[0],x+0.18,2.08,3.4,0.2,{fontSize:10,bold:true,color:c[3]});text(s,c[1],x+0.18,2.36,1.55,0.31,{fontSize:15,bold:true});text(s,c[2],x+2.0,2.36,1.5,0.31,{fontSize:15,bold:true,color:c[3],align:'right'});});
  rect(s,0.58,3.35,7.45,2.95,'13243A','29415B');text(s,'LARGE-DATA STRESS: 10,000 EVENTS',0.86,3.58,5.4,0.25,{fontSize:11,bold:true,color:C.teal});
  const bench=[['Naive','1.84 ms'],['Rabin–Karp','13.11 ms'],['Finite Automaton','3.68 ms'],['KMP','1.94 ms']];
  bench.forEach((b,i)=>{let yy=4.08+i*0.45;text(s,b[0],0.92,yy,1.55,0.24,{fontSize:11});let bar= b[0]==='Rabin–Karp'?3.55:b[0]==='Finite Automaton'?1.01:b[0]==='Naive'?0.58:0.52;s.addShape(pptx.ShapeType.roundRect,{x:2.55,y:yy+0.04,w:bar,h:0.16,rectRadius:0.07,fill:{color:b[0]==='KMP'?C.teal:C.blue},line:{color:b[0]==='KMP'?C.teal:C.blue,width:0.1}});text(s,b[1],6.45,yy,1.02,0.24,{fontSize:10,bold:true,color:C.white,align:'right'});});
  text(s,'3 repeated searches per algorithm; all produced the same match positions as the naive reference.',0.9,5.96,6.6,0.22,{fontSize:9,color:C.muted});
  rect(s,8.32,3.35,4.42,2.95,'1B2D40','35536E');text(s,'SORTING: 10,000 EVENT IDs',8.6,3.58,3.7,0.25,{fontSize:11,bold:true,color:C.blue});
  text(s,'Merge Sort',8.62,4.22,1.7,0.24,{fontSize:12});text(s,'0.44 ms',11.0,4.22,1.22,0.24,{fontSize:12,bold:true,align:'right'});
  text(s,'Quick Sort',8.62,4.78,1.7,0.24,{fontSize:12});text(s,'0.27 ms',11.0,4.78,1.22,0.24,{fontSize:12,bold:true,align:'right'});
  text(s,'3 repeated sorts; sorted output validated for both.',8.62,5.46,3.44,0.48,{fontSize:10,color:C.muted,valign:'top'});
  text(s,'Machine-dependent wall-clock results; auxiliary-memory figures are algorithmic estimates and are exported separately.',0.72,6.72,11.8,0.2,{fontSize:9,color:C.muted,align:'center'});
}
// 8 — conclusion / limits
{
  const s=pptx.addSlide('DARK'); title(s,'07  Conclusion','A meaningful DAA prototype — with clear boundaries','The project demonstrates algorithmic reasoning, not a production-grade security platform.');
  rect(s,0.58,1.95,5.88,4.55,'112C2C','2A6055');text(s,'WHAT THE PRODUCT DELIVERS',0.86,2.22,4.3,0.3,{fontSize:12,bold:true,color:C.green});
  bullet(s,'Offline CSV ingestion and validation for event, host and edge records.',0.9,2.8,4.9,C.green,13);
  bullet(s,'Explainable signature and time-window correlation alerts.',0.9,3.58,4.9,C.green,13);
  bullet(s,'Risk ordering, host-path analysis, benchmark CSV and alert export.',0.9,4.36,4.9,C.green,13);
  bullet(s,'Reusable DAA library with unit and integration tests.',0.9,5.14,4.9,C.green,13);
  rect(s,6.78,1.95,5.97,4.55,'2A2425','6A4142');text(s,'LIMITATIONS + NEXT STEPS',7.06,2.22,4.7,0.3,{fontSize:12,bold:true,color:C.red});
  bullet(s,'Synthetic data and fixed rules; false positives / false negatives are possible.',7.1,2.8,5.0,C.red,13);
  bullet(s,'No live network capture, endpoint telemetry or automatic containment.',7.1,3.58,5.0,C.red,13);
  bullet(s,'Risk weights are illustrative; Dijkstra edges are abstract movement costs.',7.1,4.36,5.0,C.red,13);
  bullet(s,'Future: real log connectors, configurable rules, persistence and analyst audit workflow.',7.1,5.14,5.0,C.red,13);
  text(s,'Thank you  |  Questions',0.8,6.7,11.8,0.3,{fontSize:17,bold:true,color:C.teal,align:'center'});
}

pptx.writeFile({ fileName: '/mnt/data/Cybersecurity_Log_Threat_Detection_Engine/Presentation_Cybersecurity_Log_Threat_Detection_Engine.pptx' });
