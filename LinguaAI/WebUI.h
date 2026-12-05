#pragma once
// The web page shown in the browser (same content as web/index.html).
// It is split into several pieces because Visual Studio does not allow one very long string literal.
#include <string>

inline std::string webPage() {
    std::string page;
    page += R"HTML(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>LinguaAI - Intelligent Language Learning Assistant</title>
<style>
:root{
  --bg:#f3f1ff;--bg2:#e6f4ff;--card:#fff;--text:#1b1f3b;--muted:#6a7090;--line:#e4e6f5;--input:#f7f8ff;
  --accent:#6d5efc;--accent2:#c04bff;--accent-text:#fff;
  --good:#12a150;--bad:#e5384f;--warn:#e08a00;--chip:#eef0ff;
  --c-indigo:#6d5efc;--c-amber:#f59e0b;--c-teal:#14b8a6;--c-rose:#f43f5e;--c-sky:#0ea5e9;--c-green:#22c55e;--c-violet:#a855f7;
  --shadow:0 1px 2px rgba(40,40,120,.06),0 8px 24px rgba(60,50,160,.08);
}
@media (prefers-color-scheme:dark){:root{
  --bg:#0c0e1d;--bg2:#101533;--card:#171a31;--text:#eceefc;--muted:#9aa1c7;--line:#2a2f52;--input:#10132a;
  --accent:#8b7dff;--accent2:#d36bff;--accent-text:#fff;
  --good:#4ade80;--bad:#fb7185;--warn:#fbbf24;--chip:#222747;
  --shadow:0 1px 2px rgba(0,0,0,.4),0 10px 30px rgba(0,0,0,.35);
}}
*{box-sizing:border-box}
body{margin:0;font:15px/1.5 "Segoe UI",system-ui,-apple-system,sans-serif;color:var(--text);min-height:100vh;
  background:radial-gradient(900px 500px at 8% -5%,rgba(109,94,252,.18),transparent 60%),
             radial-gradient(800px 500px at 100% 0%,rgba(20,184,166,.15),transparent 60%),
             linear-gradient(180deg,var(--bg),var(--bg2)) fixed}
.hero{margin:18px 24px 0;padding:22px 26px;border-radius:20px;color:#fff;position:relative;overflow:hidden;
  background:linear-gradient(120deg,#5b4bf5 0%,#9b4dff 45%,#ee4fa0 100%);box-shadow:0 12px 32px rgba(109,94,252,.35);
  display:flex;align-items:center;gap:16px}
.hero::before,.hero::after{content:"";position:absolute;border-radius:50%;background:rgba(255,255,255,.12)}
.hero::before{width:220px;height:220px;right:-50px;top:-90px}
.hero::after{width:140px;height:140px;right:120px;bottom:-80px;background:rgba(255,255,255,.09)}
.logo{width:52px;height:52px;border-radius:16px;background:rgba(255,255,255,.22);display:grid;place-items:center;font-size:28px;
  backdrop-filter:blur(4px);border:1px solid rgba(255,255,255,.35);flex:none}
h1{margin:0;font-size:26px;letter-spacing:-.02em;line-height:1.15}
.sub{color:var(--muted);font-size:13px}
.hero .sub{color:rgba(255,255,255,.85);font-size:14px;margin-top:2px}
.hero>div{position:relative;z-index:1}
.chips{display:grid;grid-template-columns:repeat(auto-fit,minmax(130px,1fr));gap:12px;padding:16px 24px 0}
.chip{background:var(--card);border:1px solid var(--line);border-radius:16px;padding:12px 14px;box-shadow:var(--shadow);
  display:flex;align-items:center;gap:12px;position:relative;overflow:hidden;font-size:12px;color:var(--muted);text-transform:uppercase;letter-spacing:.05em;font-weight:600}
.chip::before{content:"";position:absolute;left:0;top:0;bottom:0;width:4px;background:var(--k)}
.chip i{font-style:normal;width:38px;height:38px;border-radius:12px;display:grid;place-items:center;font-size:19px;flex:none;
  background:color-mix(in srgb,var(--k) 16%,transparent)}
.chip span{display:block;line-height:1.2}
.chip b{display:block;font-size:21px;color:var(--text);letter-spacing:0;text-transform:none;font-weight:700}
main{display:grid;grid-template-columns:minmax(0,1.25fr) minmax(0,1fr);gap:16px;padding:16px 24px 32px;align-items:start}
@media(max-width:900px){main{grid-template-columns:1fr}.hero{margin:14px 14px 0}.chips{padding:14px 14px 0}main{padding:14px}}
.card{background:var(--card);border:1px solid var(--line);border-radius:18px;padding:18px;box-shadow:var(--shadow)}
.card h2{margin:0 0 14px;font-size:16px;display:flex;align-items:center;gap:10px}
.card h2 .ic{width:30px;height:30px;border-radius:10px;display:grid;place-items:center;font-size:16px;
  background:color-mix(in srgb,var(--k,var(--accent)) 18%,transparent)}
.card h2 .sub{font-weight:400}
.col{display:grid;gap:16px}
input,select,button{font:inherit;color:inherit}
input,select{background:var(--input);border:1px solid var(--line);border-radius:12px;padding:10px 12px;min-width:0;transition:border-color .15s,box-shadow .15s}
input:focus,select:focus{outline:none;border-color:var(--accent);box-shadow:0 0 0 4px color-mix(in srgb,var(--accent) 22%,transparent)}
button:focus-visible{outline:2px solid var(--accent);outline-offset:2px}
button{background:var(--chip);border:1px solid var(--line);border-radius:12px;padding:9px 15px;cursor:pointer;font-weight:600;
  transition:transform .12s,box-shadow .15s,filter .15s,border-color .15s}
button:hover{border-color:var(--accent);transform:translateY(-1px)}
button:active{transform:translateY(0)}
button.primary{background:linear-gradient(135deg,var(--accent),var(--accent2));color:var(--accent-text);border-color:transparent;
  box-shadow:0 6px 16px color-mix(in srgb,var(--accent) 40%,transparent)}
button.primary:hover{filter:brightness(1.08)}
button.c{color:#fff;border-color:transparent;background:linear-gradient(135deg,var(--k),color-mix(in srgb,var(--k) 70%,#000));
  box-shadow:0 5px 14px color-mix(in srgb,var(--k) 38%,transparent)}
button.c:hover{filter:brightness(1.1);border-color:transparent}
button.soft{background:color-mix(in srgb,var(--k) 14%,var(--card));border-color:color-mix(in srgb,var(--k) 35%,var(--line));
  color:color-mix(in srgb,var(--k) 78%,var(--text))}
button.soft:hover{background:color-mix(in srgb,var(--k) 24%,var(--card));border-color:var(--k)}
button.link{border:0;background:none;padding:2px 9px;color:var(--muted);font-size:20px;line-height:1;border-radius:8px}
button.link:hover{color:#fff;background:var(--bad);transform:none}
.row{display:flex;gap:8px;flex-wrap:wrap}
.row>input{flex:1 1 140px}
.dicthead{display:flex;align-items:center}
.dicthead h2{flex:1;margin:0}
#dictToggle{padding:6px 12px;font-size:13px}
.hiddenNote{display:none;padding:22px 16px;margin:12px 0;border:2px dashed color-mix(in srgb,var(--c-amber) 55%,var(--line));
  border-radius:14px;text-align:center;color:var(--muted);background:color-mix(in srgb,var(--c-amber) 7%,transparent)}
.hiddenNote b{display:block;color:var(--text);margin-bottom:2px}
.search{position:relative}
.search input{width:100%;padding-left:38px}
.search::before{content:"\1F50D";position:absolute;left:12px;top:50%;transform:translateY(-50%);font-size:14px;opacity:.7}
.tablewrap{max-height:380px;overflow:auto;border:1px solid var(--line);border-radius:14px;margin:12px 0}
table{width:100%;border-collapse:collapse;font-size:14px}
th,td{padding:9px 12px;text-align:left;border-bottom:1px solid var(--line);white-space:nowrap}
th{position:sticky;top:0;z-index:1;background:linear-gradient(180deg,color-mix(in srgb,var(--accent) 12%,var(--card)),var(--card));
  color:var(--muted);font-weight:700;font-size:11px;text-transform:uppercase;letter-spacing:.06em}
tbody tr{transition:background .12s}
tbody tr:nth-child(even){background:color-mix(in srgb,var(--accent) 3%,transparent)}
tbody tr:hover{background:color-mix(in srgb,var(--accent) 9%,transparent)}
tr:last-child td{border-bottom:0}
td b{color:var(--accent)}
.num{text-align:right}
.ok{color:var(--good);font-weight:700}
.ko{color:var(--bad);font-weight:700}
.dim{color:var(--muted)}
.due{display:inline-block;color:var(--warn);font-weight:700;background:color-mix(in srgb,var(--warn) 16%,transparent);padding:1px 9px;border-radius:999px}
.diff{display:inline-block;min-width:26px;text-align:center;padding:1px 8px;border-radius:999px;font-weight:700;font-size:12px;
  color:var(--k);background:color-mix(in srgb,var(--k) 16%,transparent)}
.d1{--k:#22c55e}.d2{--k:#84cc16}.d3{--k:#f59e0b}.d4{--k:#f97316}.d5{--k:#ef4444}
.pips{display:inline-flex;gap:4px}
.pip{width:10px;height:10px;border-radius:50%;background:var(--line)}
.pip.on{background:linear-gradient(135deg,#34d399,#14b8a6);box-shadow:0 0 0 2px color-mix(in srgb,#14b8a6 25%,transparent)}
.pips.max .pip.on{background:linear-gradient(135deg,#fbbf24,#f59e0b);box-shadow:0 0 0 2px color-mix(in srgb,#f59e0b 30%,transparent)}
.studybar{display:grid;grid-template-columns:repeat(4,1fr);gap:8px;margin-bottom:14px}
.studybar button{padding:10px 6px}
@media(max-width:480px){.studybar{grid-template-columns:repeat(2,1fr)}}
.stage{border-radius:16px;padding:18px;margin-bottom:12px;min-height:130px;border:1px solid var(--line);position:relative;
  background:linear-gradient(135deg,color-mix(in srgb,var(--accent) 10%,var(--card)),color-mix(in srgb,var(--c-teal) 8%,var(--card)))}
.stage.quiz{--k:var(--c-indigo)}.stage.rev{--k:var(--c-amber)}.stage.card{--k:var(--c-teal)}
.stage:not(.idle){border-color:color-mix(in srgb,var(--k) 45%,var(--line));
  background:linear-gradient(135deg,color-mix(in srgb,var(--k) 14%,var(--card)),var(--card))}
.badge{display:none;font-size:11px;font-weight:700;letter-spacing:.07em;text-transform:uppercase;color:#fff;background:var(--k);
  padding:2px 10px;border-radius:999px;margin-bottom:10px}
.stage:not(.idle) .badge{display:inline-block}
.prompt{font-size:21px;font-weight:700;white-space:pre-line}
.stage.idle .prompt{font-size:15px;font-weight:400;color:var(--muted)}
)HTML";
    page += R"HTML(.stage.idle::after{content:"\1F393";position:absolute;right:16px;bottom:8px;font-size:38px;opacity:.25}
#answer{width:100%;margin-bottom:10px;font-size:17px}
.fb{min-height:26px;margin-top:10px;font-weight:700}
.fb:not(:empty){padding:8px 12px;border-radius:12px;background:color-mix(in srgb,var(--muted) 12%,transparent)}
.fb.good{color:var(--good);background:color-mix(in srgb,var(--good) 14%,transparent)}
.fb.bad{color:var(--bad);background:color-mix(in srgb,var(--bad) 14%,transparent)}
.fb.warn{color:var(--warn);background:color-mix(in srgb,var(--warn) 14%,transparent)}
.tools{display:grid;grid-template-columns:repeat(2,1fr);gap:10px}
pre.msg{margin:0;white-space:pre-wrap;font:13px/1.55 ui-monospace,Consolas,monospace;min-height:70px;padding:12px 14px;border-radius:12px;
  background:var(--input);border:1px solid var(--line);border-left:4px solid var(--accent)}
.ds{margin:0;padding:0;list-style:none;display:grid;gap:8px;font-size:13px;color:var(--muted)}
.ds li{display:flex;gap:10px;align-items:flex-start;padding:8px 10px;border-radius:12px;background:color-mix(in srgb,var(--k) 8%,transparent);
  border-left:4px solid var(--k)}
.ds b{color:var(--text)}
.empty{padding:22px;color:var(--muted);text-align:center}
[hidden]{display:none!important}
</style>
</head>
<body>
<header class="hero">
  <div class="logo">&#127757;</div>
  <div>
    <h1>LinguaAI</h1>
    <div class="sub">Intelligent Language Learning Assistant &middot; learn, quiz, revise, remember</div>
  </div>
</header>
<div class="chips" id="chips"></div>

<main>
  <div class="col">
    <section class="card" style="--k:var(--c-indigo)">
      <div class="dicthead" style="margin-bottom:14px">
        <h2><span class="ic">&#128214;</span>Dictionary <span class="sub">(BST, alphabetical order)</span></h2>
        <button class="soft" style="--k:var(--c-amber)" id="dictToggle" hidden>&#128065; Show dictionary</button>
      </div>
      <div class="hiddenNote" id="dictNote"><b>&#128274; Dictionary hidden during study</b>No peeking at the answers! Press "Show dictionary" if you really need it.</div>
      <div id="dictList">
      <div class="search"><input id="search" type="search" placeholder="Search by prefix..." autocomplete="off"></div>
      <div class="tablewrap">
        <table>
          <thead><tr><th>Word</th><th>Meaning</th><th class="num">Diff.</th><th>Level</th><th class="num">Right</th><th class="num">Wrong</th><th class="num">Due day</th><th></th></tr></thead>
          <tbody id="rows"></tbody>
        </table>
      </div>
      </div>
      <div class="row">
        <input id="word" placeholder="Word" autocomplete="off">
        <input id="meaning" placeholder="Meaning" autocomplete="off">
        <select id="diff" title="Difficulty">
          <option value="1">Difficulty 1</option><option value="2">Difficulty 2</option><option value="3">Difficulty 3</option><option value="4">Difficulty 4</option><option value="5">Difficulty 5</option>
        </select>
        <button class="primary" id="add">+ Add word</button>
      </div>
    </section>

    <section class="card" style="--k:var(--c-violet)">
      <h2><span class="ic">&#129513;</span>Data structures in use</h2>
      <ul class="ds">
        <li style="--k:var(--c-indigo)">&#128273;<span><b>Hash Table</b> - fast word lookup (add / search / remove)</span></li>
        <li style="--k:var(--c-green)">&#127795;<span><b>BST</b> - alphabetical dictionary, prefix search, tree height</span></li>
        <li style="--k:var(--c-rose)">&#128293;<span><b>Heap</b> - practice priority (quiz, revision order, recommendations)</span></li>
        <li style="--k:var(--c-sky)">&#128206;<span><b>Queue</b> - quiz questions and words due for revision</span></li>
        <li style="--k:var(--c-amber)">&#129534;<span><b>Stack</b> - undo history of answers</span></li>
        <li style="--k:var(--c-teal)">&#128260;<span><b>Circular Linked List</b> - flashcard deck (wraps to the first card)</span></li>
      </ul>
    </section>
  </div>

  <div class="col">
    <section class="card" style="--k:var(--c-amber)">
      <h2><span class="ic">&#127891;</span>Study</h2>
      <div class="studybar">
        <button class="c" style="--k:var(--c-indigo)" id="quiz">&#10067; Quiz</button>
        <button class="c" style="--k:var(--c-amber)" id="rev">&#128257; Revision</button>
        <button class="c" style="--k:var(--c-teal)" id="cards">&#127183; Flashcards</button>
        <button class="soft" style="--k:var(--c-rose)" id="stop">&#9632; Stop</button>
      </div>
      <div class="stage idle" id="stage">
        <span class="badge" id="badge"></span>
        <div class="prompt idle" id="prompt"></div>
      </div>
      <input id="answer" placeholder="Type the word..." autocomplete="off" hidden>
      <div class="row">
        <button class="primary" id="b1" hidden></button>
        <button class="soft" style="--k:var(--c-rose)" id="b2" hidden></button>
      </div>
      <div class="fb" id="fb"></div>
    </section>

    <section class="card" style="--k:var(--c-sky)">
      <h2><span class="ic">&#128736;</span>Tools</h2>
      <div class="tools">
        <button class="soft" style="--k:var(--c-violet)" id="recommend">&#10024; Recommend</button>
        <button class="soft" style="--k:var(--c-sky)" id="stats">&#128202; Statistics</button>
        <button class="soft" style="--k:var(--c-amber)" id="undo">&#8617; Undo answer</button>
        <button class="soft" style="--k:var(--c-green)" id="nextday">&#9728; Next day</button>
      </div>
    </section>

    <section class="card" style="--k:var(--c-teal)">
      <h2><span class="ic">&#128172;</span>Messages</h2>
      <pre class="msg" id="msg"></pre>
    </section>
  </div>
</main>

<script>
const $ = id => document.getElementById(id);
const esc = s => String(s).replace(/[&<>"']/g, c => ({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));
const IDLE = 'Choose Quiz, Revision or Flashcards to start studying.';
let mode = 'none', cur = {}, revealed = false, dictShown = true;
function applyDict() {
  const studying = mode !== 'none', show = !studying || dictShown;
  $('dictList').hidden = !show;
  $('dictNote').style.display = show ? 'none' : 'block';
  $('dictToggle').hidden = !studying;
  $('dictToggle').innerHTML = dictShown ? '&#128584; Hide dictionary' : '&#128065; Show dictionary';
}
function studyStarted() { dictShown = false; applyDict(); }

async function api(path, data) {
  try {
    const opt = data === undefined ? {} : {
      method: 'POST',
      headers: {'Content-Type': 'application/x-www-form-urlencoded'},
      body: new URLSearchParams(data)
    };
    const r = await fetch(path, opt);
    return await r.json();
  } catch (e) {
    return {ok: false, msg: 'Cannot reach the LinguaAI server. Is the program still running?'};
  }
}
function fb(text, kind) { const e = $('fb'); e.textContent = text || ''; e.className = 'fb ' + (kind || ''); }
function say(text) { $('msg').textContent = text || ''; }

/* ---------- dictionary ---------- */
async function refresh() {
  const r = await api('/api/state?prefix=' + encodeURIComponent($('search').value));
  if (r.rows === undefined) { say(r.msg); return; }
  const total = r.correct + r.wrong;
  const acc = total > 0 ? Math.round(r.correct * 100 / total) + '%' : '-';
  $('chips').innerHTML = [['Day', r.day, '\u{1F4C5}', '#6d5efc'], ['Words', r.words, '\u{1F4DA}', '#0ea5e9'],
    ['Mastered', r.mastered, '\u{1F3C6}', '#f59e0b'], ['Due today', r.due, '\u23F0', '#f43f5e'],
    ['BST height', r.height, '\u{1F333}', '#22c55e'], ['Accuracy', acc, '\u{1F3AF}', '#a855f7']]
    .map(c => '<div class="chip" style="--k:' + c[3] + '"><i>' + c[2] + '</i><span>' + c[0] + '<b>' + c[1] + '</b></span></div>').join('');
  if (!r.rows.length) {
    $('rows').innerHTML = '<tr><td colspan="8" class="empty">No words found.</td></tr>';
    return;
  }
  $('rows').innerHTML = r.rows.map(w => {
    let pips = '';
    for (let i = 0; i < 4; i++) pips += '<span class="pip' + (i < w.l ? ' on' : '') + '"></span>';
    const dueCell = w.due <= r.day ? '<span class="due">' + w.due + '</span>' : w.due;
    return '<tr><td><b>' + esc(w.w) + '</b></td><td>' + esc(w.m) + '</td><td class="num"><span class="diff d' + w.d + '">' + w.d +
      '</span></td><td><span class="pips' + (w.l >= 4 ? ' max' : '') + '" title="Level ' + w.l + ' of 4">' + pips + '</span></td><td class="num ok">' + w.c +
      '</td><td class="num ko">' + w.x + '</td><td class="num">' + dueCell +
      '</td><td><button class="link" data-w="' + esc(w.w) + '" title="Remove word">&times;</button></td></tr>';
  }).join('');
}

async function addWord() {
  const w = $('word').value.trim(), m = $('meaning').value.trim();
  if (!w || !m) { say('Please enter both a word and its meaning.'); return; }
  const r = await api('/api/add', {word: w, meaning: m, difficulty: $('diff').value});
  say(r.msg);
  if (r.ok) { $('word').value = ''; $('meaning').value = ''; $('word').focus(); refresh(); }
}

)HTML";
    page += R"HTML(async function removeWord(w) {
  const extra = mode !== 'none' ? '\n\nThis also ends the current study session.' : '';
  if (!confirm('Remove "' + w + '"?' + extra)) return;
  const r = await api('/api/remove', {word: w});
  say(r.msg);
  if (r.ok) {
    if (mode !== 'none') idle('Study session ended because a word was removed.');
    refresh();
  }
}

/* ---------- study panel ---------- */
function controls(a, b1, b2) { $('answer').hidden = !a; $('b1').hidden = !b1; $('b2').hidden = !b2; }
const LABELS = {quiz: '\u2753 Quiz', rev: '\u{1F501} Revision', card: '\u{1F0CF} Flashcards'};
function setPrompt(t) {
  const p = $('prompt'); p.textContent = t; p.className = 'prompt';
  $('stage').className = 'stage ' + mode;
  $('badge').textContent = LABELS[mode] || '';
}
function idle(text) {
  mode = 'none';
  const p = $('prompt'); p.textContent = text || IDLE; p.className = 'prompt idle';
  $('stage').className = 'stage idle';
  controls(false, false, false);
  dictShown = true; applyDict();
}

async function startQuiz() {
  const r = await api('/api/quiz/start', {});
  fb('');
  if (!r.ok) { say(r.msg); return; }
  mode = 'quiz'; cur = r; renderQuiz(); studyStarted();
}
function renderQuiz() {
  setPrompt(cur.text);
  controls(true, true, false);
  $('b1').textContent = 'Submit answer';
  $('answer').value = '';
  $('answer').focus();
}

async function startRev() {
  const r = await api('/api/rev/start', {});
  fb('');
  if (!r.ok) { idle(); fb(r.msg, 'warn'); return; }
  mode = 'rev'; cur = r; revealed = false; fb(r.msg); renderRev(); studyStarted();
}
function renderRev() {
  let t = 'Revision ' + cur.index + '\nWord:  ' + cur.word;
  if (revealed) t += '\nMeaning:  ' + cur.meaning;
  setPrompt(t);
  if (!revealed) { controls(false, true, false); $('b1').textContent = 'Show meaning'; }
  else { controls(false, true, true); $('b1').textContent = 'I remembered it'; $('b2').textContent = 'I forgot it'; }
}
async function revAnswer(ok) {
  const r = await api('/api/rev/answer', {remembered: ok ? '1' : '0'});
  if (!r.ok) { say(r.msg); idle(); return; }
  revealed = false;
  refresh();
  if (r.active) { cur = r; renderRev(); }
  else { idle('Revision finished.'); }
}

async function startCards() {
  const r = await api('/api/cards/start', {});
  fb('');
  if (!r.ok) { say(r.msg); return; }
  mode = 'card'; cur = r; revealed = false; renderCard(); studyStarted();
}
function renderCard() {
  let t = 'Card ' + cur.index + '\n' + cur.word;
  if (revealed) t += '\n= ' + cur.meaning;
  setPrompt(t);
  controls(false, true, true);
  $('b1').textContent = revealed ? 'Hide meaning' : 'Flip card';
  $('b2').textContent = 'Next card';
}
async function nextCard() {
  const r = await api('/api/cards/next', {});
  if (!r.ok) { say(r.msg); idle(); return; }
  cur = r; revealed = false; renderCard();
  fb(r.wrapped ? '(back at the first card - the list is circular)' : '');
}

async function primary() {
  if (mode === 'quiz') {
    const a = $('answer').value.trim();
    if (!a) { fb('Type your answer first.', 'warn'); $('answer').focus(); return; }
    const r = await api('/api/quiz/answer', {answer: a});
    if (!r.ok) { fb(r.msg, 'warn'); return; }
    refresh();
    if (r.active) { cur = r; renderQuiz(); fb(r.feedback, r.correct ? 'good' : 'bad'); }
    else { idle(r.summary); fb(r.feedback, r.correct ? 'good' : 'bad'); }
  } else if (mode === 'rev') {
    if (!revealed) { revealed = true; renderRev(); } else revAnswer(true);
  } else if (mode === 'card') {
    revealed = !revealed; renderCard();
  }
}
function secondary() {
  if (mode === 'rev' && revealed) revAnswer(false);
  else if (mode === 'card') nextCard();
}
async function stopStudy() { await api('/api/stop', {}); idle(); fb(''); }

/* ---------- tools ---------- */
async function recommend() { const r = await api('/api/recommend'); say(r.text || r.msg); }
async function stats() { const r = await api('/api/stats'); say(r.text || r.msg); }
async function undo() { const r = await api('/api/undo', {}); say(r.msg); refresh(); }
async function nextDay() {
  const r = await api('/api/nextday', {});
  idle(); fb(''); say(r.msg); refresh();
}

/* ---------- wiring ---------- */
$('search').addEventListener('input', refresh);
$('add').addEventListener('click', addWord);
['word', 'meaning'].forEach(id => $(id).addEventListener('keydown', e => { if (e.key === 'Enter') addWord(); }));
$('answer').addEventListener('keydown', e => { if (e.key === 'Enter') primary(); });
$('rows').addEventListener('click', e => {
  const b = e.target.closest('button[data-w]');
  if (b) removeWord(b.dataset.w);
});
$('quiz').addEventListener('click', startQuiz);
$('rev').addEventListener('click', startRev);
$('cards').addEventListener('click', startCards);
$('stop').addEventListener('click', stopStudy);
$('dictToggle').addEventListener('click', () => { dictShown = !dictShown; applyDict(); });
$('b1').addEventListener('click', primary);
$('b2').addEventListener('click', secondary);
$('recommend').addEventListener('click', recommend);
$('stats').addEventListener('click', stats);
$('undo').addEventListener('click', undo);
$('nextday').addEventListener('click', nextDay);

idle();
refresh();
say('Welcome to LinguaAI!\nThe sample Spanish words are loaded. Start a quiz, a revision session or flashcards on the right.');
</script>
</body>
</html>
)HTML";
    return page;
}
