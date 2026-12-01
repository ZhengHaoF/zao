use serde::{Deserialize, Serialize};
use std::collections::HashMap;
use std::fs;
use std::path::Path;
use std::process::Command;
use std::time::{Instant, SystemTime, UNIX_EPOCH};
use tauri::Manager;
use tauri_plugin_dialog::DialogExt;

#[cfg(target_os = "windows")]
use std::os::windows::process::CommandExt;

/// 母本编译器源码与可执行文件，编译期嵌入，运行时释放
const MOTHER_C: &[u8] = include_bytes!("../assets/mother.c");
const MOTHER_EXE: &[u8] = include_bytes!("../assets/mother.exe");
const ANCHOR: &str = "    sym_add_sysfunc(OPEN";
const SYS_ANCHOR: &str = "sym_add_sysfunc(EXIT, \"exit\");";
const CREATE_NO_WINDOW: u32 = 0x0800_0000;

#[derive(Deserialize, Clone)]
pub struct KeywordPair {
    pub eng: String,
    pub custom: String,
}

#[derive(Deserialize)]
pub struct GenReq {
    pub name: String,
    pub map: Vec<KeywordPair>,
}

#[derive(Serialize, Clone)]
pub struct Step {
    pub name: String,
    pub ok: bool,
    pub detail: String,
    pub ms: u64,
}

#[derive(Serialize)]
pub struct GenResp {
    pub ok: bool,
    pub message: String,
    pub out_dir: String,
    pub exe_path: String,
    pub exe_size: u64,
    pub steps: Vec<Step>,
    pub tree: String,
    pub ir: String,
    pub demo_code: String,
    pub demo_out: String,
    pub self_check: String,
}

/// 英文关键词 -> 词元编码名（与母本 enum KEYWORD_CODES 一致）
fn code_of(eng: &str) -> Option<&'static str> {
    Some(match eng {
        "int" => "KW_INT",
        "char" => "KW_CHAR",
        "void" => "KW_CHAR",
        "uint8_t" => "KW_UINT8",
        "uint16_t" => "KW_UINT16",
        "uint32_t" => "KW_UINT32",
        "uint64_t" => "KW_UINT64",
        "if" => "KW_IF",
        "else" => "KW_ELSE",
        "while" => "KW_WHILE",
        "switch" => "KW_SWITCH",
        "case" => "KW_CASE",
        "default" => "KW_DEFAULT",
        "break" => "KW_BREAK",
        "goto" => "KW_GOTO",
        "return" => "KW_RETURN",
        "sizeof" => "KW_SIZEOF",
        "struct" => "KW_STRUCT",
        "enum" => "KW_ENUM",
        "class" => "KW_CLASS",
        "new" => "KW_NEW",
        "extern" => "KW_EXTERN",
        _ => return None,
    })
}

/// 30 个系统函数：源码里的英文调用名 -> 母本中的编码常量（顺序即 PE 导入表顺序，不可调换）
const SYS_FUNCS: &[(&str, &str)] = &[
    ("open", "OPEN"),
    ("read", "READ"),
    ("creat", "CREA"),
    ("write", "WRIT"),
    ("lseek", "LSEE"),
    ("close", "CLOS"),
    ("fopen", "FOPE"),
    ("fwrite", "FWRI"),
    ("fread", "FREA"),
    ("fclose", "FCLO"),
    ("strlen", "STRL"),
    ("printf", "PRTF"),
    ("malloc", "MALC"),
    ("memset", "MSET"),
    ("memcmp", "MCMP"),
    ("realloc", "REAL"),
    ("free", "FREE"),
    ("memcpy", "MCPY"),
    ("strcpy", "SCPY"),
    ("strncpy", "SNCP"),
    ("strcmp", "SCMP"),
    ("strncmp", "SNCM"),
    ("strcat", "SCAT"),
    ("strrchr", "SRCH"),
    ("strchr", "SCHR"),
    ("strdup", "SDUP"),
    ("exit", "EXIT"),
    ("getch", "GETK"),
    ("kbhit", "HBIT"),
    ("system", "CLRS"),
];

