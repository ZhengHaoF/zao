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

/** 示例里用到的标识符：按每套词表换成对应的写法（后端生成 demo.c 时同样按这套映射替换） */
const ID_KEYS = [
  "snake", "len", "score", "dir", "food", "alive", "w", "h", "auto", "frames",
  "newDir", "oldDir", "head", "row", "col", "newHead", "k", "key", "cell", "mark",
  "feed", "draw", "waitTick", "argc", "argv",
];

type LangDef = { name: string; map: Record<string, string>; idents: Record<string, string> };

function ids(list: string[]): Record<string, string> {
  return Object.fromEntries(ID_KEYS.map((k, i) => [k, list[i]]));
}

const LANGS: LangDef[] = [
  {
    name: "纯英文",
    map: {},
    idents: {},
  },
  {
    name: "中文",
    map: Object.fromEntries(KEYWORDS.map((k) => [k.eng, k.cn])),
    idents: ids(["蛇", "长", "得分", "方向", "食物", "活", "宽", "高", "自动", "帧", "新方向", "旧方向",
      "头", "行", "列", "新头", "k", "键", "格", "是", "放食物", "画", "等一拍", "参数个数", "参数表"]),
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
    idents: ids(["蛇形", "长", "得分", "方向", "食", "存", "宽", "高", "自动", "帧", "新方向", "旧方向",
      "首", "行", "列", "新首", "k", "键", "格", "是", "投食", "绘", "候一瞬", "参数个数", "参数表"]),
  },
  {
    name: "韩语",
    map: {
      int: "정수", char: "문자", void: "비어", uint8_t: "무8", uint16_t: "무16",
      uint32_t: "무32", uint64_t: "무64", if: "만약", else: "아니면", while: "동안",
      switch: "선택", case: "경우", default: "기본", break: "탈출", goto: "이동",
      return: "반환", sizeof: "크기", struct: "구조체", enum: "열거", class: "클래스",
      new: "새로", extern: "외부",
      open: "열기", read: "읽기", creat: "만들기", write: "쓰기", lseek: "위치", close: "닫기",
      fopen: "파일열기", fwrite: "파일쓰기", fread: "파일읽기", fclose: "파일닫기",
      strlen: "길이", printf: "출력", malloc: "할당", memset: "비우기", memcmp: "블록비교",
      realloc: "재할당", free: "해제", memcpy: "블록복사", strcpy: "문자열복사",
      strncpy: "문자열복사N", strcmp: "문자열비교", strncmp: "문자열비교N", strcat: "문자열연결",
      strrchr: "마지막글자", strchr: "글자찾기", strdup: "복제", exit: "종료",
      getch: "키읽기", kbhit: "키확인", system: "명령",
    },
    idents: ids(["뱀", "몸길이", "점수", "방향", "먹이", "살아", "너비", "높이", "자동", "프레임",
      "새방향", "옛방향", "머리", "행", "열", "새머리", "k", "키", "격자", "있음",
      "먹이놓기", "그리기", "잠깐쉼", "인수개수", "인수표"]),
  },
  {
    name: "世界语",
    map: {
      int: "entjero", char: "signo", void: "malplena", uint8_t: "sen8", uint16_t: "sen16",
      uint32_t: "sen32", uint64_t: "sen64", if: "se", else: "alie", while: "dum",
      switch: "laŭ", case: "okazo", default: "defaŭlta", break: "rompi", goto: "salti",
      return: "reveni", sizeof: "grandeco", struct: "strukturo", enum: "enumeracio",
      class: "klaso", new: "nova", extern: "ekstera",
      open: "malfermi", read: "legi", creat: "krei", write: "skribi", lseek: "lokigi",
      close: "fermi", fopen: "malfermiF", fwrite: "skribiF", fread: "legiF", fclose: "fermiF",
      strlen: "longo", printf: "presi", malloc: "rezervi", memset: "nuligi", memcmp: "kompari",
      realloc: "relokigi", free: "lasi", memcpy: "kopii", strcpy: "kopiiS", strncpy: "kopiiN",
      strcmp: "kompariS", strncmp: "kompariSN", strcat: "kunigi", strrchr: "lastaSigno",
      strchr: "troviSignon", strdup: "duobligi", exit: "eliri", getch: "preniKlavon",
      kbhit: "klavoAtendas", system: "sistemo",
    },
    idents: ids(["serpento", "korpolongo", "poentaro", "direkto", "manĝaĵo", "viva", "larĝo",
      "alto", "aŭtomata", "kadroj", "novaDirekto", "malnovaDirekto", "kapo", "vico", "kolumno",
      "novaKapo", "k", "ŝlosilo", "ĉelo", "jes", "metiManĝaĵon", "desegni", "atendiPaŝon",
      "argNombro", "argTabelo"]),
  },
  {
    name: "梵文",
    map: {
      int: "पूर्णांक", char: "अक्षर", void: "रिक्त", uint8_t: "अ8", uint16_t: "अ16",
      uint32_t: "अ32", uint64_t: "अ64", if: "यदि", else: "अन्यथा", while: "यावत्",
      switch: "चयन", case: "प्रकरण", default: "पूर्वनिर्धारित", break: "भंग", goto: "गमन",
      return: "निवर्तन", sizeof: "आकार", struct: "संरचना", enum: "सूची", class: "वर्ग",
      new: "नव", extern: "बाह्य",
      open: "उद्घाटन", read: "पठन", creat: "निर्माण", write: "लेखन", lseek: "स्थिति",
      close: "समापन", fopen: "फोल्क", fwrite: "फलेख", fread: "फपठ", fclose: "फसमापन",
      strlen: "लम्बाक्षर", printf: "मुद्रण", malloc: "स्मृतिकोष", memset: "शून्यकरण",
      memcmp: "स्मृतितुलना", realloc: "पुनर्निवेश", free: "मुक्त", memcpy: "स्मृतिप्रति",
      strcpy: "पाठप्रति", strncpy: "पाठप्रतिएन", strcmp: "पाठतुलना", strncmp: "पाठतुलनाएन",
      strcat: "पाठयोजन", strrchr: "अन्तिमाक्षर", strchr: "अक्षरखोज", strdup: "प्रतिलिपि",
      exit: "निर्गम", getch: "कुंजीपठन", kbhit: "कुंजीजाँच", system: "तंत्र",
    },
    idents: ids(["सर्प", "देहलम्बा", "अंक", "दिशा", "भोजन", "जीवित", "चौड़ाई", "ऊँचाई",
      "स्वचालित", "चित्र", "नवदिशा", "पूर्वदिशा", "मस्तक", "पंक्ति", "स्तम्भ", "नवमस्तक",
      "k", "कुंजी", "कोष्ठ", "है", "भोजनरखो", "चित्रण", "क्षणरुको", "तर्कसंख्या", "तर्कसूची"]),
  },
  {
    name: "切罗基语",
    map: {
      int: "ᎢᎾᏔ", char: "ᏣᎭᎠᎵ", void: "ᏊᎣᎢᏓ", uint8_t: "ᎤᎢᎾᏔ8ᎠᏔ", uint16_t: "ᎤᎢᎾᏔ16ᎠᏔ",
      uint32_t: "ᎤᎢᎾᏔ32ᎠᏔ", uint64_t: "ᎤᎢᎾᏔ64ᎠᏔ", if: "ᎢᏉ", else: "ᎡᎳᏏᎡ", while: "ᏪᎭᎢᎳᎡ",
      switch: "ᏏᏪᎢᏔᏣᎭ", case: "ᏣᎠᏏᎡ", default: "ᏓᎡᏉᎠᎤᎳᏔ", break: "ᏆᎵᎡᎠᎧ",
      goto: "ᎦᎣᏔᎣ", return: "ᎵᎡᏔᎤᎵᎾ", sizeof: "ᏏᎢᏌᎡᎣᏉ", struct: "ᏏᏔᎵᎤᏣᏔ",
      enum: "ᎡᎾᎤᎹ", class: "ᏣᎳᎠᏏᏏ", new: "ᎾᎡᏪ", extern: "ᎡᏍᏔᎡᎵᎾ",
      open: "ᎣᏇᎡᎾ", read: "ᎵᎡᎠᏓ", creat: "ᏣᎵᎡᎠᏔ", write: "ᏪᎵᎢᏔᎡ", lseek: "ᎳᏏᎡᎡᎧ",
      close: "ᏣᎳᎣᏏᎡ", fopen: "ᏉᎣᏇᎡᎾ", fwrite: "ᏉᏪᎵᎢᏔᎡ", fread: "ᏉᎵᎡᎠᏓ",
      fclose: "ᏉᏣᎳᎣᏏᎡ", strlen: "ᏏᏔᎵᎳᎡᎾ", printf: "ᏇᎵᎢᎾᏔᏉ", malloc: "ᎹᎠᎳᎳᎣᏣ",
      memset: "ᎹᎡᎹᏏᎡᏔ", memcmp: "ᎹᎡᎹᏣᎹᏇ", realloc: "ᎵᎡᎠᎳᎳᎣᏣ", free: "ᏉᎵᎡᎡ",
      memcpy: "ᎹᎡᎹᏣᏇᏯ", strcpy: "ᏏᏔᎵᏣᏇᏯ", strncpy: "ᏏᏔᎵᎾᏣᏇᏯ", strcmp: "ᏏᏔᎵᏣᎹᏇ",
      strncmp: "ᏏᏔᎵᎾᏣᎹᏇ", strcat: "ᏏᏔᎵᏣᎠᏔ", strrchr: "ᏏᏔᎵᎵᏣᎭᎵ", strchr: "ᏏᏔᎵᏣᎭᎵ",
      strdup: "ᏏᏔᎵᏓᎤᏇ", exit: "ᎡᏍᎢᏔ", getch: "ᎦᎡᏔᏣᎭ", kbhit: "ᎧᏆᎭᎢᏔ", system: "ᏏᏯᏏᏔᎡᎹ",
    },
    idents: ids(["ᏍᏆ", "ᎳᎡᎾ", "ᏏᏣᎣᎵᎡ", "ᏓᎢᎵ", "ᏉᎣᎣᏓ", "ᎠᎳᎢᏊᎡ", "Ꮺ", "Ꭽ",
      "ᎠᎤᏔᎣ", "ᏉᎵᎠᎹᎡᏏ", "ᎾᎡᏪᏓᎢᎵ", "ᎣᎳᏓᏓᎢᎵ", "ᎭᎡᎠᏓ", "ᎵᎣᏪ", "ᏣᎣᎳ", "ᎾᎡᏪᎭᎡᎠᏓ",
      "Ꭷ", "ᎧᎡᏯ", "ᏣᎡᎳᎳ", "ᎹᎠᎵᎧ", "ᏉᎡᎡᏓ", "ᏓᎵᎠᏪ", "ᏪᎠᎢᏔᏔᎢᏣᎧ", "ᎠᎵᎦᏣ", "ᎠᎵᎦᏊ"]),
  },
];

