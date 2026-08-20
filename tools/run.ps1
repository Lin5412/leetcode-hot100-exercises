# Compile and run one exercise, the solution, or everything of a single problem.
#
#   .\tools\run.ps1 17            all exercises + solution of LeetCode problem 17
#   .\tools\run.ps1 17 ex2        only exercises/ex2_*.cpp
#   .\tools\run.ps1 17 solution   only solution.cpp
#   .\tools\run.ps1 day01-1       address the problem by its day and slot instead
param(
    [Parameter(Mandatory = $true)][string]$Problem,
    [string]$Target = 'all'
)

$root = Split-Path -Parent $PSScriptRoot
$problemsDir = Join-Path $root 'problems'
if ($Problem -match '^day\d+-\d+$') {
    $pattern = "$Problem-*"
}
else {
    $pattern = "*-$($Problem.PadLeft(4, '0'))-*"
}
$dir = Get-ChildItem -Path $problemsDir -Directory |
    Where-Object { $_.Name -like $pattern } | Select-Object -First 1
if ($null -eq $dir) {
    Write-Output "problem $Problem not found under problems/"
    exit 1
}

$exerciseDir = Join-Path $dir.FullName 'exercises'
$solution = Join-Path $dir.FullName 'solution.cpp'
$files = @()
if ($Target -eq 'all') {
    if (Test-Path $exerciseDir) {
        $files += Get-ChildItem $exerciseDir -Filter '*.cpp' | Sort-Object Name
    }
    if (Test-Path $solution) { $files += Get-Item $solution }
}
elseif ($Target -eq 'solution') {
    if (-not (Test-Path $solution)) { Write-Output 'solution.cpp not found'; exit 1 }
    $files += Get-Item $solution
}
else {
    if (Test-Path $exerciseDir) {
        $files += Get-ChildItem $exerciseDir -Filter "$Target*.cpp" | Sort-Object Name
    }
}
if ($files.Count -eq 0) {
    Write-Output "no source file matched target '$Target'"
    exit 1
}

$build = Join-Path $root 'build'
if (-not (Test-Path $build)) { New-Item -ItemType Directory -Path $build | Out-Null }
$inc = Join-Path $root 'tools'

$failed = 0
foreach ($f in $files) {
    $exe = Join-Path $build ($dir.Name + '__' + $f.BaseName + '.exe')
    & g++ -std=c++17 -O2 -Wall -I $inc $f.FullName -o $exe
    if ($LASTEXITCODE -ne 0) {
        Write-Output "$($f.Name)  COMPILE ERROR (see messages above)"
        $failed = $failed + 1
        continue
    }
    & $exe
    if ($LASTEXITCODE -ne 0) { $failed = $failed + 1 }
}

Write-Output '---'
if ($failed -eq 0) {
    Write-Output "$($dir.Name): all $($files.Count) file(s) passed"
    exit 0
}
Write-Output "$($dir.Name): $failed of $($files.Count) file(s) failed"
exit 1