fn sys_code_of(eng: &str) -> Option<&'static str> {
    SYS_FUNCS.iter().find(|(n, _)| *n == eng).map(|(_, c)| *c)
}

/// 目标词的语义家族（关键字按家族归一，系统函数按函数名区分）
fn target_family(eng: &str) -> Option<String> {
    if let Some(c) = code_of(eng) {
        Some(family(c).to_string())
    } else if sys_code_of(eng).is_some() {
        Some(format!("fn:{}", eng))
    } else {
        None
    }
}

/// 某个写法已经被占用的家族（中英文关键字 + 27 个系统函数名）
fn used_family(word: &str) -> Option<String> {
    if let Some(c) = existing_code(word) {
        Some(family(c).to_string())
    } else if SYS_FUNCS.iter().any(|(n, _)| *n == word) {
        Some(format!("fn:{}", word))
    } else if let Some((_, canon)) = SYS_ENG_ALIASES.iter().find(|(w, _)| *w == word) {
        Some(format!("fn:{}", canon))
    } else {
        None
    }
}

fn fam_label(fam: &str) -> String {
    match fam.strip_prefix("fn:") {
        Some(f) => format!("系统函数 {}", f),
        None => fam.to_string(),
    }
}

/// 现有关键词 -> 编码（用于冲突检测）
fn existing_code(word: &str) -> Option<&'static str> {
    code_of(word)
}

/// 编码名 -> 语义家族
fn family(code: &str) -> &'static str {
    match code {
        "KW_INT" => "int",
        "KW_CHAR" => "char",
        "KW_UINT8" => "uint8_t",
        "KW_UINT16" => "uint16_t",
        "KW_UINT32" => "uint32_t",
        "KW_UINT64" => "uint64_t",
        "KW_IF" => "if",
        "KW_ELSE" => "else",
        "KW_WHILE" => "while",
        "KW_SWITCH" => "switch",
        "KW_CASE" => "case",
        "KW_DEFAULT" => "default",
        "KW_BREAK" => "break",
        "KW_GOTO" => "goto",
        "KW_RETURN" => "return",
        "KW_SIZEOF" => "sizeof",
        "KW_STRUCT" => "struct",
        "KW_ENUM" => "enum",
        "KW_CLASS" => "class",
        "KW_NEW" => "new",
        "KW_EXTERN" => "extern",
        _ => "other",
    }
}

const RESERVED: &[&str] = &[
    "main", "start", "self", "printf", "malloc", "free", "memset", "memcmp", "memcpy", "realloc",
    "fopen", "fwrite", "fread", "fclose", "strlen", "strcpy", "strncpy", "strcmp", "strncmp",
    "strcat", "strrchr", "strchr", "strdup", "exit", "open", "read", "creat", "write", "lseek",
    "close", "_getch", "_kbhit",
];

/// 母本里这两个系统函数注册的原词带下划线（`_getch` / `_kbhit`），
/// 表里对外叫 `getch` / `kbhit`。带下划线的拼写同样不能被占用，
/// 否则两个 token 会抢同一个词。
const SYS_ENG_ALIASES: &[(&str, &str)] = &[("_getch", "getch"), ("_kbhit", "kbhit")];

fn validate_word(w: &str) -> Result<(), String> {
    if w.is_empty() {
        return Err("关键词不能为空".into());
    }
    if w.chars().count() > 16 {
        return Err(format!("「{}」太长（最多 16 个字符）", w));
    }
    for c in w.chars() {
        if c.is_whitespace() {
            return Err(format!("「{}」不能包含空格", w));
        }
        if c.is_ascii() && !(c.is_ascii_alphanumeric() || c == '_') {
            return Err(format!("「{}」含非法字符「{}」：只允许字母、数字、下划线、汉字", w, c));
        }
    }
    if let Some(c) = w.chars().next() {
        if c.is_ascii_digit() {
            return Err(format!("「{}」不能以数字开头", w));
        }
    }
    if RESERVED.contains(&w) {
        return Err(format!("「{}」是保留字（系统函数名/入口名），换一个", w));
    }
    Ok(())
}

