import { invoke } from "@tauri-apps/api/core";

type KwDef = { eng: string; fam: string; cn: string; group: string; sys?: boolean };

const KEYWORDS: KwDef[] = [
  { eng: "int", fam: "int", cn: "整型", group: "类型" },
  { eng: "char", fam: "char", cn: "字符", group: "类型" },
  { eng: "void", fam: "char", cn: "空", group: "类型" },
  { eng: "uint8_t", fam: "uint8_t", cn: "字节8", group: "类型" },
  { eng: "uint16_t", fam: "uint16_t", cn: "字节16", group: "类型" },
  { eng: "uint32_t", fam: "uint32_t", cn: "字节32", group: "类型" },
  { eng: "uint64_t", fam: "uint64_t", cn: "字节64", group: "类型" },
  { eng: "if", fam: "if", cn: "若", group: "流程" },
  { eng: "else", fam: "else", cn: "否则", group: "流程" },
  { eng: "while", fam: "while", cn: "当", group: "流程" },
  { eng: "switch", fam: "switch", cn: "选择", group: "流程" },
  { eng: "case", fam: "case", cn: "分支", group: "流程" },
  { eng: "default", fam: "default", cn: "默认", group: "流程" },
  { eng: "break", fam: "break", cn: "跳出", group: "流程" },
  { eng: "goto", fam: "goto", cn: "跳转", group: "跳转" },
  { eng: "return", fam: "return", cn: "返", group: "跳转" },
  { eng: "sizeof", fam: "sizeof", cn: "取大小", group: "跳转" },
  { eng: "struct", fam: "struct", cn: "结构", group: "结构" },
  { eng: "enum", fam: "enum", cn: "枚举", group: "结构" },
  { eng: "class", fam: "class", cn: "类", group: "结构" },
  { eng: "new", fam: "new", cn: "新", group: "结构" },
  { eng: "extern", fam: "extern", cn: "外部", group: "结构" },

  { eng: "open", fam: "open", cn: "打开", group: "系统函数", sys: true },
  { eng: "read", fam: "read", cn: "读取", group: "系统函数", sys: true },
  { eng: "creat", fam: "creat", cn: "建立", group: "系统函数", sys: true },
  { eng: "write", fam: "write", cn: "写入", group: "系统函数", sys: true },
  { eng: "lseek", fam: "lseek", cn: "定位", group: "系统函数", sys: true },
  { eng: "close", fam: "close", cn: "关闭", group: "系统函数", sys: true },
  { eng: "fopen", fam: "fopen", cn: "开文件", group: "系统函数", sys: true },
  { eng: "fwrite", fam: "fwrite", cn: "写文件", group: "系统函数", sys: true },
  { eng: "fread", fam: "fread", cn: "读文件", group: "系统函数", sys: true },
  { eng: "fclose", fam: "fclose", cn: "关文件", group: "系统函数", sys: true },
  { eng: "strlen", fam: "strlen", cn: "长度", group: "系统函数", sys: true },
  { eng: "printf", fam: "printf", cn: "打印", group: "系统函数", sys: true },
  { eng: "malloc", fam: "malloc", cn: "分配", group: "系统函数", sys: true },
  { eng: "memset", fam: "memset", cn: "清零", group: "系统函数", sys: true },
  { eng: "memcmp", fam: "memcmp", cn: "比较块", group: "系统函数", sys: true },
  { eng: "realloc", fam: "realloc", cn: "再分配", group: "系统函数", sys: true },
  { eng: "free", fam: "free", cn: "释放", group: "系统函数", sys: true },
  { eng: "memcpy", fam: "memcpy", cn: "复制块", group: "系统函数", sys: true },
  { eng: "strcpy", fam: "strcpy", cn: "复制串", group: "系统函数", sys: true },
  { eng: "strncpy", fam: "strncpy", cn: "复制串N", group: "系统函数", sys: true },
  { eng: "strcmp", fam: "strcmp", cn: "比较串", group: "系统函数", sys: true },
  { eng: "strncmp", fam: "strncmp", cn: "比较串N", group: "系统函数", sys: true },
  { eng: "strcat", fam: "strcat", cn: "拼接串", group: "系统函数", sys: true },
  { eng: "strrchr", fam: "strrchr", cn: "末字符", group: "系统函数", sys: true },
  { eng: "strchr", fam: "strchr", cn: "找字符", group: "系统函数", sys: true },
  { eng: "strdup", fam: "strdup", cn: "堆复制", group: "系统函数", sys: true },
  { eng: "exit", fam: "exit", cn: "退出", group: "系统函数", sys: true },
  { eng: "getch", fam: "getch", cn: "取键", group: "系统函数", sys: true },
  { eng: "kbhit", fam: "kbhit", cn: "有键", group: "系统函数", sys: true },
  { eng: "system", fam: "system", cn: "清屏", group: "系统函数", sys: true },
];

