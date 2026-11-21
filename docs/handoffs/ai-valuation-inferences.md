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

## AV1

**V3. Which ages the projection reads.** #11 §1: decline "from his age, his position's defaults and the development
label"; the cliff stays hidden. Choice: the position's public base ages (positions.json `areaAges`, weighted physical
0.5 · technical 0.3 · mental 0.2, and the middle of its `cliff` range), never the player's own dials. Growth closes
35 % of the gap to the believed potential a season before the peak, 12 % during it; decline 2.5 a season after the
peak (× the position's decline multiplier), 4 more from the cliff. The development label and scout-note curve hints
aren't read yet: the potential band already carries the scouts' growth read, and no stored label exists. Data:
`ai/valuation.json` projection.

**V4. Health in the projection.** #11 §1: "serious injuries and medical notes lower the projection and widen it".
Choice: Y1's available share = 1 − the middle of the recovery range the team sees ÷ the weeks left; an open re-injury
window adds 1.5 to the band. Injury history and medical notes beyond that wait for #33's medical view. Data:
`reinjuryWiden`.

**V5. The chance to keep a player after his deal.** #9 §2: by team control (rookie deal, option, RFA high; a UFA by
his risk of leaving). Choice: option 0.9, ERFA 0.97, RFA 0.85; a UFA on his own team = 1 − the team's own
risk-of-leaving read (likelihood.h); on another team 0.45; each later UFA season × 0.7. Data: `projection.keep`.

**V6. Cached per day, not per week.** #9's build notes say refreshed weekly. A weekly cache would make a saved and
reloaded game decide differently mid-week from one that ran on. Choice: per day, refreshed sooner when he moves, signs
or gets hurt. Code: `projection.cpp`.

**V7. The role overall.** #9 §1: valued at the role he'd fill on this team. Choice: the team's belief of his overall
plus his scheme fit there (the same fit World::value uses). Role overalls per slot come with #12's packages later.
