# Prompt: send to the management session (or paste into a new Claude Code session opened at `E:\football\.claude\worktrees\topics-1-2`)

Start this only after the free-agent market fix has finished and been merged (main at 2f0fbd1 or later).

```
Catch up on the latest design, then implement the v1 headless scope of management Topics 7–8.

Your brief is docs/handoffs/topics-7-8-implementation.md on main (updated 2026-11-18). Start a new branch
from main in this worktree first: git switch -c mgmt/topics-7-8 main. Then read the brief in full: it has
the two parts (A: a gap check and catch-up as MG34–MG37; B: Topics 7–8 and the Topic 9 data layer as
MG38–MG47), the scope, the git rules and the logs to keep. Then read CLAUDE.md,
docs/handoffs/topics-3-6-progress.md and topics-3-6-review.md, and the design docs the brief lists,
starting with docs/design/09-ui-flow.md.

Work through every milestone in order without stopping to ask me questions. When the design is
silent or ambiguous, make a reasonable choice, log it in the inference log (question, choice, why,
design reference, data or code) and continue. Prefer choices that live in data files.

Rules for this run:
- Work only in this worktree (E:\football\.claude\worktrees\topics-1-2), on mgmt/topics-7-8. Another
  session works in E:\football on sim/ and unreal/; never touch its files.
- I authorise a commit at the end of each milestone on that branch. Never push, never merge into
  main, never rewrite history, never commit build output.
- Don't change sim/ or unreal/. Put sim-side needs in docs/handoffs/sim-integration-notes.md.
- Every milestone ends with the build green, all tests passing and the reports and viewer
  regenerated. If something won't pass after a real effort, log it in the progress log, make the
  smallest safe choice and move on. Don't skip silently.
- Update the progress log after every milestone so a fresh session could resume.
- Still ask before anything destructive (deleting files outside your folders, history rewrites).

When everything is done, write docs/handoffs/topics-7-8-review.md and a summary at the top of the
progress log, as the brief's Finish section says, so I can review it.
```
