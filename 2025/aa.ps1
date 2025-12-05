$basePath = "D:\Git\AOC\2025"

$pattern = '^day\d+$'

# Récupérer tous les sous-dossiers
$folders = Get-ChildItem -Path $basePath -Directory -Recurse | Where-Object {
    $_.Name -match $pattern
}

foreach ($folder in $folders.FullName) {
    Write-Output "Cleaning folder $folder ..."
    Set-Location $folder
    cargo clean
}

Set-Location $basePath