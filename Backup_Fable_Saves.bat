@echo off
setlocal DisableDelayedExpansion
set "BACKUP_SCRIPT=%~f0"
powershell.exe -NoProfile -NoLogo -Command "$ErrorActionPreference='Stop'; try { $body=[IO.File]::ReadAllText($env:BACKUP_SCRIPT) -split '(?m)^# PowerShell below',2; & ([scriptblock]::Create($body[1])) } catch { Write-Host ('Backup failed: '+$_.Exception.Message) -ForegroundColor Red; exit 1 }"
set "result=%errorlevel%"
if "%result%"=="0" (echo Backup complete.) else (echo Do not proceed until you have a verified backup.)
pause
exit /b %result%
# PowerShell below
$ErrorActionPreference = 'Stop'
if (Get-Process -Name 'Fable Anniversary' -ErrorAction SilentlyContinue) { throw 'Close Fable first.' }
Add-Type -AssemblyName System.IO.Compression.FileSystem
Add-Type -AssemblyName System.IO.Compression

function Get-Digest($stream) {
    try {
        $sha = [Security.Cryptography.SHA256]::Create()
        try { return [BitConverter]::ToString($sha.ComputeHash($stream)) }
        finally { $sha.Dispose() }
    } finally { $stream.Dispose() }
}

function Test-SaveArchive($root, $archive) {
    $zip = [IO.Compression.ZipFile]::OpenRead($archive)
    try {
        $index = @{}
        foreach ($entry in $zip.Entries) {
            $key = $entry.FullName.Replace('\','/')
            if ($key.EndsWith('/')) { continue }
            if ($index.ContainsKey($key)) { throw "Duplicate archive entry: $key" }
            $index[$key] = $entry
        }
        $files = @(Get-ChildItem -LiteralPath $root -File -Force -Recurse)
        if (!$files.Count) { throw "No files in $root" }
        foreach ($file in $files) {
            $key = $file.FullName.Substring($root.Length + 1).Replace('\','/')
            $entry = $index[$key]
            if ($null -eq $entry) { throw "Missing from archive: $key" }
            if ($entry.Length -ne $file.Length) { throw "Size mismatch: $key" }
            $original = Get-Digest ([IO.File]::OpenRead($file.FullName))
            $copy = Get-Digest ($entry.Open())
            if ($original -ne $copy) { throw "Content mismatch: $key" }
            $index.Remove($key)
        }
        if ($index.Count) { throw 'Save files changed during backup. Close the game and retry.' }
        return $files.Count
    } finally { $zip.Dispose() }
}

$folder = [IO.Path]::GetDirectoryName($env:BACKUP_SCRIPT)
$docs = @([Environment]::GetFolderPath('MyDocuments'), (Join-Path $env:USERPROFILE 'Documents'))
if ($env:OneDrive) { $docs += Join-Path $env:OneDrive 'Documents' }
$seen = @{}
$i = 0
foreach ($d in $docs) {
    if (!$d) { continue }
    $root = Join-Path $d 'My Games\FableHD\Saves'
    if ($seen.ContainsKey($root) -or !(Test-Path -LiteralPath $root -PathType Container)) { continue }
    $seen[$root] = $true
    if (!(Get-ChildItem -LiteralPath $root -File -Force -Recurse | Select-Object -First 1)) { continue }
    if (($folder + [IO.Path]::DirectorySeparatorChar).StartsWith(($root + [IO.Path]::DirectorySeparatorChar), [StringComparison]::OrdinalIgnoreCase)) {
        throw 'Move the backup tool outside the Saves folder.'
    }
    $i++
    $out = Join-Path $folder ('FableBackup_' + (Get-Date -Format yyyyMMdd_HHmmss_fff) + '_' + $i + '.zip')
    $temp = $out + '.' + [Guid]::NewGuid().ToString('N') + '.partial'
    try {
        [IO.Compression.ZipFile]::CreateFromDirectory($root, $temp)
        $count = Test-SaveArchive $root $temp
        [IO.File]::Move($temp, $out)
        Write-Host "Verified $count files from $root"
        Write-Host "Backup: $out"
    } finally {
        if ([IO.File]::Exists($temp)) { [IO.File]::Delete($temp) }
    }
}
if (!$i) { throw 'No saves found. Copy your custom Saves folder manually.' }