/** 一个标签页：预设语言或自定义语言，各自持有词表、标识符与语言名 */
type Tab = { name: string; preset: boolean; map: Record<string, string>; idents: Record<string, string>; langName: string };

const tabs: Tab[] = LANGS.map((l) => ({
  name: l.name,
  preset: true,
  map: { ...l.map },
  idents: { ...l.idents },
  langName: "我的语言",
}));

let active = 0;
const customs = new Map<string, string>();
let identMap: Record<string, string> = {};

const SAMPLE = `int *snake;
int len;
int score;
int dir;
int food;
int alive;
int w;
int h;
int auto;
int frames;
int newDir;
int oldDir;

void feed()
{
    int k;
    int hit;
    food = (food * 7 + 13) % (w * h);
    hit = 1;
    while (hit)
    {
        hit = 0;
        k = 0;
        while (k < len) { if (snake[k] == food) { hit = 1; } k = k + 1; }
        if (hit) { food = (food + 1) % (w * h); }
    }
}

void draw()
{
    int row;
    int col;
    int k;
    int cell;
    int mark;
    row = 0;
    while (row < h)
    {
        printf("|");
        col = 0;
        while (col < w)
        {
            cell = row * w + col;
            mark = 0;
            k = 0;
            while (k < len) { if (snake[k] == cell) { mark = 1; } k = k + 1; }
            if (mark) { if (cell == snake[0]) { printf("@"); } else { printf("#"); } }
            else { if (cell == food) { printf("*"); } else { printf(" "); } }
            col = col + 1;
        }
        printf("|\\n");
        row = row + 1;
    }
}

void waitTick()
{
    system("ping -n 1 127.0.0.1 > nul");
}

int main(int argc, char **argv)
{
    int k;
    int key;
    int head;
    int row;
    int col;
    int newHead;
    w = 38;
    h = 20;
    snake = (int *)malloc(38 * 20 * 4);
    len = 3;
    score = 0;
    dir = 0;
    oldDir = 0;
    alive = 1;
    auto = 0;
    frames = 0;
    if (argc > 1) { auto = 1; }
    row = h / 2;
    col = w / 2;
    head = row * w + col;
    snake[0] = head; snake[1] = head - 1; snake[2] = head - 2;
    food = head + w;
    feed();
    system("cls");
    while (alive)
    {
        if (auto == 0) { draw(); }
        if (auto == 0) { printf("score %d   len %d   arrows / WASD  Q quit\\n", score, len); }
        if (auto == 0) { waitTick(); }
        if (auto) { frames = frames + 1; if (frames > 24) { alive = 0; } }
        if (auto)
        {
            head = snake[0]; row = head / w; col = head % w;
            if (dir == 0) { if (col >= w - 1) { dir = 1; } }
            if (dir == 1) { if (row >= h - 1) { dir = 2; } }
            if (dir == 2) { if (col <= 0) { dir = 3; } }
            if (dir == 3) { if (row <= 0) { dir = 0; } }
        }
        newDir = dir;
        while (_kbhit())
        {
            key = _getch();
            if (key == 224)
            {
                key = _getch();
                if (key == 72) { newDir = 3; }
                if (key == 80) { newDir = 1; }
                if (key == 75) { newDir = 2; }
                if (key == 77) { newDir = 0; }
            }
            else
            {
                if (key == 119) { newDir = 3; }
                if (key == 115) { newDir = 1; }
                if (key == 97) { newDir = 2; }
                if (key == 100) { newDir = 0; }
                if (key == 113) { alive = 0; }
            }
        }
        if (alive)
        {
            if (newDir == (oldDir + 2) % 4) { newDir = oldDir; }
            dir = newDir;
            oldDir = dir;
            head = snake[0];
            row = head / w;
            col = head % w;
            if (dir == 0) { col = col + 1; }
            if (dir == 1) { row = row + 1; }
            if (dir == 2) { col = col - 1; }
            if (dir == 3) { row = row - 1; }
            if (row < 0) { alive = 0; }
            else { if (row >= h) { alive = 0; } }
            if (col < 0) { alive = 0; }
            else { if (col >= w) { alive = 0; } }
            if (alive)
            {
                newHead = row * w + col;
                k = 1;
                while (k < len)
                {
                    if (snake[k] == newHead) { alive = 0; }
                    k = k + 1;
                }
                if (alive)
                {
                    if (newHead == food) { len = len + 1; score = score + 1; feed(); }
                    k = len - 1;
                    while (k > 0) { snake[k] = snake[k - 1]; k = k - 1; }
                    snake[0] = newHead;
                }
            }
        }
        if (auto == 0) { system("cls"); }
    }
    draw();
    printf("game over   score %d   len %d\\n", score, len);
    return 0;
}`;

