# ADR 0005: Learning-first AI policy (AI as teacher, not author)

- **Status:** Accepted
- **Date:** 2026-12-03

## Context
Couch-Keeper is how the owner moves toward an embedded/IoT career. AI assistants can produce working firmware quickly, but code the owner didn't write teaches little. It also leaves gaps that show up in interviews and in real debugging. The goal is understanding, not speed.

## Decision
- By default, AI assistants **must not write, generate, complete or edit project code or configuration**.
- They act as teachers:
  - explain, with citations to official docs and datasheets;
  - give generic examples and pseudocode;
  - review the owner's code;
  - plan the work.
- AI-generated code is allowed **only** when the owner explicitly opts in, in their own words, for a named scope. (Until 2026-12-20 it was also labelled with an `AI-Generated:` commit trailer; the owner dropped that rule.)
- Every step follows the learning loop (read → design → implement → review → reflect) with a hint ladder; the explain-back step was dropped on 2026-12-20.
- Rules live in [docs/LEARNING-POLICY.md](../LEARNING-POLICY.md). The instruction files that point there are `CLAUDE.md`, `AGENTS.md` and `.github/copilot-instructions.md`.

## Consequences
- **Progress is slower, and that's accepted.** The milestones measure learning as much as features.
- Each milestone has a reading list ([learning/resources.md](../learning/resources.md)), and the owner keeps a [journal](../learning/journal.md).
- The PR template includes an AI-disclosure checkbox. Inline AI code completion should be turned off in the editor.
