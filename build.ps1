param([string]$Compiler = "g++")
$ErrorActionPreference = "Stop"
$bundleRoot = $PSScriptRoot
New-Item -ItemType Directory -Force -Path (Join-Path $bundleRoot "bin") | Out-Null
Get-ChildItem -LiteralPath (Join-Path $bundleRoot "src") -Filter *.cpp | ForEach-Object {
    $target = Join-Path $bundleRoot ("bin/" + $_.BaseName + ".exe")
    & $Compiler -std=c++11 -O2 -Wall -Wextra -pedantic $_.FullName -o $target
    if ($LASTEXITCODE -ne 0) { throw "Compilation failed: $($_.Name)" }
    Write-Host "Built $($_.BaseName)"
}
