param([string]$Destination)

$ErrorActionPreference = 'Stop'
$app = 'sniplite-trans'
$preferred = 'D:\sniplite-trans'
$fallback = Join-Path $env:LOCALAPPDATA 'Programs\sniplite-trans'
$files = @('LICENSE', 'FORK.md', 'sniplite-trans.com', 'sniplite-trans.exe')

foreach ($name in $files) {
    if (!(Test-Path -LiteralPath (Join-Path $PSScriptRoot $name) -PathType Leaf)) {
        throw "Missing $name. Extract the release ZIP and run this script inside its sniplite-trans folder."
    }
}

function New-InstallStage([string]$Path) {
    $null = [IO.Directory]::CreateDirectory($Path)
    [IO.Directory]::CreateDirectory((Join-Path $Path ('.install-' + [guid]::NewGuid().ToString('N'))))
}

if ($Destination) {
    $target = $ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($Destination)
} elseif (Test-Path -LiteralPath 'D:\' -PathType Container) {
    $target = $preferred
} else {
    $target = $fallback
}
$target = [IO.Path]::GetFullPath($target)
$source = [IO.Path]::GetFullPath($PSScriptRoot)
if ($target.TrimEnd('\') -eq $source.TrimEnd('\')) {
    Write-Output "Ready to use: $(Join-Path $source "$app.exe")"
    return
}

try {
    $stage = New-InstallStage $target
} catch {
    # Keep an existing D: copy in place and surface its write error on upgrade.
    $hasExistingCopy = Test-Path -LiteralPath (Join-Path $target "$app.exe") -PathType Leaf
    if ($Destination -or $target -ne $preferred -or $hasExistingCopy) { throw }
    $target = $fallback
    $stage = New-InstallStage $target
}

try {
    $exe = Join-Path $target "$app.exe"
    $running = Get-Process -Name $app -ErrorAction SilentlyContinue | Where-Object { $_.Path -eq $exe }
    if ($running) { throw "Close the running copy at $exe before upgrading." }

    $bundledOcr = Join-Path $source 'ocr'
    $targetOcr = Join-Path $target 'ocr'
    $addOcr = (Test-Path -LiteralPath $bundledOcr -PathType Container) -and
              !(Test-Path -LiteralPath $targetOcr)
    foreach ($name in $files) {
        Copy-Item -LiteralPath (Join-Path $source $name) -Destination $stage.FullName
    }
    if ($addOcr) {
        Copy-Item -LiteralPath $bundledOcr -Destination (Join-Path $stage.FullName 'ocr') -Recurse
        [IO.Directory]::Move((Join-Path $stage.FullName 'ocr'), $targetOcr)
    }
    foreach ($name in $files) {
        $pending = Join-Path $stage.FullName $name
        $installed = Join-Path $target $name
        if ([IO.File]::Exists($installed)) {
            [IO.File]::Replace($pending, $installed, (Join-Path $stage.FullName ($name + '.previous')))
        } else {
            [IO.File]::Move($pending, $installed)
        }
    }
    Write-Output "Ready to use: $exe"
} finally {
    $staged = Get-Item -LiteralPath $stage.FullName -ErrorAction SilentlyContinue
    if ($staged -and $staged.Parent.FullName -eq $target.TrimEnd('\') -and
        $staged.Name -match '^\.install-[a-f0-9]{32}$' -and
        !($staged.Attributes -band [IO.FileAttributes]::ReparsePoint)) {
        Remove-Item -LiteralPath $staged.FullName -Recurse -Force
    }
}
