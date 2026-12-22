'use strict';

const $ = id => document.getElementById(id);
const LINES = [[0,1,2],[3,4,5],[6,7,8],[0,3,6],[1,4,7],[2,5,8],[0,4,8],[2,4,6]];
const MARK = {
  X: '<svg class="X" viewBox="0 0 100 100" aria-hidden="true"><path pathLength="1" d="M18 18 82 82"/><path pathLength="1" d="M82 18 18 82"/></svg>',
  O: '<svg class="O" viewBox="0 0 100 100" aria-hidden="true"><circle pathLength="1" cx="50" cy="50" r="34" transform="rotate(-90 50 50)"/></svg>'
};
// Chance de a IA jogar em uma casa sorteada em vez de usar o minimax.
const LEVELS = { facil: .75, medio: .3, dificil: 0 };
const AI_DELAY = 700, ROUND_DELAY = 2000;

// Estado do jogo. O jogador 1 usa S.me; o jogador 2 (ou a IA) usa o outro símbolo.
let S = { view: 'menu', me: 'X', ai: true, level: 'medio', board: Array(9).fill(''), turn: 'X', score: [0, 0], over: null };
let timer;

const other = s => s === 'X' ? 'O' : 'X';
const winLine = (b, s) => LINES.find(l => l.every(i => b[i] === s));
const full = b => b.every(Boolean);
const aiTurn = () => S.ai && S.turn !== S.me;

// Minimax, igual ao game_logic.c: vitória da IA 10, derrota -10, empate 0.
function minimax(b, ai, isAi) {
  const me = other(ai);
  if (winLine(b, ai)) return 10;
  if (winLine(b, me)) return -10;
  if (full(b)) return 0;
  let best = isAi ? -1000 : 1000;
  for (let i = 0; i < 9; i++) if (!b[i]) {
    b[i] = isAi ? ai : me;
    const score = minimax(b, ai, !isAi);
    b[i] = '';
    best = isAi ? Math.max(best, score) : Math.min(best, score);
  }
  return best;
}
function aiMove(b, ai) {
  let best = -1000, move = -1;
  for (let i = 0; i < 9; i++) if (!b[i]) {
    b[i] = ai;
    const score = minimax(b, ai, false);
    b[i] = '';
    if (score > best) { best = score; move = i; }
  }
  return move;
}

// A IA com a dificuldade escolhida: no difícil, usa sempre o minimax.
function aiPlay(b, ai, level) {
  if (Math.random() >= LEVELS[level]) return aiMove(b, ai);
  const free = b.map((s, i) => s ? -1 : i).filter(i => i >= 0);
  return free[Math.floor(Math.random() * free.length)];
}

function play(i) {
  if (S.over || S.board[i]) return;
  const s = S.turn, b = S.board;
  b[i] = s;
  S.turn = other(s); // a vez alterna mesmo entre rodadas, como no original
  const line = winLine(b, s);
  if (line) { S.over = { who: s, line }; S.score[s === S.me ? 0 : 1]++; }
  else if (full(b)) S.over = { who: '', line: [] };
  next();
}
function newRound() { S.board = Array(9).fill(''); S.over = null; next(); }
function next() {
  clearTimeout(timer);
  render();
  if (S.view !== 'game') return;
  if (S.over) timer = setTimeout(newRound, ROUND_DELAY);
  else if (aiTurn()) timer = setTimeout(() => play(aiPlay(S.board, S.turn, S.level)), AI_DELAY);
}

function message() {
  if (S.over) {
    if (!S.over.who) return 'Empate';
    if (S.ai) return S.over.who === S.me ? 'Você venceu' : 'IA venceu';
    return S.over.who + ' venceu';
  }
  if (S.ai) return aiTurn() ? 'IA pensando…' : 'Sua vez';
  return 'Vez do ' + S.turn;
}
function render() {
  $('menu').hidden = S.view !== 'menu';
  $('game').hidden = S.view !== 'game';
  for (const s of 'XO') $('pick' + s).setAttribute('aria-pressed', S.me === s);
  for (const l in LEVELS) $(l).setAttribute('aria-pressed', S.level === l);
  const names = S.ai ? ['Você', 'IA'] : ['Jogador 1', 'Jogador 2'];
  [S.me, other(S.me)].forEach((s, n) => {
    const p = $('p' + n);
    p.className = s + (!S.over && S.turn === s ? ' on' : '');
    p.children[0].innerHTML = MARK[s];
    p.children[1].textContent = names[n];
    p.children[2].textContent = S.score[n];
  });
  $('board').classList.toggle('over', !!S.over);
  cells.forEach((c, i) => {
    const s = S.board[i];
    if (c.dataset.s !== s) { c.dataset.s = s; c.innerHTML = s ? MARK[s] : ''; }
    const free = !s && !S.over && !aiTurn();
    c.classList.toggle('free', free);
    c.classList.toggle('hit', !!S.over && S.over.line.includes(i));
    c.setAttribute('aria-disabled', !free);
    c.setAttribute('aria-label', `Linha ${(i / 3 | 0) + 1}, coluna ${i % 3 + 1}: ${s || 'vazia'}`);
  });
  $('strike')?.remove();
  if (S.over?.who) {
    const at = i => [(i % 3 + .5) * 100 / 3, ((i / 3 | 0) + .5) * 100 / 3];
    const [x1, y1] = at(S.over.line[0]), [x2, y2] = at(S.over.line[2]);
    const ex = Math.sign(x2 - x1) * 12, ey = Math.sign(y2 - y1) * 12;
    $('board').insertAdjacentHTML('beforeend', `<svg id="strike" class="${S.over.who}" viewBox="0 0 100 100" aria-hidden="true"><path pathLength="1" d="M${x1 - ex} ${y1 - ey} ${x2 + ex} ${y2 + ey}"/></svg>`);
  }
  $('msg').textContent = message();
}

$('board').innerHTML = '<button></button>'.repeat(9);
const cells = [...$('board').children];
cells.forEach((c, i) => {
  c.dataset.s = '';
  c.onclick = () => { if (!aiTurn()) play(i); };
  c.onkeydown = e => {
    const r = i / 3 | 0, k = i % 3;
    const to = { ArrowLeft: k > 0 && i - 1, ArrowRight: k < 2 && i + 1, ArrowUp: r > 0 && i - 3, ArrowDown: r < 2 && i + 3 }[e.key];
    if (to === undefined) return;
    e.preventDefault();
    if (to !== false) cells[to].focus();
  };
});

function start(ai) {
  Object.assign(S, { view: 'game', ai, board: Array(9).fill(''), turn: 'X', score: [0, 0], over: null });
  next();
}
$('ai').onclick = () => start(true);
$('pvp').onclick = () => start(false);
$('home').onclick = () => { S.view = 'menu'; next(); };
for (const s of 'XO') $('pick' + s).onclick = () => {
  S.me = s;
  try { localStorage.setItem('velha-simbolo', s); } catch {}
  render();
};
for (const l in LEVELS) $(l).onclick = () => {
  S.level = l;
  try { localStorage.setItem('velha-dificuldade', l); } catch {}
  render();
};
try {
  const l = localStorage.getItem('velha-dificuldade');
  if (Object.hasOwn(LEVELS, l)) S.level = l;
} catch {}
try { if (localStorage.getItem('velha-simbolo') === 'O') S.me = 'O'; } catch {}

next();
