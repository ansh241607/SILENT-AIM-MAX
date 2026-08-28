param(
    [string]$HppPath = "examples\example_win32_directx11\AutoUpdater.hpp",
    [string]$ExeDir = "examples\example_win32_directx11\Release"
)

Write-Host "==========================================" -ForegroundColor Cyan
Write-Host "      GitHub Auto Release Builder         " -ForegroundColor Cyan
Write-Host "==========================================" -ForegroundColor Cyan
Write-Host ""

if (-not (Test-Path $HppPath)) {
    Write-Host "[-] AutoUpdater.hpp not found at $HppPath!" -ForegroundColor Red
    exit
}

$hppContent = Get-Content $HppPath
$currentVersionLine = $hppContent | Select-String "const std::string CURRENT_VERSION ="
if (-not $currentVersionLine) {
    Write-Host "[-] Could not find CURRENT_VERSION in AutoUpdater.hpp!" -ForegroundColor Red
    exit
}

$currentVersion = $currentVersionLine.Line -replace '.*const std::string CURRENT_VERSION = "(.*)";.*', '$1'
Write-Host "[+] Current Version: $currentVersion" -ForegroundColor Green

$newVersion = Read-Host "Enter the NEW version (e.g. 1.0.1)"
if ([string]::IsNullOrWhiteSpace($newVersion)) {
    Write-Host "[-] Version cannot be empty. Aborting." -ForegroundColor Red
    exit
}

$hppContent = $hppContent -replace 'const std::string CURRENT_VERSION = ".*";', "const std::string CURRENT_VERSION = `"$newVersion`";"
Set-Content -Path $HppPath -Value $hppContent
Write-Host "[+] Updated AutoUpdater.hpp to version $newVersion" -ForegroundColor Green
Write-Host ""
Write-Host "[!] Action Required: Please open Visual Studio and Build the project in Release mode." -ForegroundColor Yellow
Write-Host "[!] Waiting for you to build the project..." -ForegroundColor Yellow
Read-Host "Press [Enter] after the build is completely finished..."

Write-Host ""
Write-Host "[*] Finding the most recently built executable..."
$latestExe = Get-ChildItem -Path $ExeDir -Filter "*.exe" | Sort-Object LastWriteTime -Descending | Select-Object -First 1

if (-not $latestExe) {
    Write-Host "[-] No .exe found in $ExeDir! Did you build the project?" -ForegroundColor Red
    exit
}

Write-Host "[+] Found executable: $($latestExe.Name)" -ForegroundColor Green

Write-Host "[*] Calculating SHA256 hash..."
$hashString = (Get-FileHash -Path $latestExe.FullName -Algorithm SHA256).Hash.ToLower()
Write-Host "[+] SHA256: $hashString" -ForegroundColor Green

$desktop = [Environment]::GetFolderPath("Desktop")
$releaseDir = Join-Path $desktop "GITHUB_RELEASE_FILES"
if (-not (Test-Path $releaseDir)) {
    New-Item -ItemType Directory -Path $releaseDir | Out-Null
}

$jsonPath = Join-Path $releaseDir "update.json"
$newExePath = Join-Path $releaseDir $latestExe.Name

Copy-Item -Path $latestExe.FullName -Destination $newExePath -Force
Write-Host "[+] Copied $($latestExe.Name) to $releaseDir" -ForegroundColor Green

$repoUrl = "https://github.com/ansh241607/SILENT-AIM-MAX/releases/latest/download/$($latestExe.Name)"
$releaseNotes = Read-Host "Enter short release notes"

$jsonContent = @"
{
    "latest_version": "$newVersion",
    "download_url": "$repoUrl",
    "release_notes": "$releaseNotes",
    "checksum": "$hashString"
}
"@

Set-Content -Path $jsonPath -Value $jsonContent
Write-Host "[+] Generated update.json at $jsonPath" -ForegroundColor Green
Write-Host ""
Write-Host "==========================================" -ForegroundColor Cyan
Write-Host "  Success! Your release files are ready.  " -ForegroundColor Cyan
Write-Host "  Folder: $releaseDir                     " -ForegroundColor Cyan
Write-Host "==========================================" -ForegroundColor Cyan
Write-Host ""
Write-Host "To publish:"
Write-Host "1. Go to https://github.com/ansh241607/SILENT-AIM-MAX/releases/new"
Write-Host "2. Create a tag '$newVersion' and title it 'Release $newVersion'"
Write-Host "3. Drag and drop both '$($latestExe.Name)' and 'update.json' from $releaseDir"
Write-Host "4. Publish Release!"