const PRESETS: { name: string; map: Record<string, string> }[] = [
  {
    name: "中文",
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
      open: "启", read: "阅", creat: "建", write: "书", lseek: "移", close: "合",
      fopen: "启卷", fwrite: "书卷", fread: "阅卷", fclose: "合卷", strlen: "度",
      printf: "曰", malloc: "索", memset: "涤", memcmp: "校", realloc: "续索",
      free: "释", memcpy: "传", strcpy: "誊", strncpy: "誊节", strcmp: "辨",
      strncmp: "辨节", strcat: "缀", strrchr: "末寻", strchr: "寻", strdup: "摹",
      exit: "归", getch: "受键", kbhit: "候键", system: "清屏",
    },
  },
];

let currentPreset = PRESETS[0].name;

// 示例里的标识符（不是关键字，只是演示用名字）：按预设换成中文/文言写法
const IDENTS: Record<string, Record<string, string>> = {
  中文: { snake: "蛇形", row: "行", col: "列", base: "基", r: "行号", c: "列号", argc: "参数个数", argv: "参数表" },
  文言文: { snake: "蛇形", row: "行", col: "列", base: "基", r: "行号", c: "列号", argc: "参数个数", argv: "参数表" },
};
let identMap: Record<string, string> = IDENTS[PRESETS[0].name] ?? {};