fn sanitize(name: &str) -> String {
    let s: String = name
        .chars()
        .map(|c| match c {
            '\\' | '/' | ':' | '*' | '?' | '"' | '<' | '>' | '|' | ' ' => '_',
            c => c,
        })
        .collect();
    if s.is_empty() { "lang".to_string() } else { s }
}

fn run_tool(exe: &Path, args: &[String], cwd: &Path) -> Result<(i32, String), String> {
    let mut cmd = Command::new(exe);
    cmd.args(args).current_dir(cwd);
    #[cfg(target_os = "windows")]
    cmd.creation_flags(CREATE_NO_WINDOW);
    let out = cmd
        .output()
        .map_err(|e| format!("启动 {} 失败：{}", exe.display(), e))?;
    let mut txt = String::from_utf8_lossy(&out.stdout).into_owned();
    txt.push_str(&String::from_utf8_lossy(&out.stderr));
    Ok((out.status.code().unwrap_or(-1), txt))
}

/// 生成要连起好几次子进程（几百毫秒到数秒），必须离开主线程跑：
/// 同步 command 会占住主线程，界面卡住、转圈动画也停。
/// 所以这里只做转发，真正的流水线在阻塞线程池里执行。
#[tauri::command]
async fn generate(app: tauri::AppHandle, req: GenReq) -> Result<GenResp, String> {
    tauri::async_runtime::spawn_blocking(move || generate_pipeline(app, req))
        .await
        .map_err(|e| format!("生成任务异常中断：{e}"))?
}

