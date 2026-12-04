param([string]$Program, [string]$Script, [Parameter(ValueFromRemainingArguments)][string[]]$ScriptArgs)
# Run a Ghidra script headless, read-only, on one program of the logan_ems3132 project; print only script output.
# Machine-specific paths: edit the three variables below for a new machine.
$GhidraHome  = "C:\Users\mihai\tools\ghidra_12.2_PUBLIC"
$ProjectDir  = "C:\Users\mihai\tools\ghidra-projects"
$SettingsDir = "C:/Users/mihai/tools/ghidra-settings"
$env:JAVA_TOOL_OPTIONS = "-Dapplication.settingsdir=$SettingsDir"
& "$GhidraHome\support\analyzeHeadless.bat" $ProjectDir logan_ems3132 `
  -process $Program -noanalysis -readOnly -scriptPath $PSScriptRoot -postScript $Script @ScriptArgs 2>&1 |
  Select-String -Pattern "$([regex]::Escape($Script))>|ERROR" |
  ForEach-Object { $_.Line -replace "^INFO\s+$([regex]::Escape($Script))> ", '' -replace '\s+\(GhidraScript\)\s*$', '' }