const SAMPLE = `int snake(int row, int col)
{
    int base;
    base = row * 5;
    if (row % 2 == 0)
    {
        return base + col + 1;
    }
    return base + 5 - col;
}

int main(int argc, char **argv)
{
    int r;
    int c;
    r = 0;
    while (r < 5)
    {
        c = 0;
        while (c < 5)
        {
            printf("%3d", snake(r, c));
            c = c + 1;
        }
        printf("\\n");
        r = r + 1;
    }
    return 0;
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
  const imap = identMap;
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
    } else if (t.kind === "id") {
      left += text;
      right += esc(imap[t.text] ?? t.text);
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
  el("#wordCount").textContent = `${n}/${KEYWORDS.length}`;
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
  let html = "";
  let group = "";
  let gCount = 0;
  KEYWORDS.forEach((k, idx) => {
    if (k.group !== group) {
      group = k.group;
      gCount = KEYWORDS.filter((x) => x.group === group).length;
      html += `<tr class="grouphdr"><td colspan="3">${group}<span class="gnum">${gCount}</span></td></tr>`;
    }
    html += `
    <tr>
      <td class="eng">${k.eng}</td>
      <td><input class="kw-input" data-eng="${k.eng}" placeholder="${esc(k.eng)}" value="${esc(customs.get(k.eng) ?? "")}" spellcheck="false" /></td>
      <td><button class="reset" data-idx="${idx}" title="恢复默认">↺</button></td>
    </tr>`;
  });
  body.innerHTML = html;

  body.querySelectorAll<HTMLInputElement>(".kw-input").forEach((inp) => {
    inp.addEventListener("input", () => {
      customs.set(inp.dataset.eng ?? "", inp.value);
      markCustomPreset();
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
    (p, i) => `<button class="preset${p.name === currentPreset ? " active" : ""}" data-i="${i}">${p.name}</button>`
  ).join("");
  host.querySelectorAll<HTMLButtonElement>(".preset").forEach((btn) => {
    btn.addEventListener("click", () => {
      host.querySelectorAll(".preset").forEach((b) => b.classList.remove("active"));
      btn.classList.add("active");
      const preset = PRESETS[Number(btn.dataset.i)];
      currentPreset = preset.name;
      identMap = IDENTS[preset.name] ?? {};
      for (const k of KEYWORDS) {
        customs.set(k.eng, preset.map[k.eng] ?? "");
      }
      buildTable();
      renderPanes();
      refreshCount();
    });
  });
}

function markCustomPreset(): void {
  currentPreset = "自定义";
  document.querySelectorAll("#presets .preset").forEach((b) => b.classList.remove("active"));
}

function flash(text: string, kind: "ok" | "bad" | ""): void {
  el("#statusText").textContent = text;
  el(".statusbar").classList.remove("ok", "bad");
  if (kind) el(".statusbar").classList.add(kind);
}

type ZaoWord = { eng: string; scope: string; word: string };
type ZaoProject = { format: string; name: string; preset: string; words: ZaoWord[] };

async function exportZao(): Promise<void> {
  const name = el<HTMLInputElement>("#langName").value.trim() || "我的语言";
  const words: ZaoWord[] = KEYWORDS.map((k) => ({
    eng: k.eng,
    scope: k.sys ? "system" : "keyword",
    word: (customs.get(k.eng) ?? "").trim() || k.eng,
  }));
  try {
    const saved = await invoke<string>("export_zao", { name, preset: currentPreset, words });
    if (saved) flash(`已导出：${saved}`, "ok");
  } catch (e) {
    flash(String(e), "bad");
  }
}

async function importZao(): Promise<void> {
  try {
    const proj = await invoke<ZaoProject | null>("import_zao");
    if (!proj) return;
    let applied = 0;
    const unknown: string[] = [];
    const byEng = new Map(KEYWORDS.map((k) => [k.eng, k]));
    for (const w of proj.words) {
      if (!byEng.has(w.eng)) {
        unknown.push(w.eng);
        continue;
      }
      customs.set(w.eng, (w.word ?? "").trim());
      applied++;
    }
    el<HTMLInputElement>("#langName").value = proj.name || "我的语言";
    currentPreset = PRESETS.some((p) => p.name === proj.preset) ? proj.preset : "自定义";
    identMap = IDENTS[currentPreset] ?? {};
    buildPresets();
    buildTable();
    renderPanes();
    refreshCount();
    const tail = unknown.length ? `，${unknown.length} 项当前版本不认识（已跳过）` : "";
    flash(`已导入「${proj.name}」：${applied} 项${tail}`, unknown.length ? "bad" : "ok");
  } catch (e) {
    flash(String(e), "bad");
  }
}

function newProject(): void {
  for (const k of KEYWORDS) customs.set(k.eng, "");
  el<HTMLInputElement>("#langName").value = "我的语言";
  currentPreset = "自定义";
  identMap = {};
  buildPresets();
  buildTable();
  renderPanes();
  refreshCount();
  flash("已新建空白语言：词表全英文，按需逐项改写", "ok");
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

  el<HTMLButtonElement>("#newBtn").addEventListener("click", newProject);
  el<HTMLButtonElement>("#importBtn").addEventListener("click", () => void importZao());
  el<HTMLButtonElement>("#exportBtn").addEventListener("click", () => void exportZao());

  el<HTMLButtonElement>("#openBtn").addEventListener("click", () => {
    if (lastOutDir) void invoke("open_path", { path: lastOutDir });
  });

  document.querySelectorAll<HTMLButtonElement>("#tabbar button").forEach((b) => {
    b.addEventListener("click", () => switchTab(b.dataset.tab ?? "steps"));
  });
});
