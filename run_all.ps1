$ErrorActionPreference = "Stop"
$programs = Get-ChildItem -LiteralPath (Join-Path $PSScriptRoot "bin") -Filter *.exe | Sort-Object Name
foreach ($program in $programs) {
    Write-Host ("`n=== " + $program.BaseName + " ===")
    $sample = Join-Path $PSScriptRoot ("samples/" + $program.BaseName + ".txt")
    Get-Content -LiteralPath $sample | & $program.FullName
    if ($LASTEXITCODE -ne 0) { throw "Sample failed: $($program.BaseName)" }
}