fn generate_pipeline(app: tauri::AppHandle, req: GenReq) -> Result<GenResp, String> {
    let name = req.name.trim().to_string();
    if name.is_empty() {
        return Err("先给语言起个名字".into());
    }
    if name.chars().count() > 24 {
        return Err("语言名太长了（最多 24 字）".into());
    }

    // 1. 校验并整理词表
    let mut words: Vec<(bool, String, String)> = Vec::new(); // (是否系统函数, 编码, 你的写法)
    let mut by_eng: HashMap<String, String> = HashMap::new();
    for p in &req.map {
        let fam = target_family(&p.eng).ok_or_else(|| format!("未知关键词：{}", p.eng))?;
        let (is_sys, code) = match (sys_code_of(&p.eng), code_of(&p.eng)) {
            (Some(c), _) => (true, c),
            (None, Some(c)) => (false, c),
            (None, None) => unreachable!(),
        };
        let custom = p.custom.trim().to_string();
        if custom.is_empty() || custom == p.eng {
            continue;
        }
        validate_word(&custom)?;
        if let Some(existing) = used_family(&custom) {
            if existing != fam {
                return Err(format!(
                    "「{}」已经被用作 {} 的写法，换一个词吧",
                    custom,
                    fam_label(&existing)
                ));
            }
            by_eng.insert(p.eng.clone(), custom.clone());
            continue; // 同义重复，不用再加
        }
        if words.iter().any(|(_, _, w)| w == &custom) {
            return Err(format!("关键词「{}」重复了", custom));
        }
        by_eng.insert(p.eng.clone(), custom.clone());
        words.push((is_sys, code.to_string(), custom));
    }

    // 2. 准备母本与输出目录
    let base = app.path().app_data_dir().map_err(|e| e.to_string())?;
    let mother_dir = base.join("mother");
    fs::create_dir_all(&mother_dir).map_err(|e| e.to_string())?;
    let mother_exe = mother_dir.join("mother.exe");
    let stale = match fs::metadata(&mother_exe) {
        Ok(m) => m.len() != MOTHER_EXE.len() as u64,
        Err(_) => true,
    };
    if stale {
        fs::write(&mother_exe, MOTHER_EXE).map_err(|e| format!("释放母本编译器失败：{}", e))?;
    }

    let stamp = SystemTime::now()
        .duration_since(UNIX_EPOCH)
        .map(|d| d.as_secs())
        .unwrap_or(0);
    let out_dir = base
        .join("output")
        .join(format!("{}-{}", sanitize(&name), stamp));
    fs::create_dir_all(&out_dir).map_err(|e| e.to_string())?;

    let mut steps: Vec<Step> = Vec::new();

    // 3. 生成带新词表的源码
    let t0 = Instant::now();
    let mother_src = String::from_utf8_lossy(MOTHER_C).into_owned();
    let mut kw_insert = String::new();
    let mut fn_insert = String::new();
    for (is_sys, code, word) in &words {
        if *is_sys {
            fn_insert.push_str(&format!("    sym_add_sysfunc({},\"{}\");\r\n", code, word));
        } else {
            kw_insert.push_str(&format!("    sym_add_keyword({},\"{}\");\r\n", code, word));
        }
    }
    let pos = mother_src
        .find(ANCHOR)
        .ok_or("母本源码里找不到词表锚点，母本可能被改坏了")?;
    let line_start = mother_src[..pos].rfind('\n').map(|i| i + 1).unwrap_or(0);
    let mut src = String::with_capacity(mother_src.len() + kw_insert.len() + fn_insert.len());
    src.push_str(&mother_src[..line_start]);
    src.push_str(&kw_insert);
    src.push_str(&mother_src[line_start..]);

    // 系统函数别名插在母本注册块末尾（EXIT 之后）
    if !fn_insert.is_empty() {
        let fpos = src
            .find(SYS_ANCHOR)
            .ok_or("母本源码里找不到系统函数锚点，母本可能被改坏了")?;
        let fend = src[fpos..].find('\n').map(|i| fpos + i + 1).unwrap_or(src.len());
        src.insert_str(fend, &fn_insert);
    }

    // 版本文案改成「这门语言自己的」：名字用你填的，其余固定文案
    // （母本源码里 main() 的这几行是字符串常量，词表替换碰不到，只能在这里改写）
    let safe_name: String = name.chars().filter(|c| *c != '"' && *c != '\\').collect();
    let mut rebranded = 0usize;
    for (from, to) in [
        (
            "g_project_name = \"Zao\";",
            format!("g_project_name = \"{}\";", safe_name),
        ),
        (
            "g_copyright = \"(C) 2026 Zao Language Works\";",
            "g_copyright = \"由造语言工作台生成\";".to_string(),
        ),
        (
            "g_project_info = \"Usage: lang -t pe -o out.exe src.c\\n\";",
            "g_project_info = \"用法：lang.exe -t pe -o 输出.exe 源码.c\\n\";".to_string(),
        ),
    ] {
        if src.contains(from) {
            src = src.replace(from, &to);
            rebranded += 1;
        }
    }

    let src_path = out_dir.join("lang_src.c");
    fs::write(&src_path, src.as_bytes()).map_err(|e| e.to_string())?;
    let kw_count = words.iter().filter(|(s, _, _)| !*s).count();
    let fn_count = words.len() - kw_count;
    steps.push(Step {
        name: "① 写入关键词表".into(),
        ok: true,
        detail: format!(
            "关键字 {} · 系统函数 {} · 源码 {} KB{}",
            kw_count,
            fn_count,
            src.len() / 1024,
            if rebranded == 3 {
                String::new()
            } else {
                format!(" · 横幅仅替换 {}/3", rebranded)
            }
        ),
        ms: t0.elapsed().as_millis() as u64,
    });

    // 4. 用母本编译出第一版
    let t1 = Instant::now();
    let exe_path = out_dir.join("lang.exe");
    let (code, log) = run_tool(
        &mother_exe,
        &[
            "-t".into(),
            "pe".into(),
            "-o".into(),
            exe_path.to_string_lossy().into_owned(),
            src_path.to_string_lossy().into_owned(),
        ],
        &out_dir,
    )?;
    let compiled = code == 0 && exe_path.exists();
    steps.push(Step {
        name: "② 母本编译出第一版".into(),
        ok: compiled,
        detail: if compiled {
            format!("{} 字节", fs::metadata(&exe_path).map(|m| m.len()).unwrap_or(0))
        } else {
            log.lines().take(4).collect::<Vec<_>>().join(" / ")
        },
        ms: t1.elapsed().as_millis() as u64,
    });
    if !compiled {
        return Ok(GenResp {
            ok: false,
            message: "编译失败".into(),
            out_dir: out_dir.to_string_lossy().into_owned(),
            exe_path: String::new(),
            exe_size: 0,
            steps,
            tree: String::new(),
            ir: String::new(),
            demo_code: String::new(),
            demo_out: String::new(),
            self_check: String::new(),
        });
    }

    // 5. 自举：新编译器编译自己，比对字节
    let t2 = Instant::now();
    let self_exe = out_dir.join("self_check.exe");
    let (code2, _log2) = run_tool(
        &exe_path,
        &[
            "-t".into(),
            "pe".into(),
            "-o".into(),
            self_exe.to_string_lossy().into_owned(),
            src_path.to_string_lossy().into_owned(),
        ],
        &out_dir,
    )?;
    let a = fs::read(&exe_path).unwrap_or_default();
    let b = fs::read(&self_exe).unwrap_or_default();
    let same = code2 == 0 && !a.is_empty() && a == b;
    let self_check = if same {
        "逐字节一致 · 自举收敛 ✅".to_string()
    } else if code2 != 0 {
        "自编译失败 ❌".to_string()
    } else {
        let diff = a.iter().zip(b.iter()).position(|(x, y)| x != y).unwrap_or(0);
        format!("不一致 ❌ 首个差异在 0x{:X}", diff)
    };
    steps.push(Step {
        name: "③ 自举比对".into(),
        ok: same,
        detail: format!("{} · {} 字节", self_check, a.len()),
        ms: t2.elapsed().as_millis() as u64,
    });

    // 6. 用新语言写示例，编译 + 运行：打印 5×5 蛇形矩阵
    let t3 = Instant::now();
    let w = |eng: &str| -> String {
        // getch / kbhit 在母本里注册的原词带下划线，没自定义时得用它俩，
        // 否则模板里写 "kbhit()" 会直接编译失败。
        by_eng.get(eng).cloned().unwrap_or_else(|| {
            SYS_ENG_ALIASES
                .iter()
                .find(|(_, canon)| *canon == eng)
                .map(|(registered, _)| registered.to_string())
                .unwrap_or_else(|| eng.to_string())
        })
    };
    let demo_tpl = r##"$INT *蛇;
$INT 长;
$INT 得分;
$INT 方向;
$INT 食物;
$INT 活;
$INT 宽;
$INT 高;
$INT 自动;
$INT 帧;
$INT 新方向;
$INT 旧方向;

$VOID 放食物()
{
    $INT k;
    $INT 撞;
    食物 = (食物 * 7 + 13) % (宽 * 高);
    撞 = 1;
    $WHILE (撞)
    {
        撞 = 0;
        k = 0;
        $WHILE (k < 长) { $IF (蛇[k] == 食物) { 撞 = 1; } k = k + 1; }
        $IF (撞) { 食物 = (食物 + 1) % (宽 * 高); }
    }
}

$VOID 画()
{
    $INT 行;
    $INT 列;
    $INT k;
    $INT 格;
    $INT 是;
    行 = 0;
    $WHILE (行 < 高)
    {
        $PRINTF("|");
        列 = 0;
        $WHILE (列 < 宽)
        {
            格 = 行 * 宽 + 列;
            是 = 0;
            k = 0;
            $WHILE (k < 长) { $IF (蛇[k] == 格) { 是 = 1; } k = k + 1; }
            $IF (是) { $IF (格 == 蛇[0]) { $PRINTF("@"); } $ELSE { $PRINTF("#"); } }
            $ELSE { $IF (格 == 食物) { $PRINTF("*"); } $ELSE { $PRINTF(" "); } }
            列 = 列 + 1;
        }
        $PRINTF("|\n");
        行 = 行 + 1;
    }
}

$VOID 等一秒()
{
    $SYSTEM("ping -n 2 127.0.0.1 > nul");
}

$INT main($INT 参数个数, $CHAR **参数表)
{
    $INT k;
    $INT 键;
    $INT 头;
    $INT 行;
    $INT 列;
    $INT 新头;
    宽 = 38;
    高 = 20;
    蛇 = ($INT *)$MALLOC(38 * 20 * 4);
    长 = 3;
    得分 = 0;
    方向 = 0;
    旧方向 = 0;
    活 = 1;
    自动 = 0;
    帧 = 0;
    $IF (参数个数 > 1) { 自动 = 1; }
    行 = 高 / 2;
    列 = 宽 / 2;
    头 = 行 * 宽 + 列;
    蛇[0] = 头; 蛇[1] = 头 - 1; 蛇[2] = 头 - 2;
    食物 = 头 + 宽;
    放食物();
    $SYSTEM("cls");
    $WHILE (活)
    {
        $IF (自动 == 0) { 画(); }
        $IF (自动 == 0) { $PRINTF("得分 %d   长度 %d   方向键 / WASD 转向，Q 退出\n", 得分, 长); }
        $IF (自动 == 0) { 等一秒(); }
        $IF (自动) { 帧 = 帧 + 1; $IF (帧 > 24) { 活 = 0; } }
        $IF (自动)
        {
            头 = 蛇[0]; 行 = 头 / 宽; 列 = 头 % 宽;
            $IF (方向 == 0) { $IF (列 >= 宽 - 1) { 方向 = 1; } }
            $IF (方向 == 1) { $IF (行 >= 高 - 1) { 方向 = 2; } }
            $IF (方向 == 2) { $IF (列 <= 0) { 方向 = 3; } }
            $IF (方向 == 3) { $IF (行 <= 0) { 方向 = 0; } }
        }
        新方向 = 方向;
        $WHILE ($KBHIT())
        {
            键 = $GETCH();
            $IF (键 == 224)
            {
                键 = $GETCH();
                $IF (键 == 72) { 新方向 = 3; }
                $IF (键 == 80) { 新方向 = 1; }
                $IF (键 == 75) { 新方向 = 2; }
                $IF (键 == 77) { 新方向 = 0; }
            }
            $ELSE
            {
                $IF (键 == 119) { 新方向 = 3; }
                $IF (键 == 115) { 新方向 = 1; }
                $IF (键 == 97) { 新方向 = 2; }
                $IF (键 == 100) { 新方向 = 0; }
                $IF (键 == 113) { 活 = 0; }
            }
        }
        $IF (活)
        {
            $IF (新方向 == (旧方向 + 2) % 4) { 新方向 = 旧方向; }
            方向 = 新方向;
            旧方向 = 方向;
            头 = 蛇[0];
            行 = 头 / 宽;
            列 = 头 % 宽;
            $IF (方向 == 0) { 列 = 列 + 1; }
            $IF (方向 == 1) { 行 = 行 + 1; }
            $IF (方向 == 2) { 列 = 列 - 1; }
            $IF (方向 == 3) { 行 = 行 - 1; }
            $IF (行 < 0) { 活 = 0; }
            $ELSE { $IF (行 >= 高) { 活 = 0; } }
            $IF (列 < 0) { 活 = 0; }
            $ELSE { $IF (列 >= 宽) { 活 = 0; } }
            $IF (活)
            {
                新头 = 行 * 宽 + 列;
                k = 0;
                $WHILE (k < 长)
                {
                    $IF (蛇[k] == 新头) { 活 = 0; }
                    k = k + 1;
                }
                $IF (活)
                {
                    $IF (新头 == 食物) { 长 = 长 + 1; 得分 = 得分 + 1; 放食物(); }
                    k = 长 - 1;
                    $WHILE (k > 0) { 蛇[k] = 蛇[k - 1]; k = k - 1; }
                    蛇[0] = 新头;
                }
            }
        }
        $IF (自动 == 0) { $SYSTEM("cls"); }
    }
    画();
    $PRINTF("游戏结束   得分 %d   长度 %d\n", 得分, 长);
    $RETURN 0;
}"##;
    let demo = demo_tpl
        .replace("$INT", &w("int"))
        .replace("$CHAR", &w("char"))
        .replace("$IF", &w("if"))
        .replace("$WHILE", &w("while"))
        .replace("$RETURN", &w("return"))
        .replace("$PRINTF", &w("printf"))
        .replace("$VOID", &w("void"))
        .replace("$ELSE", &w("else"))
        .replace("$MALLOC", &w("malloc"))
        .replace("$GETCH", &w("getch"))
        .replace("$KBHIT", &w("kbhit"))
        .replace("$SYSTEM", &w("system"))
        .replace("\r\n", "\n")
        .replace('\n', "\r\n");
    let trace_tpl = r##"$INT *蛇;
$INT main()
{
    $INT i;
    蛇 = ($INT *)$MALLOC(12);
    蛇[0] = 34; 蛇[1] = 33; 蛇[2] = 32;
    i = 0;
    $WHILE (i < 3)
    {
        $PRINTF("%d,%d\n", 蛇[i] / 16, 蛇[i] % 16);
        i = i + 1;
    }
    $RETURN 0;
}"##;
    let trace = trace_tpl
        .replace("$INT", &w("int"))
        .replace("$MALLOC", &w("malloc"))
        .replace("$WHILE", &w("while"))
        .replace("$PRINTF", &w("printf"))
        .replace("$RETURN", &w("return"))
        .replace("\r\n", "\n")
        .replace('\n', "\r\n");
    let trace_src = out_dir.join("trace.c");
    fs::write(&trace_src, trace.as_bytes()).map_err(|e| e.to_string())?;
    let demo_src = out_dir.join("demo.c");
    fs::write(&demo_src, demo.as_bytes()).map_err(|e| e.to_string())?;
    let demo_exe = out_dir.join("demo.exe");
    let (code3, _l3) = run_tool(
        &exe_path,
        &[
            "-t".into(),
            "pe".into(),
            "-o".into(),
            demo_exe.to_string_lossy().into_owned(),
            demo_src.to_string_lossy().into_owned(),
        ],
        &out_dir,
    )?;
    let mut demo_out = String::new();
    if code3 == 0 && demo_exe.exists() {
        let (_c, out) = run_tool(&demo_exe, &["auto".into()], &out_dir)?;
        demo_out = out.trim().to_string();
    }
    steps.push(Step {
        name: "④ 示例编译运行".into(),
        ok: code3 == 0,
        detail: if demo_out.is_empty() {
            "编译成功，无输出".into()
        } else if demo_out.lines().count() > 8 {
            format!("输出 {} 行棋面，见「示例代码」标签", demo_out.lines().count())
        } else {
            let flat = demo_out
                .lines()
                .map(|l| l.split_whitespace().collect::<Vec<_>>().join(" "))
                .filter(|l| !l.is_empty())
                .collect::<Vec<_>>()
                .join(" / ");
            format!("输出：{}", flat)
        },
        ms: t3.elapsed().as_millis() as u64,
    });

    // 7. 抓语法树与虚拟指令（顺便展示编译过程）
    let (_ca, tree) = run_tool(
        &exe_path,
        &["-a".into(), trace_src.to_string_lossy().into_owned()],
        &out_dir,
    )
    .unwrap_or((0, String::new()));
    let (_cd, ir) = run_tool(
        &exe_path,
        &["-d".into(), trace_src.to_string_lossy().into_owned()],
        &out_dir,
    )
    .unwrap_or((0, String::new()));

    // 8. 语言包配置
    let manifest = serde_json::json!({
        "name": name,
        "compiler": "lang.exe",
        "source": "lang_src.c",
        "demo": "demo.c",
        "keywords": words.iter().map(|(is_sys, code, w)| {
            serde_json::json!({
                "code": code,
                "word": w,
                "scope": if *is_sys { "system" } else { "keyword" }
            })
        }).collect::<Vec<_>>(),
        "note": "词表为并集模式：英文原词仍可用，保证编译器可自举；系统函数别名只改词法写法，PE 导入名不变。"
    });
    fs::write(
        out_dir.join("lang.json"),
        serde_json::to_string_pretty(&manifest).unwrap_or_default(),
    )
    .map_err(|e| e.to_string())?;

    let exe_size = fs::metadata(&exe_path).map(|m| m.len()).unwrap_or(0);
    Ok(GenResp {
        ok: same,
        message: if same {
            format!("「{}」已生成：能编译自己，也能编你写的程序", name)
        } else {
            "生成了，但自举比对没通过——把日志发我看看".to_string()
        },
        out_dir: out_dir.to_string_lossy().into_owned(),
        exe_path: exe_path.to_string_lossy().into_owned(),
        exe_size,
        steps,
        tree: tree.chars().take(6000).collect(),
        ir: ir.chars().take(4000).collect(),
        demo_code: demo,
        demo_out,
        self_check,
    })
}

