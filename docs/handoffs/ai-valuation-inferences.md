# #9 AI valuation and #10 league moves and news — inferences

Choices made without stopping for questions (brief §1: question, choice, why, design reference, data or code). Rob:
the most important ones are gathered at the top of `ai-valuation-review.md` when the run ends.

## AV0

**V1. Branch base.** Main had moved past the fog merge (2173203) to 08029cc by the time the cap check was committed;
the brief says branch from main once it has the merge. Choice: branch from 08029cc and cherry-pick the cap check
(f5aae83) as the first commit, as the management session relayed. Code: git.

**V2. The fog work's quantile stays.** #9 §3 lists 30th / 40th / 50th; the fog work tuned 10th / 15th / 22nd to keep
claims near ~230 and trades near ~90. The brief says keep them unless the new model needs a retune. Choice: keep them
in AV2 and retune only if the soak says so. Data: `data/roster/policy.json` value.riskQuantile.
