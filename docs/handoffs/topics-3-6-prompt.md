# Prompt: paste into a new Claude Code session opened at `E:\football\.claude\worktrees\topics-1-2`

```
Finish management Topics 1–2 and then implement the v1 scope of Topics 3–6 for this project.

Your brief is docs/handoffs/topics-3-6-implementation.md on the main branch. This worktree's branch
is older, so read it from the main working tree at E:\football\docs\handoffs\ (read only) or with
`git show main:docs/handoffs/topics-3-6-implementation.md`. Read it in full: it has the three parts
(A: MG15 catch-up, B: review pack, C: Topics 3–6 as MG16–MG33), the scope, the git rules and the
logs to keep. Then read CLAUDE.md, docs/handoffs/topics-1-2-implementation.md and the design docs
it lists, always the versions on main.

Work through every milestone in order without stopping to ask me questions. When the design is
silent or ambiguous, make a reasonable choice, log it in the inference log (question, choice, why,
design reference, data or code) and continue. Prefer choices that live in data files.

Rules for this run:
- Work only in this worktree (E:\football\.claude\worktrees\topics-1-2). Parts A and B go on
  mgmt/topics-1-2, then create mgmt/topics-3-6 from it for Part C. Another session works in
  E:\football on sim/ and unreal/; never touch its files.
- I authorise a commit at the end of each milestone on those branches. Never push, never merge into
  main, never rewrite history, never commit build output.
- Don't change sim/ or unreal/. Put sim-side needs in docs/handoffs/sim-integration-notes.md.
- Every milestone ends with the build green, all tests passing and the reports and viewer
  regenerated. If something won't pass after a real effort, log it in the progress log, make the
  smallest safe choice and move on. Don't skip silently.
- Update the progress log after every milestone so a fresh session could resume.
- Still ask before anything destructive (deleting files outside your folders, history rewrites).

When everything is done, write docs/handoffs/topics-3-6-review.md and a summary at the top of the
progress log, as the brief's Finish section says, so I can review it.
```