#[tauri::command]
fn open_path(path: String) -> Result<(), String> {
    Command::new("explorer")
        .arg(path)
        .spawn()
        .map(|_| ())
        .map_err(|e| e.to_string())
}

/// .zao 工程文件：只存词表与语言名，不含产物
#[derive(Serialize, Deserialize, Clone)]
pub struct ZaoWord {
    pub eng: String,
    #[serde(default)]
    pub scope: String,
    pub word: String,
}

#[derive(Serialize, Deserialize, Clone)]
pub struct ZaoProject {
    pub format: String,
    pub name: String,
    #[serde(default)]
    pub preset: String,
    pub words: Vec<ZaoWord>,
}

const ZAO_FORMAT: &str = "zao/1";

fn sanitize_file_name(s: &str) -> String {
    let cleaned: String = s
        .chars()
        .map(|c| match c {
            '\\' | '/' | ':' | '*' | '?' | '"' | '<' | '>' | '|' => '_',
            _ => c,
        })
        .collect();
    let t = cleaned.trim();
    if t.is_empty() { "我的语言".to_string() } else { t.to_string() }
}

#[tauri::command]
fn export_zao(
    app: tauri::AppHandle,
    name: String,
    preset: String,
    words: Vec<ZaoWord>,
) -> Result<String, String> {
    let display = if name.trim().is_empty() { "我的语言".to_string() } else { name.trim().to_string() };
    let proj = ZaoProject {
        format: ZAO_FORMAT.to_string(),
        name: display.clone(),
        preset,
        words,
    };
    let json = serde_json::to_string_pretty(&proj).map_err(|e| format!("序列化失败：{e}"))?;

    let picked = app
        .dialog()
        .file()
        .add_filter("造语言工程", &["zao"])
        .set_file_name(format!("{}.zao", sanitize_file_name(&display)))
        .blocking_save_file();

    let Some(fp) = picked else {
        return Ok(String::new());
    };
    let path = fp.into_path().map_err(|e| format!("路径无效：{e}"))?;
    fs::write(&path, json).map_err(|e| format!("写入失败：{e}"))?;
    Ok(path.to_string_lossy().into_owned())
}

