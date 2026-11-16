# Prompt — paste into a new Claude Code session opened at `E:\football`

```
Implement the v1 scope of management Topics 1 (League and world) and 2 (People) for this project.

Start by reading docs/handoffs/topics-1-2-implementation.md in full — it is your brief: scope,
architecture, milestones MG1–MG14 (MG14 is the HTML report viewer, steps in section 10), git
rules, and the logs you must keep. Then read CLAUDE.md,
docs/HANDOFF.md, docs/design/01-league-and-world.md and docs/design/02-people.md.

Work through every milestone in order without stopping to ask me questions. When the design is
silent or ambiguous, make a reasonable choice, record it in docs/handoffs/topics-1-2-inferences.md
(question, choice, why, design reference, whether it's data or code), and continue. Prefer choices
that live in data files so I can change them later.

Rules for this run:
- Work in a separate git worktree on branch mgmt/topics-1-2. Another session is working on sim/ and
  unreal/ in the main working tree — never touch its files.
- I authorise a commit at the end of each milestone on that branch. Never push, never merge into
  main, never rewrite history, never commit build output.
- Don't change sim/ or unreal/. The only shared-file change allowed is adding the new
  subdirectories to the root CMakeLists.txt. Put sim-side needs in
  docs/handoffs/sim-integration-notes.md instead.
- Every milestone ends with the build green and all tests passing. If something won't pass after a
  real effort, log it in docs/handoffs/topics-1-2-progress.md, make the smallest safe choice and
  move on — don't skip silently.
- Update the progress log after every milestone so a fresh session could resume.
- Still ask before anything destructive (deleting files outside your new folders, history
  rewrites).

When everything is done, put a summary at the top of the progress log: what works, the exact
commands for me to run the report tool, how to open the viewer (docs/reports/index.html), what's in
docs/reports/, the 10 inferences I should review first, and known gaps.
```
