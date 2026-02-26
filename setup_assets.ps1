# PowerShell script to automatically find and copy OCR assets from Snipping Tool

$packageName = "Microsoft.ScreenSketch"
Write-Host "Searching for $packageName installation..."

$package = Get-AppxPackage -Name $packageName | Sort-Object Version -Descending | Select-Object -First 1

if (-not $package) {
    Write-Error "Snipping Tool ($packageName) not found. Please make sure it is installed from the Microsoft Store."
    exit 1
}

$installPath = $package.InstallLocation
Write-Host "Found at: $installPath"

# The files are usually in a "SnippingTool" subfolder
$possibleDirs = @(
    (Join-Path $installPath "SnippingTool"),
    $installPath
)

$filesToCopy = @("oneocr.dll", "oneocr.onemodel", "onnxruntime.dll")
$allFound = $true

foreach ($file in $filesToCopy) {
    if (Test-Path $file) {
        Write-Host "$file already exists in current directory."
        continue
    }

    $found = $false
    foreach ($dir in $possibleDirs) {
        if (Test-Path $dir) {
            $sourcePath = Get-ChildItem -Path $dir -Filter $file -Recurse | Select-Object -First 1
            if ($sourcePath) {
                Write-Host "Copying $file from $($sourcePath.FullName)..."
                try {
                    Copy-Item $sourcePath.FullName . -ErrorAction Stop
                    $found = $true
                    break
                } catch {
                    Write-Warning "Failed to copy $file: $($_.Exception.Message)"
                }
            }
        }
    }

    if (-not $found) {
        Write-Warning "Could not find or copy $file from Snipping Tool directory."
        $allFound = $false
    }
}

if ($allFound) {
    Write-Host "Successfully prepared all OCR assets."
} else {
    Write-Host "Some assets are missing. You may need to manually copy them or run this script as Administrator."
}
