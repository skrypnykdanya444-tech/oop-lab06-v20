param([string]$CompilerDirectory = "")
$ErrorActionPreference = "Stop"
if ($CompilerDirectory) {
    $bin = (Resolve-Path -LiteralPath $CompilerDirectory).Path
    $env:PATH = $bin + [IO.Path]::PathSeparator + $env:PATH
}
$g++ = (Get-Command g++ -CommandType Application -ErrorAction Stop | Select-Object -First 1).Source
Push-Location -LiteralPath $PSScriptRoot
try {
    & $g++ '-std=c++14' '-O2' '-Wall' '-Wextra' '-pedantic' '-DCURSOR_DLL' '-DCURSOR_EXPORTS' '-c' 'cursor.cpp' '-o' 'cursor.o'
    if ($LASTEXITCODE -ne 0) { throw 'g++ failed' }
    & $g++ '-shared' 'cursor.o' '-Wl,--out-implib,libcursor.dll.a' '-o' 'cursor.dll'
    if ($LASTEXITCODE -ne 0) { throw 'g++ failed' }
    & $g++ '-std=c++14' '-O2' '-Wall' '-Wextra' '-pedantic' '-DCURSOR_DLL' 'main.cpp' '-L.' '-lcursor' '-o' 'lab06.exe'
    if ($LASTEXITCODE -ne 0) { throw 'g++ failed' }
} finally {
    Pop-Location
}
