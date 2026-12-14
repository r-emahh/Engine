---
name: claude-code-advisor
description: >-
  Delegates architecture consultation, second-opinion analysis, code review, and
  root-cause debugging to Claude Code CLI (`claude -p`) in read-only investigation
  mode. Use when the user asks to consult Claude Code as a brain/architect or
  reviewer, or when a second opinion on complex design or diffs is needed.
---

# Claude Code Advisor

Use this skill to invoke `claude` (Claude Code CLI) behind the scenes as an
architect, code reviewer, or debugging advisor without letting it modify files.

## Guardrails

- **Read/Investigate Only**: The helper script enables `Read,Grep,Glob,Bash` and
  explicitly disables `Edit,Write,NotebookEdit` with `--permission-mode plan`.
  Never ask Claude Code to edit files directly; you remain responsible for all
  edits and verification.
- **Verify Findings**: Treat Claude Code's output as an expert second opinion.
  Verify any cited file paths, symbols, or behaviors yourself before applying
  changes or reporting them as fact.
- **Network / Sandbox**: Because `claude` calls the Anthropic API, try running
  the command normally first; if it fails due to sandbox network restrictions,
  retry with `BypassSandbox: true`.

## Roles

Choose `-Role` based on the task (see [roles.md](./references/roles.md) for details):

- `architect`: Design decisions, refactoring strategy, trade-off analysis.
- `reviewer`: Reviewing `git diff`, PRs, or proposed implementations for bugs and edge cases.
- `debugger`: Root-cause analysis of errors, crashes, or unexpected behavior.
- `custom`: Supply your own instructions via `-SystemPrompt`.

## Steps

1. **Formulate the prompt**
   - Include the specific question, relevant file paths, constraints, or `git diff` scope.
   - For short questions, pass `-Prompt "..."`.
   - For long or multi-line prompts, write the prompt to a temporary file in your scratch directory and pass `-PromptFile <path>` to avoid shell quoting issues.

2. **Invoke the helper script**
   Run [ask-claude.ps1](./scripts/ask-claude.ps1) via `run_command`:

   ```powershell
   powershell -NoProfile -ExecutionPolicy Bypass -File ".agents/skills/claude-code-advisor/scripts/ask-claude.ps1" -Role reviewer -Prompt "Review the uncommitted git diff for bugs and edge cases."
   ```

   Optional flags:
   - `-Effort <low|medium|high|xhigh|max>` (default: `high`)
   - `-Model <alias-or-id>` (e.g., `sonnet`, `opus`)
   - `-OutputFormat <text|json>` (use `json` if you need `session_id` to continue later)
   - `-ResumeSession <session-id>` (continue a previous Claude Code consultation)
   - `-NoSessionPersistence` (do not save one-off queries to disk)

3. **Synthesize & Verify**
   - Read Claude Code's response.
   - Cross-check any file paths, line numbers, or suggested fixes against the workspace.
   - Summarize actionable findings for the user or proceed with implementing the agreed changes yourself.
