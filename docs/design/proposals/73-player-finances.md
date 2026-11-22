# #73 Player finances — proposal

_Status: **dropped and merged into #45 (Rob 2026-11-22): "way too elaborate".** The real gap was how a player's ask,
and especially his guarantee ask, rises with his standing; that is now #45 A11 (asks anchored on comparables). Kept
for the record only; nothing here is current._

## Where things stand
- **Players want security or a chance to prove themselves** (#45): years and guarantees weigh by his "security vs
  prove-it" preference, and a **security need** pulls his self-belief toward today. Where that need comes from isn't
  designed; today it's personality and preference only.
- **Money is a preference** (importance 1–20, 05 L1) and **financial ambition** a personality trait (money first in
  talks, holdouts, coasting after a big deal).
- **Take-home pay** (#64, merged into #45): five tax levels per city; offers aren't shown in take-home terms.
- **Holdouts** (#40) cost fines and forfeited bonus money; nothing checks whether he can afford them.
- **Retirement** (02 #13) reads age, decline, injuries, contract, titles, personality and playing time, not money.
- **Not designed:** what a player has earned, saved or spent; post-career stories.

## Principles
1. **Money is a state, not a rating.** He has savings, the result of what he earned and how he spends; no new rating
   (one person model).
2. **Spending comes from who he is**: personality, background (#68) and family, as odds.
3. **Finances act through existing levers**: his security need in #45, holdout odds in #40, retirement odds in 02.
4. **Shown as words, fogged** (#24 states): you learn about a player's money the way you learn his personality.

## Part A: the engine

### A1. Savings
- **Career earnings in:** every dollar paid (bonuses when paid, salary weekly), less taxes by his city's level (#45),
  less his agent's fee (placeholder 3 %).
- **Spending out:** a share of his earnings each season by his **spending habit** (A2), plus fixed living costs that
  rise with his biggest contract (lifestyle creep: he keeps spending like his best year).
- **One-off events** (rare, by odds): a bad investment, a divorce or family costs, a business that pays off. Logged
  as news only when public (#55 media).
- **His state** (words): **Broke · Stretched · Comfortable · Secure · Set for life** (placeholders), from savings
  against his living costs (years of living costs saved).

### A2. Spending habit (odds, not a rating)
- Seeded at creation from **personality** (high professionalism and low ego save more; high financial ambition earns
  hard but spends loud; high ego spends on show), **background** (#68: a family relying on him, where he grew up) and
  noise.
- Drifts slowly with age (most players save more after 30) and with mentors (#8: a veteran who teaches money sense).
- **About 1 in 6 players end up Stretched or Broke within a few years of a big contract** (placeholder; to source).

### A3. What finances change
- **Security need (#45):** Broke and Stretched players weigh guarantees and signing bonuses higher and take shorter
  prove-it deals less (placeholder: guarantee weight +10 % at Broke); Set-for-life players take prove-it deals, team
  options and incentives more readily, and choose by winning, role and fit over money.
- **Holdouts (#40):** a Broke player rarely holds out (he can't afford the fines); a Set-for-life player with high
  financial ambition holds out more readily. Hold-ins (showing up but not practising fully) stay possible for both.
- **Retirement (02):** Set for life retires a little earlier when declining or hurt; Broke plays on, takes minimum
  deals and comeback attempts (odds).
- **Mood:** money worries add a small mood weight while Broke, more if he's out of contract.
- **Late-career market:** Broke veterans take any guarantee, so they're cheap depth; Set-for-life veterans can be
  expensive to keep in a backup role.

### A4. Post-career stories
- When he retires, his state and personality set odds for what follows: coaching, scouting, media or agent work
  (#68 careers), a business success, or financial trouble (news, occasionally a comeback attempt).
- Stories appear in the news and on his person page's Career and history tab (#71).

### A5. Fog and display
- **Your own players:** the state word on the Contract tab once your business staff know him (by their Business
  ratings and his time with you), plus a note when it matters ("needs this deal", "doesn't need the money").
- **Others and free agents:** a scout or agent note when known ("money's tight", "set for life"), sometimes wrong.
- **Negotiation:** his security need already shows through #45's fit marks; the note explains why.
- **Take-home:** stays as #45 left it (no take-home numbers on offers).

## Part B: screens
- **Contract tab:** his financial state word and note (own players), career earnings.
- **Negotiation:** the note beside his security preference.
- **Person page, Career and history:** career earnings and, after retirement, what became of him.
- **News:** public money stories (big purchases, trouble, post-career).

## Soak checks
| Check | Target (placeholder; to source) |
|---|---|
| Players Broke or Stretched after a big contract, within 5 years | about 1 in 6 |
| Guarantees asked by state | Broke players ask for noticeably more guaranteed money than Set-for-life ones of the same value |
| Holdouts by state | rarer for Broke players |
| Retirement age by state | Set for life retire a little earlier, Broke a little later |
| League money paid | unchanged by this feature (it moves who takes what, not the market's level) |

## Build notes
- Savings, spending habit and state per player; updated weekly with pay, seasonally with spending; one-off events
  in the off-season pass.
- Hooks: #45's security weight, #40's holdout odds, 02's retirement odds, mood.
- Export: state, note and career earnings for own players; notes for others. Headless first.

## Questions for Rob
1. **Money as a state** (savings from earnings, taxes, agent fee and spending), shown as words Broke → Set for life?
   _Recommend yes._
2. **Spending habit seeded from personality, background and family**, drifting slowly, with lifestyle creep after a
   big contract? _Recommend yes._
3. **Finances move his security need**, holdout odds, retirement odds and mood, through those systems? _Recommend
   yes._
4. **Rare one-off money events** (bad investments, family costs, a business success)? _Recommend yes, rare._
5. **Post-career stories** from his state and personality? _Recommend yes._
6. **Fogged:** your business staff learn your players' state; others only through notes? _Recommend yes._

## Suggested backlog items
- **Endorsements and player brand:** sponsorship deals that add to his earnings, make some players care more about
  market size than salary, and tie to #29 sponsors and fan types.
- **Players' union and league rules:** a union with its own leaders (players as people) that negotiates rule changes
  between seasons (#18), the minimum salary and benefits.