const C_KW = new Set(KEYWORDS.map((k) => k.eng));

// 母本里这两个函数的原词带下划线，表里对外叫 getch / kbhit
const KW_ALIAS: Record<string, string> = { _getch: "getch", _kbhit: "kbhit" };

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
      const canon = KW_ALIAS[t.text];
      if (canon) {
        const custom = customs.get(canon);
        right += esc(custom && custom !== canon ? custom : t.text);
      } else {
        right += esc(imap[t.text] ?? t.text);
      }
    } else {
      left += text;
      right += text;
    }
  }
  el<HTMLPreElement>("#codeC").innerHTML = left;
  el<HTMLPreElement>("#codeX").innerHTML = right;
}

/**
 * 左右两栏是同一份代码，行数一一对应：
 * 竖向 1:1 跟随（第 N 行永远对齐），横向按可滚动比例对齐（两栏内容宽度不同）。
 */
function bindScrollSync(): void {
  const left = el<HTMLPreElement>("#codeC");
  const right = el<HTMLPreElement>("#codeX");
  const follow = (from: HTMLPreElement, to: HTMLPreElement): void => {
    if (to.scrollTop !== from.scrollTop) to.scrollTop = from.scrollTop;
    const fromMax = from.scrollWidth - from.clientWidth;
    const toMax = to.scrollWidth - to.clientWidth;
    const target = fromMax > 0 && toMax > 0 ? Math.round((from.scrollLeft / fromMax) * toMax) : 0;
    if (Math.abs(to.scrollLeft - target) > 2) to.scrollLeft = target;
  };
  left.addEventListener("scroll", () => follow(left, right), { passive: true });
  right.addEventListener("scroll", () => follow(right, left), { passive: true });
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
      <td><button class="reset" data-idx="${idx}" title="把这一项恢复成英文原词">↺</button></td>
    </tr>`;
  });
  body.innerHTML = html;

  body.querySelectorAll<HTMLInputElement>(".kw-input").forEach((inp) => {
    inp.addEventListener("input", () => {
      customs.set(inp.dataset.eng ?? "", inp.value);
      renderPanes();
      refreshCount();
      saveStore();
    });
  });
  body.querySelectorAll<HTMLButtonElement>(".reset").forEach((btn) => {
    btn.addEventListener("click", () => {
      const k = KEYWORDS[Number(btn.dataset.idx)];
      customs.set(k.eng, "");
      const inp = body.querySelector<HTMLInputElement>(`.kw-input[data-eng="${k.eng}"]`);
      if (inp) inp.value = "";
      renderPanes();
      refreshCount();
      saveStore();
    });
  });
}

/* ---------- 标签页 ---------- */

function renderTabs(): void {
  const host = el("#presets");
  host.innerHTML = tabs
    .map(
      (t, i) =>
        `<button class="preset${i === active ? " active" : ""}${t.preset ? "" : " custom"}" data-i="${i}">${esc(t.name)}</button>`
    )
    .join("");
  host.querySelectorAll<HTMLButtonElement>(".preset").forEach((btn) => {
    const i = Number(btn.dataset.i);
    btn.addEventListener("click", () => switchTo(i));
    btn.addEventListener("contextmenu", (ev) => {
      ev.preventDefault();
      if (tabs[i].preset) {
        flash("预设标签不能改名；先「添加」一个自定义标签再改", "bad");
        return;
      }
      openMenu(i, ev.clientX, ev.clientY);
    });
  });
}

function saveActive(): void {
  const t = tabs[active];
  const m: Record<string, string> = {};
  for (const k of KEYWORDS) {
    const v = (customs.get(k.eng) ?? "").trim();
    if (v) m[k.eng] = v;
  }
  t.map = m;
  t.langName = el<HTMLInputElement>("#langName").value;
}

function loadActive(): void {
  const t = tabs[active];
  for (const k of KEYWORDS) customs.set(k.eng, t.map[k.eng] ?? "");
  identMap = t.idents;
  el<HTMLInputElement>("#langName").value = t.langName || "我的语言";
}

function switchTo(i: number): void {
  if (i === active) return;
  saveActive();
  active = i;
  loadActive();
  renderTabs();
  buildTable();
  renderPanes();
  refreshCount();
  closeMenu();
  saveStore();
}

const CUSTOM_NAME = "自定义语言";

/* ---------- 标签页持久化（关掉再打开不丢改动） ---------- */

const STORE_KEY = "zao.tabs.v2";

function saveStore(): void {
  try {
    saveActive();
    localStorage.setItem(
      STORE_KEY,
      JSON.stringify({
        active,
        tabs: tabs.map((t) => ({
          name: t.name,
          preset: t.preset,
          map: t.map,
          idents: t.idents,
          langName: t.langName,
        })),
      })
    );
  } catch {
    /* 存储不可用时忽略 */
  }
}

function loadStore(): boolean {
  try {
    const raw = localStorage.getItem(STORE_KEY);
    if (!raw) return false;
    const data = JSON.parse(raw) as { active?: number; tabs?: Tab[] };
    const list = data.tabs;
    if (!Array.isArray(list) || list.length === 0) return false;
    // 预设清单变过（比如新增了语言）就不复用旧存档，避免少掉预设
    if (!LANGS.every((l) => list.some((t) => t.name === l.name))) return false;
    tabs.length = 0;
    for (const t of list) {
      tabs.push({
        name: String(t.name ?? "自定义语言"),
        preset: Boolean(t.preset),
        map: t.map ?? {},
        idents: t.idents ?? {},
        langName: t.langName ?? "我的语言",
      });
    }
    active = Math.min(Math.max(0, Number(data.active) || 0), tabs.length - 1);
    return true;
  } catch {
    return false;
  }
}

function addTab(): void {
  saveActive();
  if (tabs.some((t) => t.name === CUSTOM_NAME)) {
    flash(`已经有「${CUSTOM_NAME}」了：右键它改名，再点添加`, "bad");
    return;
  }
  const src = tabs[active];
  tabs.push({
    name: CUSTOM_NAME,
    preset: false,
    map: { ...src.map },
    idents: { ...src.idents },
    langName: src.langName,
  });
  active = tabs.length - 1;
  loadActive();
  renderTabs();
  buildTable();
  renderPanes();
  refreshCount();
  flash(`已添加「${CUSTOM_NAME}」，词表复制自「${src.name}」`, "ok");
  saveStore();
}

/* ---------- 右键菜单 ---------- */

let menuIndex = -1;

function openMenu(i: number, x: number, y: number): void {
  menuIndex = i;
  const menu = el("#ctxMenu");
  menu.classList.remove("hidden");
  menu.style.left = `${Math.min(x, window.innerWidth - 140)}px`;
  menu.style.top = `${Math.min(y, window.innerHeight - 90)}px`;
}

function closeMenu(): void {
  el("#ctxMenu").classList.add("hidden");
  menuIndex = -1;
}

function openRename(index: number): void {
  const t = tabs[index];
  const modal = el("#modal");
  const input = el<HTMLInputElement>("#renameInput");
  const err = el("#renameErr");
  input.value = t.name;
  err.textContent = "";
  modal.classList.remove("hidden");
  input.focus();
  input.select();
  modal.dataset.index = String(index);
}

function closeRename(): void {
  el("#modal").classList.add("hidden");
}

function commitRename(): void {
  const modal = el("#modal");
  const index = Number(modal.dataset.index);
  const value = el<HTMLInputElement>("#renameInput").value.trim();
  const err = el("#renameErr");
  if (!value) {
    err.textContent = "名字不能为空";
    return;
  }
  if (value.length > 24) {
    err.textContent = "最多 24 个字";
    return;
  }
  if (tabs.some((t, i) => i !== index && t.name === value)) {
    err.textContent = "已经有同名标签了";
    return;
  }
  tabs[index].name = value;
  closeRename();
  renderTabs();
  flash(`标签改名为「${value}」`, "ok");
  saveStore();
}

function deleteTab(index: number): void {
  const t = tabs[index];
  if (t.preset) return;
  if (tabs.length === 1) return;
  tabs.splice(index, 1);
  if (index === active) {
    active = Math.max(0, index - 1);
    loadActive();
  } else if (index < active) {
    active -= 1;
  }
  renderTabs();
  buildTable();
  renderPanes();
  refreshCount();
  flash(`已删除「${t.name}」`, "ok");
  saveStore();
}

/* ---------- 导入 / 导出 ---------- */

function flash(text: string, kind: "ok" | "bad" | ""): void {
  el("#statusText").textContent = text;
  el(".statusbar").classList.remove("ok", "bad");
  if (kind) el(".statusbar").classList.add(kind);
}

type ZaoWord = { eng: string; scope: string; word: string };
type ZaoProject = { format: string; name: string; preset: string; words: ZaoWord[] };

async function exportZao(): Promise<void> {
  saveActive();
  const name = el<HTMLInputElement>("#langName").value.trim() || "我的语言";
  const words: ZaoWord[] = KEYWORDS.map((k) => ({
    eng: k.eng,
    scope: k.sys ? "system" : "keyword",
    word: (customs.get(k.eng) ?? "").trim() || k.eng,
  }));
  try {
    const saved = await invoke<string>("export_zao", { name, preset: tabs[active].name, words });
    if (saved) flash(`已导出：${saved}`, "ok");
  } catch (e) {
    flash(String(e), "bad");
  }
}

async function importZao(): Promise<void> {
  try {
    const proj = await invoke<ZaoProject | null>("import_zao");
    if (!proj) return;
    saveActive();
    const base = (proj.name || "导入").trim() || "导入";
    let name = base;
    let n = 2;
    while (tabs.some((t) => t.name === name)) name = `${base} (${n++})`;
    const known = LANGS.find((l) => l.name === proj.preset);
    const map: Record<string, string> = {};
    const byEng = new Map(KEYWORDS.map((k) => [k.eng, k]));
    let applied = 0;
    const unknown: string[] = [];
    for (const w of proj.words) {
      if (!byEng.has(w.eng)) {
        unknown.push(w.eng);
        continue;
      }
      const v = (w.word ?? "").trim();
      if (v && v !== w.eng) map[w.eng] = v;
      applied++;
    }
    tabs.push({ name, preset: false, map, idents: { ...(known?.idents ?? {}) }, langName: proj.name || "我的语言" });
    active = tabs.length - 1;
    loadActive();
    renderTabs();
    buildTable();
    renderPanes();
    refreshCount();
    const tail = unknown.length ? `，${unknown.length} 项当前版本不认识（已跳过）` : "";
    flash(`已导入「${proj.name}」到新标签「${name}」：${applied} 项${tail}`, unknown.length ? "bad" : "ok");
  } catch (e) {
    flash(String(e), "bad");
  }
}

/* ---------- 生成 ---------- */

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
  saveActive();
  const name = el<HTMLInputElement>("#langName").value.trim() || "我的语言";

  const map = KEYWORDS.map((k) => ({
    eng: k.eng,
    custom: (customs.get(k.eng) ?? "").trim(),
  })).filter((p) => p.custom && p.custom !== p.eng);

  btn.classList.add("busy");
  status.textContent = "正在生成：写入词表 → 编译 → 自举校验 → 跑示例 …";
  el(".statusbar").classList.remove("bad", "ok");

  try {
    const resp = await invoke<Resp>("generate", { req: { name, map, idents: identMap } });
    lastOutDir = resp.out_dir;
    renderSteps(resp);
    el<HTMLPreElement>("#demoCode").textContent = resp.demo_code || "—";
    el<HTMLPreElement>("#treeOut").textContent = resp.tree || "—";
    el<HTMLPreElement>("#irOut").textContent = resp.ir || "—";
    el<HTMLButtonElement>("#openBtn").disabled = false;
    status.textContent = resp.ok ? `完成：${resp.self_check}` : resp.message;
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
  loadStore();
  loadActive();
  renderTabs();
  buildTable();
  renderPanes();
  bindScrollSync();
  refreshCount();

  el<HTMLButtonElement>("#genBtn").addEventListener("click", () => void generate());
  el<HTMLButtonElement>("#addBtn").addEventListener("click", addTab);
  el<HTMLButtonElement>("#importBtn").addEventListener("click", () => void importZao());
  el<HTMLButtonElement>("#exportBtn").addEventListener("click", () => void exportZao());

  el<HTMLButtonElement>("#openBtn").addEventListener("click", () => {
    if (lastOutDir) void invoke("open_path", { path: lastOutDir });
  });

  document.querySelectorAll<HTMLButtonElement>("#tabbar button").forEach((b) => {
    b.addEventListener("click", () => switchTab(b.dataset.tab ?? "steps"));
  });

  el("#ctxMenu").querySelectorAll<HTMLButtonElement>("button").forEach((b) => {
    b.addEventListener("click", () => {
      const idx = menuIndex;
      const act = b.dataset.act;
      closeMenu();
      if (idx < 0) return;
      if (act === "rename") openRename(idx);
      if (act === "delete") deleteTab(idx);
    });
  });

  el("#renameOk").addEventListener("click", commitRename);
  el("#renameCancel").addEventListener("click", closeRename);
  el<HTMLInputElement>("#renameInput").addEventListener("keydown", (ev) => {
    if (ev.key === "Enter") commitRename();
    if (ev.key === "Escape") closeRename();
  });
  el("#modal").addEventListener("click", (ev) => {
    if (ev.target === el("#modal")) closeRename();
  });
  el("#modal").addEventListener("contextmenu", (ev) => ev.preventDefault());

  window.addEventListener("click", (ev) => {
    const menu = el("#ctxMenu");
    if (!menu.classList.contains("hidden") && !menu.contains(ev.target as Node)) closeMenu();
  });
  window.addEventListener("blur", closeMenu);
});
