import { invoke } from "@tauri-apps/api/core";

type KwDef = { eng: string; code: string; fam: string; cn: string };

const KEYWORDS: KwDef[] = [
  { eng: "int", code: "词元_int", fam: "int", cn: "整型" },
  { eng: "char", code: "词元_char", fam: "char", cn: "字符" },
  { eng: "void", code: "词元_char", fam: "void", cn: "空" },
  { eng: "uint8_t", code: "词元_uint8", fam: "uint8_t", cn: "字节8" },
  { eng: "uint16_t", code: "词元_uint16", fam: "uint16_t", cn: "字节16" },
  { eng: "uint32_t", code: "词元_uint32", fam: "uint32_t", cn: "字节32" },
  { eng: "uint64_t", code: "词元_uint64", fam: "uint64_t", cn: "字节64" },
  { eng: "if", code: "词元_if", fam: "if", cn: "若" },
  { eng: "else", code: "词元_else", fam: "else", cn: "否则" },
  { eng: "while", code: "词元_while", fam: "while", cn: "当" },
  { eng: "switch", code: "词元_switch", fam: "switch", cn: "选择" },
  { eng: "case", code: "词元_case", fam: "case", cn: "分支" },
  { eng: "default", code: "词元_default", fam: "default", cn: "默认" },
  { eng: "break", code: "词元_break", fam: "break", cn: "跳出" },
  { eng: "goto", code: "词元_goto", fam: "goto", cn: "跳转" },
  { eng: "return", code: "词元_return", fam: "return", cn: "返" },
  { eng: "sizeof", code: "词元_sizeof", fam: "sizeof", cn: "取大小" },
  { eng: "struct", code: "词元_struct", fam: "struct", cn: "结构" },
  { eng: "enum", code: "词元_enum", fam: "enum", cn: "枚举" },
  { eng: "class", code: "词元_class", fam: "class", cn: "类" },
  { eng: "new", code: "词元_new", fam: "new", cn: "新" },
  { eng: "extern", code: "词元_extern", fam: "extern", cn: "外部" },
];

const PRESETS: { name: string; map: Record<string, string> }[] = [
  {
    name: "中文（推荐）",
    map: Object.fromEntries(KEYWORDS.map((k) => [k.eng, k.cn])),
  },
  {
    name: "文言文",
    map: {
      int: "整", char: "字", void: "无", uint8_t: "节8", uint16_t: "节16",
      uint32_t: "节32", uint64_t: "节64", if: "若", else: "则", while: "当",
      switch: "择", case: "支", default: "默", break: "断", goto: "跃",
      return: "返", sizeof: "量", struct: "构", enum: "象", class: "品",
      new: "造", extern: "外",
    },
  },
  { name: "全英文", map: Object.fromEntries(KEYWORDS.map((k) => [k.eng, k.eng])) },
];

const SAMPLE = `struct Point { int x; int y; };

int dist(struct Point *a, struct Point *b)
{
    int dx = a->x - b->x;
    int dy = a->y - b->y;
    if (dx < 0)
    {
        dx = -dx;
    }
    while (dy > 100)
    {
        dy = dy / 2;
    }
    return dx + dy;
}
`;

const C_KW = new Set(KEYWORDS.map((k) => k.eng));

const customs = new Map<string, string>();
let lastName = "";
let lastOutDir = "";

function el<T extends HTMLElement>(sel: string): T {
  const node = document.querySelector(sel);
  if (!node) throw new Error("missing element " + sel);
  return node as T;
}

function esc(s: string): string {
  return s.replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;");
}

function isIdent(ch: string): boolean {
  return /[A-Za-z0-9_$]/.test(ch) || ch.charCodeAt(0) > 127;
}

type Tok = { kind: "kw" | "id" | "num" | "str" | "com" | "other"; text: string };

