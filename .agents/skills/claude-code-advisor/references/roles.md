# Claude Code Advisor Roles & Usage Patterns

## 1. Architect (`-Role architect`)
Best for:
- Designing a new subsystem or module before writing code
- Comparing implementation approaches and trade-offs
- Reviewing whether a plan fits the existing codebase architecture

Example:
```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File ".agents/skills/claude-code-advisor/scripts/ask-claude.ps1" `
  -Role architect `
  -Effort high `
  -PromptFile "path/to/design_question.txt"
```

## 2. Reviewer (`-Role reviewer`)
Best for:
- Reviewing `git diff` / staged changes before committing
- Checking for concurrency bugs, memory/resource leaks, or missing edge cases
- Evaluating test coverage

Example:
```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File ".agents/skills/claude-code-advisor/scripts/ask-claude.ps1" `
  -Role reviewer `
  -Prompt "Run git diff in the workspace and review all modified files for correctness, edge cases, and maintainability."
```

## 3. Debugger (`-Role debugger`)
Best for:
- Investigating tricky test failures or runtime errors
- Tracing call chains across multiple files

Example:
```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File ".agents/skills/claude-code-advisor/scripts/ask-claude.ps1" `
  -Role debugger `
  -PromptFile "path/to/error_context.txt"
```

## Multi-Turn Consultations
If you want to ask follow-up questions in the same Claude Code context:
1. Run the first query with `-OutputFormat json` and extract `session_id` from the JSON output.
2. Pass `-ResumeSession <session_id>` on subsequent calls.
