# 母本构建链：母本源码 → MSVC 编出第一版 → 一代代自举到收敛
#
# 用法：
#   pwsh -File mother\build.ps1                 # 全量构建 + 自举校验
#   pwsh -File mother\build.ps1 -VerifyOnly     # 只核对已产出产物，不重编
#
# 依赖：Visual Studio BuildTools（x86 工具链）。源码是纯 ASCII/UTF-8，不需要任何转换步骤。

param(
    [string]$MotherC = "",
    [string]$OutDir = "out",
    [switch]$VerifyOnly
)

$ErrorActionPreference = "Stop"
Set-Location -LiteralPath $PSScriptRoot

$Root = Split-Path $PSScriptRoot -Parent
if (-not $MotherC) { $MotherC = Join-Path $Root "src-tauri\assets\mother.c" }
$MotherExe = Join-Path $Root "src-tauri\assets\mother.exe"

function Sha([string]$p) { (Get-FileHash -LiteralPath $p -Algorithm SHA256).Hash }
function Size([string]$p) { (Get-Item -LiteralPath $p).Length }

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

function Cl([string]$clArgs, [string]$log, [string]$expectExe) {
    $logPath = Join-Path $OutDir $log
    if ($expectExe) { Remove-Item $expectExe -Force -ErrorAction SilentlyContinue }
    cmd /c "call `"$vcvars`" x86 >nul 2>&1 && cd /d `"$PSScriptRoot`" && cl $clArgs 2>&1" |
        Out-File -FilePath $logPath -Encoding utf8
    $errs = Select-String -Path $logPath -Pattern ": error" -SimpleMatch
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

$vcvars = FindVcvars
Copy-Item -LiteralPath $MotherC -Destination "mother.c" -Force

if (-not $VerifyOnly) {
    Write-Host "`n① 第 0 代：MSVC 编译母本源码 → out\stage0.exe"
    Cl ("/nologo /O2 /MT /D_CRT_SECURE_NO_WARNINGS /FIstdint.h /FIstdio.h /FIstdlib.h /FIstring.h /FIconio.h /Fo:out\ /Fe:out\stage0.exe mother.c") "build_stage0.log" "out\stage0.exe"
    Write-Host ("        {0} 字节" -f (Size "out\stage0.exe"))

    Write-Host "`n② 第 1 代：stage0.exe 编译母本源码 → out\mother.exe"
    $m1 = Join-Path $OutDir "mother.exe"
    Remove-Item $m1 -Force -ErrorAction SilentlyContinue
    Run (Join-Path $OutDir "stage0.exe") @("-t", "pe", "-o", $m1, "mother.c")
    if (-not (Test-Path $m1)) { throw "第 1 代没有产出，母本源码可能被改坏了" }
    Write-Host ("        {0} 字节" -f (Size $m1))

    Write-Host "`n③ 第 2 代：mother.exe 再编译同一份源码 → out\mother_check.exe"
    $m2 = Join-Path $OutDir "mother_check.exe"
    Remove-Item $m2 -Force -ErrorAction SilentlyContinue
    Run $m1 @("-t", "pe", "-o", $m2, "mother.c")
    if ((Sha $m1) -ne (Sha $m2)) {
        Write-Host "  第 1、2 代不一致，自举没有收敛" -ForegroundColor Red
        throw "自举比对失败"
    }
    Write-Host ("  [OK] 第 1 代 = 第 2 代   {0} 字节   {1}" -f (Size $m1), (Sha $m1).Substring(0, 16)) -ForegroundColor Green
} else {
    Write-Host "`n跳过编译，只校验已有产物"
    if ((Sha (Join-Path $OutDir "mother.exe")) -ne (Sha (Join-Path $OutDir "mother_check.exe"))) { throw "自举产物不一致" }
    Write-Host ("  [OK] 第 1 代 = 第 2 代   {0}" -f (Sha (Join-Path $OutDir "mother.exe")).Substring(0, 16)) -ForegroundColor Green
}

Write-Host "`n④ 与 src-tauri\assets\mother.exe 对账"
if ((Sha (Join-Path $OutDir "mother.exe")) -eq (Sha $MotherExe)) {
    Write-Host ("  [OK] 构建产物与工程在用的母本完全一致（{0} 字节）" -f (Size $MotherExe)) -ForegroundColor Green
} else {
    Write-Host "  [!] 构建产物与 assets\mother.exe 不同：源码改动后需要把 out\mother.exe 复制进 assets" -ForegroundColor Yellow
}

Write-Host "`n完成。" -ForegroundColor Cyan
Remove-Item "mother.c" -Force -ErrorAction SilentlyContinue
Remove-Item (Join-Path $OutDir "*.obj") -Force -ErrorAction SilentlyContinue
