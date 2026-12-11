# 打包发布件：dist\sniplite-trans\  （zip 里自带同名顶层目录）
#
# 为什么要有这一层：如果压缩包里直接躺着 exe 和 dll，用户很可能解压到
# D:\Tools 或桌面，和别的东西混在一起、甚至覆盖已有文件。带一层同名目录，
# 解压到哪里都只是多出一个 sniplite-trans 文件夹。
#
#   .\pack-release.ps1              正常打包
#   .\pack-release.ps1 -WithOcr     连 OCR 模块一起打（+23 MB，离线可用）
#
# 产物：
#   dist\sniplite-trans\...              目录（直接可运行）
#   dist\sniplite-trans-<版本>.zip       发布用压缩包
#   dist\sniplite-trans-<版本>-Setup.exe 双击安装
#   离线 ZIP 和安装程序的文件名带 -with-OCR。

param([switch]$WithOcr)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $MyInvocation.MyCommand.Path
Set-Location $root

$AppName = 'sniplite-trans'          # 目录名 = 产品名，改这里即可整体改名

# ---- 版本号：与程序一致，取自 src\common.h ----
$ver = (Select-String -Path 'src\common.h' -Pattern '#define\s+SNIPLITE_VERSION\s+L?"([^"]+)"').Matches[0].Groups[1].Value
if (-not $ver) { throw 'src\common.h 里找不到 SNIPLITE_VERSION' }

$exe = 'build\sniplite-trans.exe'
$cli = 'build\sniplite-trans.com'
if (!(Test-Path $exe) -or !(Test-Path $cli)) { throw '构建产物不完整：先运行 build.bat' }
$makensis = Get-Command makensis.exe -CommandType Application -ErrorAction SilentlyContinue
if (!$makensis) { throw '请把 NSIS 的 makensis.exe 加入 PATH 后重新打包' }

$dist = Join-Path $root 'dist'
$stage = Join-Path $dist $AppName
if (Test-Path -LiteralPath $stage) {
    $parent = Get-Item -LiteralPath $dist
    $old = Get-Item -LiteralPath $stage
    if (!$old.PSIsContainer -or ($parent.Attributes -band [IO.FileAttributes]::ReparsePoint) -or
        $old.FullName -ne [IO.Path]::GetFullPath($stage) -or
        ($old.Attributes -band [IO.FileAttributes]::ReparsePoint)) {
        throw "无法清理打包目录 $stage"
    }
    Remove-Item -LiteralPath $old.FullName -Recurse -Force
}
New-Item -ItemType Directory -Path $stage -Force | Out-Null

# ---- 必带：程序本体 + 许可与说明（MIT 要求随二进制附带许可声明）----
Copy-Item $exe $stage
Copy-Item $cli $stage
Copy-Item 'install.ps1' $stage
Copy-Item 'LICENSE' $stage
Copy-Item 'FORK.md' $stage

# ---- 可选：OCR 模块（默认不打，程序会在首选项里按需下载）----
$ocrSrc = Join-Path $root 'build\ocr'
if ($WithOcr) {
    if (-not (Test-Path $ocrSrc)) { throw 'build\ocr 不存在：先把 OCR 模块解压到那里' }
    Copy-Item $ocrSrc (Join-Path $stage 'ocr') -Recurse
}

# ---- 不带 sniplite-trans.ini：由程序创建和维护，安装包只提供发行文件 ----
$releaseName = "$AppName-$ver"
$nsisArgs = @('/V2', '/INPUTCHARSET', 'UTF8', "/DVERSION=$ver", "/DPAYLOAD=$stage")
if ($WithOcr) {
    $releaseName += '-with-OCR'
    $nsisArgs += '/DWITH_OCR'
}
$setupName = "$releaseName-Setup.exe"
$setup = Join-Path $dist $setupName
& $makensis.Source @nsisArgs "/DOUTPUT=$setup" 'res\portable-install.nsi'
if ($LASTEXITCODE -ne 0 -or !(Test-Path -LiteralPath $setup -PathType Leaf)) {
    throw 'NSIS 安装程序打包失败'
}

$zip = Join-Path $dist "$releaseName.zip"
if (Test-Path $zip) { Remove-Item $zip -Force }
# 压缩时把 stage 的父目录当作根，于是包里就是 sniplite-trans\...
Compress-Archive -Path $stage -DestinationPath $zip -CompressionLevel Optimal

$files = Get-ChildItem $stage -Recurse -File
$bytes = ($files | Measure-Object Length -Sum).Sum
$mb = [math]::Round($bytes / 1MB, 1)
$zipKb = [math]::Round((Get-Item $zip).Length / 1KB, 1)

Write-Host ""
Write-Host "版本     : $ver"
Write-Host "目录     : dist\$AppName\  ($($files.Count) 个文件, $mb MB)"
$files | ForEach-Object { Write-Host ("           " + $_.FullName.Substring($stage.Length + 1)) }
Write-Host "压缩包   : dist\$releaseName.zip  ($zipKb KB)"
Write-Host "安装程序 : dist\$setupName"
Write-Host ""
Write-Host "提示：压缩包里自带 $AppName\ 这一层，用户解压到任何位置都只会多出一个同名文件夹，"
Write-Host "      不会和已有文件混在一起。升级时把新包里的文件覆盖进旧文件夹即可，配置不受影响。"
Write-Host "      想装到默认位置，双击 $setupName。"
