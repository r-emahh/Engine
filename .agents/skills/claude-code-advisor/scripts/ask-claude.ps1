<#
.SYNOPSIS
    Invoke Claude Code CLI in non-interactive advisor/reviewer mode (read/investigate only, no file edits).
.DESCRIPTION
    Passes a prompt (via -Prompt or -PromptFile) to `claude -p` with investigation tools enabled
    (Read, Grep, Glob, Bash) and file-editing tools disabled.
#>
[CmdletBinding()]
param(
    [Parameter(Mandatory = $false)]
    [ValidateSet("architect", "reviewer", "debugger", "custom")]
    [string]$Role = "architect",

    [Parameter(Mandatory = $false)]
    [string]$Prompt,

    [Parameter(Mandatory = $false)]
    [string]$PromptFile,

    [Parameter(Mandatory = $false)]
    [string]$SystemPrompt,

    [Parameter(Mandatory = $false)]
    [string]$Model,

    [Parameter(Mandatory = $false)]
    [ValidateSet("low", "medium", "high", "xhigh", "max")]
    [string]$Effort = "high",

    [Parameter(Mandatory = $false)]
    [string]$ResumeSession,

    [Parameter(Mandatory = $false)]
    [ValidateSet("text", "json")]
    [string]$OutputFormat = "text",

    [Parameter(Mandatory = $false)]
    [switch]$NoSessionPersistence
)

$ErrorActionPreference = "Stop"

# Ensure UTF-8 I/O for Japanese and special characters
[Console]::InputEncoding = [System.Text.Encoding]::UTF8
[Console]::OutputEncoding = [System.Text.Encoding]::UTF8
$OutputEncoding = [System.Text.Encoding]::UTF8

if (-not (Get-Command claude -ErrorAction SilentlyContinue)) {
    Write-Error "claude CLI is not found in PATH."
    exit 1
}

if ([string]::IsNullOrWhiteSpace($Prompt) -and [string]::IsNullOrWhiteSpace($PromptFile)) {
    Write-Error "Either -Prompt or -PromptFile must be provided."
    exit 1
}

if (-not [string]::IsNullOrWhiteSpace($PromptFile)) {
    if (-not (Test-Path $PromptFile)) {
        Write-Error "PromptFile not found: $PromptFile"
        exit 1
    }
    $Prompt = Get-Content -Path $PromptFile -Raw -Encoding UTF8
}

$rolePrompts = @{
    "architect" = @"
You are acting as a senior software architect and technical advisor behind another coding agent.
Your job is to analyze the codebase, evaluate trade-offs, design clean solutions, and provide concrete, actionable recommendations.
Do NOT modify any files. Only read, search, and run read-only inspection commands as needed.
Respond concisely and clearly in Japanese unless the prompt specifies otherwise.
"@
    "reviewer" = @"
You are acting as a strict senior code reviewer behind another coding agent.
Inspect the relevant files, git diff, or proposed changes, and report:
1. Bugs, edge cases, or correctness issues (with file paths and line numbers)
2. Architecture, maintainability, or performance concerns
3. Missing tests or verification gaps
Be specific and objective. Do NOT modify any files.
Respond concisely and clearly in Japanese unless the prompt specifies otherwise.
"@
    "debugger" = @"
You are acting as a root-cause debugging specialist behind another coding agent.
Investigate logs, code paths, and git history to identify the exact root cause and propose a minimal, safe fix.
Do NOT modify any files. Only read, search, and run read-only diagnostic commands.
Respond concisely and clearly in Japanese unless the prompt specifies otherwise.
"@
    "custom" = ""
}

$appendPrompt = $rolePrompts[$Role]
if (-not [string]::IsNullOrWhiteSpace($SystemPrompt)) {
    if ([string]::IsNullOrWhiteSpace($appendPrompt)) {
        $appendPrompt = $SystemPrompt
    } else {
        $appendPrompt = "$appendPrompt`n`n$SystemPrompt"
    }
}

$claudeArgs = @(
    "-p"
    "--output-format", $OutputFormat
    "--effort", $Effort
    "--tools", "Read,Grep,Glob,Bash"
    "--disallowedTools", "Edit,Write,NotebookEdit"
    "--permission-mode", "plan"
)

if (-not [string]::IsNullOrWhiteSpace($appendPrompt)) {
    $claudeArgs += @("--append-system-prompt", $appendPrompt)
}

if (-not [string]::IsNullOrWhiteSpace($Model)) {
    $claudeArgs += @("--model", $Model)
}

if (-not [string]::IsNullOrWhiteSpace($ResumeSession)) {
    $claudeArgs += @("--resume", $ResumeSession)
}

if ($NoSessionPersistence) {
    $claudeArgs += "--no-session-persistence"
}

# Pipe prompt via stdin to avoid Windows command-line length and quoting issues
$Prompt | & claude @claudeArgs
exit $LASTEXITCODE