#[tauri::command]
fn import_zao(app: tauri::AppHandle) -> Result<Option<ZaoProject>, String> {
    let picked = app
        .dialog()
        .file()
        .add_filter("造语言工程", &["zao"])
        .blocking_pick_file();

    let Some(fp) = picked else {
        return Ok(None);
    };
    let path = fp.into_path().map_err(|e| format!("路径无效：{e}"))?;
    let text = fs::read_to_string(&path).map_err(|e| format!("读取失败：{e}"))?;
    let proj: ZaoProject = serde_json::from_str(&text)
        .map_err(|_| "不是有效的 .zao 工程文件（JSON 解析失败）".to_string())?;
    if proj.format != ZAO_FORMAT {
        return Err(format!(
            "工程格式是「{}」，当前版本只认「{}」，可能是更新版本创建的",
            proj.format, ZAO_FORMAT
        ));
    }
    Ok(Some(proj))
}

#[cfg_attr(mobile, tauri::mobile_entry_point)]
pub fn run() {
    tauri::Builder::default()
        .plugin(tauri_plugin_opener::init())
        .plugin(tauri_plugin_dialog::init())
        .invoke_handler(tauri::generate_handler![
            generate,
            open_path,
            export_zao,
            import_zao
        ])
        .run(tauri::generate_context!())
        .expect("error while running tauri application");
}


