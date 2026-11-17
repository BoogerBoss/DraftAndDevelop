# Prompt: paste into a new Claude Code session opened at `E:\football\.claude\worktrees\topics-1-2`

Start this only after the Topics 3–6 run has finished (MG33 committed and `topics-3-6-review.md` written).
If you have review decisions for Topics 3–6, put them in `docs/handoffs/topics-3-6-review-decisions.md` on
`main` first (ask Claude in the design session to write it); the run applies them before starting.

```
Implement the v1 headless scope of management Topics 7–8 for this project.

Your brief is docs/handoffs/topics-7-8-implementation.md on the main branch. This worktree's branch is
older, so read it from the main working tree at E:\football\docs\handoffs\ (read only) or with
`git show main:docs/handoffs/topics-7-8-implementation.md`. Read it in full: it has the two parts
(A: Topics 3–6 review decisions as MG33D, only if that note exists; B: Topics 7–8 as MG34–MG43), the
scope, the git rules and the logs to keep. Then read CLAUDE.md, docs/handoffs/topics-3-6-progress.md and
topics-3-6-review.md on this branch, and the design docs the brief lists, always the versions on main.

Work through every milestone in order without stopping to ask me questions. When the design is
silent or ambiguous, make a reasonable choice, log it in the inference log (question, choice, why,
design reference, data or code) and continue. Prefer choices that live in data files.

Rules for this run:
- Work only in this worktree (E:\football\.claude\worktrees\topics-1-2). Part A goes on
  mgmt/topics-3-6, then create mgmt/topics-7-8 from it for Part B. Another session works in
  E:\football on sim/ and unreal/; never touch its files.
- I authorise a commit at the end of each milestone on those branches. Never push, never merge into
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