function tokenize(src: string): Tok[] {
  const out: Tok[] = [];
  let i = 0;
  while (i < src.length) {
    const c = src[i];
    if (c === "/" && src[i + 1] === "/") {
      const j = src.indexOf("\n", i);
      const end = j < 0 ? src.length : j;
      out.push({ kind: "com", text: src.slice(i, end) });
      i = end;
      continue;
    }
    if (c === "/" && src[i + 1] === "*") {
      const j = src.indexOf("*/", i + 2);
      const end = j < 0 ? src.length : j + 2;
      out.push({ kind: "com", text: src.slice(i, end) });
      i = end;
      continue;
    }
    if (c === '"' || c === "'") {
      const q = c;
      let j = i + 1;
      while (j < src.length) {
        if (src[j] === "\\") {
          j += 2;
          continue;
        }
        if (src[j] === q) {
          j++;
          break;
        }
        j++;
      }
      out.push({ kind: "str", text: src.slice(i, j) });
      i = j;
      continue;
    }
    if (isIdent(c)) {
      let j = i;
      while (j < src.length && isIdent(src[j])) j++;
      const word = src.slice(i, j);
      out.push({ kind: C_KW.has(word) ? "kw" : /^[0-9]/.test(word) ? "num" : "id", text: word });
      i = j;
      continue;
    }
    if (/[0-9]/.test(c)) {
      let j = i;
      while (j < src.length && /[0-9a-fA-FxX.]/.test(src[j])) j++;
      out.push({ kind: "num", text: src.slice(i, j) });
      i = j;
      continue;
    }
    out.push({ kind: "other", text: c });
    i++;
  }
  return out;
}

function renderPanes(): void {
  const toks = tokenize(SAMPLE);
  let left = "";
  let right = "";
  for (const t of toks) {
    const text = esc(t.text).replace(/\n/g, "\n");
    if (t.kind === "kw") {
      left += `<span class="tok-kw-c">${text}</span>`;
      const custom = customs.get(t.text);
      const shown = custom && custom !== t.text ? custom : t.text;
      right += `<span class="tok-kw">${esc(shown)}</span>`;
    } else if (t.kind === "str") {
      left += `<span class="tok-str">${text}</span>`;
      right += `<span class="tok-str">${text}</span>`;
    } else if (t.kind === "num") {
      left += `<span class="tok-num">${text}</span>`;
      right += `<span class="tok-num">${text}</span>`;
    } else if (t.kind === "com") {
      left += `<span class="tok-com">${text}</span>`;
      right += `<span class="tok-com">${text}</span>`;
    } else {
      left += text;
      right += text;
    }
  }
  el<HTMLPreElement>("#codeC").innerHTML = left;
  el<HTMLPreElement>("#codeX").innerHTML = right;
}

function refreshCount(): void {
  let n = 0;
  const seen = new Map<string, string>();
  let dup = "";
  for (const k of KEYWORDS) {
    const v = (customs.get(k.eng) ?? "").trim();
    if (v && v !== k.eng) {
      n++;
      if (seen.has(v)) dup = v;
      seen.set(v, k.eng);
    }
  }
  el("#wordCount").textContent = String(n);
  const inputs = document.querySelectorAll<HTMLInputElement>(".kw-input");
  inputs.forEach((inp) => {
    const v = inp.value.trim();
    inp.classList.toggle("dup", Boolean(v && v !== inp.dataset.eng && dup === v));
  });
  el("#statusText").textContent = dup ? `关键词「${dup}」重复了` : "待生成";
  el(".statusbar").classList.toggle("bad", Boolean(dup));
}

function buildTable(): void {
  const body = document.querySelector("#kwTable tbody");
  if (!body) return;
  body.innerHTML = KEYWORDS.map(
    (k, idx) => `
    <tr>
      <td class="eng">${k.eng}<span class="fam">${k.fam !== k.eng ? k.fam : ""}</span></td>
      <td><input class="kw-input" data-eng="${k.eng}" value="${esc(customs.get(k.eng) ?? "")}" spellcheck="false" /></td>
      <td><button class="reset" data-idx="${idx}" title="恢复默认">↺</button></td>
    </tr>`
  ).join("");

  body.querySelectorAll<HTMLInputElement>(".kw-input").forEach((inp) => {
    inp.addEventListener("input", () => {
      customs.set(inp.dataset.eng ?? "", inp.value);
      renderPanes();
      refreshCount();
    });
  });
  body.querySelectorAll<HTMLButtonElement>(".reset").forEach((btn) => {
    btn.addEventListener("click", () => {
      const k = KEYWORDS[Number(btn.dataset.idx)];
      customs.set(k.eng, k.cn);
      const inp = body.querySelector<HTMLInputElement>(`.kw-input[data-eng="${k.eng}"]`);
      if (inp) inp.value = k.cn;
      renderPanes();
      refreshCount();
    });
  });
}

function buildPresets(): void {
  const host = el("#presets");
  host.innerHTML = PRESETS.map(
    (p, i) => `<button class="preset${i === 0 ? " active" : ""}" data-i="${i}">${p.name}</button>`
  ).join("");
  host.querySelectorAll<HTMLButtonElement>(".preset").forEach((btn) => {
    btn.addEventListener("click", () => {
      host.querySelectorAll(".preset").forEach((b) => b.classList.remove("active"));
      btn.classList.add("active");
      const preset = PRESETS[Number(btn.dataset.i)];
      for (const k of KEYWORDS) {
        customs.set(k.eng, preset.map[k.eng] ?? k.eng);
      }
      buildTable();
      renderPanes();
      refreshCount();
    });
  });
}

