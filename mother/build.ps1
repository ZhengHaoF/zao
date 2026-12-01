# 母本构建链：母本源码 → 转英文关键字 → MSVC 编译第一版 → 编出母本 → 自举校验
#
# 用法：
#   powershell -File build.ps1                     # 全量构建 + 校验
#   powershell -File build.ps1 -VerifyOnly         # 只校验已产出的哈希，不重编
#   powershell -File build.ps1 -SourceC <路径>      # 指定母本源码（中文关键字版）
#
# 依赖：Python 3、Visual Studio BuildTools（x86 工具链）

param(
    [string]$SourceC = "D:\work\zhi\源码\zhi.c",   # 母本源码（GBK，中文关键字）
    [string]$MotherC = "",                          # 本工程母本，默认取 ..\src-tauri\assets\mother.c
    [string]$OutDir = "out",
    [switch]$VerifyOnly
)

$ErrorActionPreference = "Stop"
Set-Location -LiteralPath $PSScriptRoot

if (-not $MotherC) { $MotherC = Join-Path (Split-Path $PSScriptRoot -Parent) "src-tauri\assets\mother.c" }
$MotherExe = Join-Path (Split-Path $PSScriptRoot -Parent) "src-tauri\assets\mother.exe"

# 验收基线：任一哈希对不上就说明链条断了
$Expect = @{
    "seed_self.exe"    = "D3B4DDE7C04878179BA9A67CD57C0B7A42AF1BE12C12FF48C71AAD6E42F1412F"  # 第一版编出来的成品
    "mother.exe"       = "F0AF7114B69233A2FEEEF207DEE971ED46F996A996B589081CDC0D1E7A19EF2B"  # = 现嵌入 assets\mother.exe
    "mother_check.exe" = "F0AF7114B69233A2FEEEF207DEE971ED46F996A996B589081CDC0D1E7A19EF2B"
}

function Sha([string]$p) { (Get-FileHash -LiteralPath $p -Algorithm SHA256).Hash }
function Size([string]$p) { (Get-Item -LiteralPath $p).Length }

function AssertHash([string]$file, [string]$expect, [string]$label) {
    $got = Sha $file
    if ($got -eq $expect) {
        Write-Host ("  [OK] {0,-16} {1,8} 字节  {2}" -f $label, (Size $file), $got.Substring(0, 16)) -ForegroundColor Green
    } else {
        Write-Host ("  [X]  {0,-16} {1,8} 字节  {2}" -f $label, (Size $file), $got) -ForegroundColor Red
        Write-Host ("       期望 {0}" -f $expect) -ForegroundColor Red
        throw "$label 哈希不符，链条断了"
    }
}

function FindVcvars {
    $globs = @(
        "C:\Program Files*\Microsoft Visual Studio\*\*\VC\Auxiliary\Build\vcvarsall.bat",
        "C:\Program Files*\Microsoft Visual Studio\*\*\*\VC\Auxiliary\Build\vcvarsall.bat"
    )
    foreach ($g in $globs) {
        $hit = Get-ChildItem $g -ErrorAction SilentlyContinue | Select-Object -First 1
        if ($hit) { return $hit.FullName }
    }
    throw "找不到 vcvarsall.bat，请确认已安装 Visual Studio BuildTools + C++ 工作负载"
}

$vcvars = FindVcvars

function Cl([string]$clArgs, [string]$log, [string]$expectExe) {
    $logPath = Join-Path $OutDir $log
    if ($expectExe) { Remove-Item $expectExe -Force -ErrorAction SilentlyContinue }
    cmd /c "call `"$vcvars`" x86 >nul 2>&1 && cd /d `"$PSScriptRoot`" && cl $clArgs 2>&1" | Out-File -FilePath $logPath -Encoding utf8
    $errs = Select-String -Path $logPath -Pattern " error " -SimpleMatch
    if ($errs.Count -gt 0) {
        $errs | Select-Object -First 8 | ForEach-Object { Write-Host "    " + $_.Line.Trim() -ForegroundColor Red }
        throw "编译失败，详见 $logPath"
    }
    if ($expectExe -and -not (Test-Path $expectExe)) { throw "编译没有产出 $expectExe，详见 $logPath" }
}

function Run([string]$exe, [string[]]$argv) {
    if (-not (Test-Path $exe)) { throw "找不到编译器 $exe" }
    & $exe @argv | Out-Null
}

New-Item -ItemType Directory -Force -Path $OutDir | Out-Null
Write-Host "母本构建链" -ForegroundColor Cyan