type Step = { name: string; ok: boolean; detail: string; ms: number };
type Resp = {
  ok: boolean;
  message: string;
  out_dir: string;
  exe_path: string;
  exe_size: number;
  steps: Step[];
  tree: string;
  ir: string;
  demo_code: string;
  demo_out: string;
  self_check: string;
};

function renderSteps(resp: Resp): void {
  const pane = el("#pane-steps");
  const cards = resp.steps
    .map(
      (s) => `
    <div class="step ${s.ok ? "ok" : "bad"}">
      <span class="ico">${s.ok ? "✓" : "✕"}</span>
      <span class="name">${esc(s.name)}</span>
      <span class="detail">${esc(s.detail)}</span>
      <span class="ms">${s.ms} ms</span>
    </div>`
    )
    .join("");
  const result = resp.ok
    ? `<div class="result-card">
        <h3>${esc(resp.message)}</h3>
        <p>编译器：<code>${esc(resp.exe_path)}</code>（${(resp.exe_size / 1024).toFixed(0)} KB）<br/>
        自举校验：${esc(resp.self_check)}<br/>
        示例输出：<code>${esc(resp.demo_out || "（无）")}</code></p>
      </div>`
    : `<div class="result-card" style="border-color:rgba(248,113,113,.35);background:linear-gradient(135deg,rgba(248,113,113,.12),rgba(248,113,113,.04))">
        <h3 style="color:#fca5a5">${esc(resp.message)}</h3>
        <p>看上面哪一步红了，把日志发给我。</p>
      </div>`;
  pane.innerHTML = `<div class="steps">${cards}</div>${result}`;
}

async function generate(): Promise<void> {
  const btn = el<HTMLButtonElement>("#genBtn");
  const status = el("#statusText");
  const name = el<HTMLInputElement>("#langName").value.trim() || "我的语言";
  if (name !== lastName) {
    lastName = name;
  }

  const map = KEYWORDS.map((k) => ({
    eng: k.eng,
    custom: (customs.get(k.eng) ?? "").trim(),
  })).filter((p) => p.custom && p.custom !== p.eng);

  btn.classList.add("busy");
  status.textContent = "正在生成：写入词表 → 编译 → 自举校验 → 跑示例 …";
  el(".statusbar").classList.remove("bad", "ok");

  try {
    const resp = await invoke<Resp>("generate", { req: { name, map } });
    lastOutDir = resp.out_dir;
    renderSteps(resp);
    el<HTMLPreElement>("#demoCode").textContent = resp.demo_code || "—";
    el<HTMLPreElement>("#treeOut").textContent = resp.tree || "—";
    el<HTMLPreElement>("#irOut").textContent = resp.ir || "—";
    el<HTMLButtonElement>("#openBtn").disabled = false;
    status.textContent = resp.ok
      ? `完成：${resp.self_check}`
      : resp.message;
    el(".statusbar").classList.toggle("ok", resp.ok);
    el(".statusbar").classList.toggle("bad", !resp.ok);
    if (resp.ok) switchTab("steps");
  } catch (e) {
    const msg = String(e);
    status.textContent = msg;
    el(".statusbar").classList.add("bad");
    el("#pane-steps").innerHTML = `<div class="empty">✕ ${esc(msg)}</div>`;
  } finally {
    btn.classList.remove("busy");
  }
}

function switchTab(tab: string): void {
  document.querySelectorAll<HTMLButtonElement>("#tabbar button").forEach((b) => {
    b.classList.toggle("active", b.dataset.tab === tab);
  });
  document.querySelectorAll<HTMLElement>(".tabpane").forEach((p) => {
    p.classList.toggle("active", p.id === `pane-${tab}`);
  });
}

window.addEventListener("DOMContentLoaded", () => {
  for (const k of KEYWORDS) customs.set(k.eng, k.cn);
  buildPresets();
  buildTable();
  renderPanes();
  refreshCount();

  el<HTMLButtonElement>("#genBtn").addEventListener("click", () => {
    void generate();
  });

  el<HTMLButtonElement>("#openBtn").addEventListener("click", () => {
    if (lastOutDir) void invoke("open_path", { path: lastOutDir });
  });

  document.querySelectorAll<HTMLButtonElement>("#tabbar button").forEach((b) => {
    b.addEventListener("click", () => switchTab(b.dataset.tab ?? "steps"));
  });
});