if (-not $VerifyOnly) {
    # ① 母本源码 → 英文关键字
    Write-Host "`n① 转换：母本源码 → mother_en.c"
    Remove-Item "mother_en.c" -Force -ErrorAction SilentlyContinue
    python conv_keywords.py $SourceC "mother_en.c" | Select-Object -First 1
    if (-not (Test-Path "mother_en.c")) { throw "转换没有产出 mother_en.c" }

    # ② 第一版：源码原样，用 MSVC 编出来
    Write-Host "`n② 第一版：MSVC 编译母本源码 → stage0_seed.exe"
    Cl "/nologo /O2 /MT /D_CRT_SECURE_NO_WARNINGS /FIstdint.h /FIstdio.h /FIstdlib.h /FIstring.h /Fo:out\ /Fe:out\stage0_seed.exe mother_en.c" "build_seed.log" "out\stage0_seed.exe"
    Write-Host ("        {0} 字节" -f (Size "out\stage0_seed.exe"))

    # ③ 验等价：第一版编母本源码，产物应与已发布母本二进制逐字节相同
    Write-Host "`n③ 第一版自举：stage0_seed.exe 编译 mother_en.c"
    $s1 = Join-Path $OutDir "seed_self.exe"
    Remove-Item $s1 -Force -ErrorAction SilentlyContinue
    Run (Join-Path $OutDir "stage0_seed.exe") @("-t", "pe", "-o", $s1, "mother_en.c")
    AssertHash $s1 $Expect["seed_self.exe"] "seed_self.exe"

    # ④ 本工程母本源码，同一套 MSVC 参数编出来
    Write-Host "`n④ 第二版：MSVC 编译本工程母本 → stage0_mother.exe"
    Copy-Item -LiteralPath $MotherC -Destination "mother.c" -Force
    Cl ("/nologo /O2 /MT /D_CRT_SECURE_NO_WARNINGS /FIstdint.h /FIstdio.h /FIstdlib.h /FIstring.h /FIconio.h /Fo:out\ /Fe:out\stage0_mother.exe mother.c") "build_mother.log" "out\stage0_mother.exe"
    Write-Host ("        {0} 字节" -f (Size "out\stage0_mother.exe"))

    # ⑤ 母本第一代：第二版编译母本源码
    Write-Host "`n⑤ 母本第一代：stage0_mother.exe 编译 mother.c"
    $m1 = Join-Path $OutDir "mother.exe"
    Remove-Item $m1 -Force -ErrorAction SilentlyContinue
    Run (Join-Path $OutDir "stage0_mother.exe") @("-t", "pe", "-o", $m1, "mother.c")
    AssertHash $m1 $Expect["mother.exe"] "mother.exe"

    # ⑥ 母本自举：上一代编译同一份源码，必须一个字都不变
    Write-Host "`n⑥ 母本自举：mother.exe 再编译 mother.c"
    $m2 = Join-Path $OutDir "mother_check.exe"
    Remove-Item $m2 -Force -ErrorAction SilentlyContinue
    Run $m1 @("-t", "pe", "-o", $m2, "mother.c")
    AssertHash $m2 $Expect["mother_check.exe"] "mother_check.exe"
} else {
    Write-Host "`n跳过编译，只校验已有产物"
    AssertHash (Join-Path $OutDir "seed_self.exe") $Expect["seed_self.exe"] "seed_self.exe"
    AssertHash (Join-Path $OutDir "mother.exe") $Expect["mother.exe"] "mother.exe"
    AssertHash (Join-Path $OutDir "mother_check.exe") $Expect["mother_check.exe"] "mother_check.exe"
}

# ⑦ 与工程里在用的母本对账
Write-Host "`n⑦ 与 src-tauri\assets\mother.exe 对账"
$same = (Sha (Join-Path $OutDir "mother.exe")) -eq (Sha $MotherExe)
if ($same) {
    Write-Host ("  [OK] 构建产物与工程在用的母本完全一致（{0} 字节）" -f (Size $MotherExe)) -ForegroundColor Green
} else {
    Write-Host "  [!] 构建产物与 assets\mother.exe 不同：源码改动后需要把新产物复制进 assets" -ForegroundColor Yellow
}

Write-Host "`n完成。" -ForegroundColor Cyan
Remove-Item "mother.c" -Force -ErrorAction SilentlyContinue
Remove-Item (Join-Path $OutDir "*.obj") -Force -ErrorAction SilentlyContinue
