# Foundational C learner pilot plan

Start with one observed walkthrough of First Programs, then run a paid
Hybrid 1-on-1 pilot with 3–5 M.3–M.5 learners preparing for TCAS CS/CE
portfolios or Pre-POSN Camp 1. See
[Pilot Offer v1](../strategy/pilot-offer-v1.md) for pricing, messaging, and
outreach scripts, and [Product Ladder](../strategy/product-ladder.md) for
how Pilot 1 feeds later tiers. The course outcome is for each learner to
build, test, publish on GitHub, and defend the
[Score Summary CLI](../../courses/c-foundations/student/PROJECT.md).

The [course roadmap](../../courses/c-foundations/student/SUBJECT.md) has five modules. Each module
builds from Exercises to a Milestone, with a worked example and a
Self-check. Bonuses are optional. A previous clean export passed all
87 module checks and eight capstone examples. Verify the particular
archive the pilot will receive.

## 1. Prepare and verify the release

- [ ] Keep instructor implementations, private assessment prompts, and
  cohort notes outside `student/` export paths. Keep learner-facing
  practice checks in the archive. Reference solutions live under
  `courses/c-foundations/instructor/solutions/` and are never exported.
- [ ] Export from a clean checkout of the commit chosen for the pilot.
  Give the archive a name such as
  `rtg-foundational-c-pilot-v1.tar.gz` and record the source commit.
  Follow the [export instructions](../../docs/export-rules.md).
- [ ] Extract the exact archive into a fresh folder. Check the file list
  and contents for answer keys, private notes, learner information,
  credentials, and Git history. Confirm it includes the workbooks,
  starters, public checks, Self-checks, and Course Project brief.
- [ ] Follow the learner setup from the extracted copy. Run Club Title,
  the module checks, and the capstone examples. If you later issue a
  correction, use a new version, explain the changes, and give learners
  a way to keep their existing work when they update.

## 2. Prepare the learner environment

- [ ] Write a one-page setup guide. Use Debian as the reference setup,
  with Debian on WSL 2 for Windows. Offer a Debian VM where appropriate
  and consider an individual hosted Linux workspace for learners who
  cannot install the tools.
- [ ] End setup with three observable results. `cc --version` works,
  `make --version` works, and
  [Club Title](../../courses/c-foundations/student/modules/01-first-programs/README.md#club-title)
  prints `Code Club`.
- [ ] Prepare an optional reference container when useful. Use a
  specific Debian release, a C17 compiler, GNU Make, and a normal user.
  Keep the image toolchain-only and mount the extracted student folder.
  Keep private repo files and credentials outside the image and mounted
  folder. Test the full archive in the image, including the
  `/dev/full` Bonus and capstone examples, before offering it.

## 3. Observe one learner

- [ ] Give one beginner the archive and observe them through Module 1.
  See whether they can find the first source file, compile and edit
  Club Title, read the result that applies to their edit, and recognize
  when the required work is complete.
- [ ] Record where they needed help and how long the required work took.
  Use that evidence to improve the first-run instructions and decide
  whether setup needs a hosted fallback.

## 4. Deliver the paid Hybrid 1-on-1 pilot

- [ ] Run the 3-week Hybrid 1-on-1 offer defined in
  [Pilot Offer v1](../strategy/pilot-offer-v1.md): 3–5 founding seats at
  1,990 THB (regular 2,990 THB), PromptPay payment, 30-day completion cap,
  and a 100% refund guarantee after Session 1 / Module 1. Keep the 390 THB
  Self-Study Workspace Kit as a quiet downsell only if 1,990 THB is over
  budget.
- [ ] Give accepted learners a restricted download link for the versioned
  export (`make export`), record which `VERSION` each person received, and
  give them a private submission channel (private GitHub repo or private
  thread). Explain what learners can publish in their portfolio (their own
  `score-summary.c` and README, not the redistributed course pack).
- [ ] Deliver the 4 live 1-on-1 sessions (45–60 min each) plus async chat
  Q&A: **S1** Setup + Module 1 → **S2** Modules 2–3 check-in →
  **S3** Modules 4–5 + Capstone kickoff → **S4** Live Code Defense (mock
  portfolio interview) + GitHub portfolio publish + 1-page written summary.
- [ ] Keep instructor feedback and assessment notes private. If you run a
  submission yourself, use a disposable environment with only that
  submission and the check files.

## 5. Run pilot communication and outreach (defer static website)

- [ ] Skip building a static website for Pilot 1. Use direct network
  outreach and Thai TCAS/POSN communities (Facebook groups, Dek-D) using
  the copy in [Pilot Offer v1](../strategy/pilot-offer-v1.md), paired with
  one clean terminal screenshot or 15-second clip of `make` passing checks.
- [ ] Offer Club Title + a free 15-minute trial call as a low-friction
  preview for hesitant leads. Distribute the full archive only to paid
  learners.
- [ ] Use a minimal classroom channel for delivery—either a tiny 5-channel
  Discord (`#start-here`, `#announcements`, `#setup-help`, `#c-questions`,
  and one voice channel for screen-share) or whatever chat + video tool
  your first 3–5 learners already use (LINE + Google Meet).
- [ ] Build a 1-page static storefront *after* Pilot 1 finishes, once you
  have real completion times, blocker fixes, and student capstone examples
  to recruit strangers beyond your direct network.

## 6. Gather evidence during the pilot

Set up one private spreadsheet before sending the first invitation.
Use learner IDs in the evidence sheet and keep contact and payment
details separate.

| When | How to gather evidence | What to record |
| --- | --- | --- |
| Recruiting | Log each invitation. If someone declines, offer one optional question about what made the pilot a poor fit. | Whether they were invited, interested, paid, or declined. Capture reasons in their own words when offered. |
| First setup | Watch a beginner follow the setup and Club Title instructions. Note when they ask for help. | Time to the first successful run, the exact step they got stuck on, what they tried, and what helped. |
| After each module | Ask how much active time the required work took and where they got stuck. Log your support and review time separately. | Required work completed, estimated learner time, the main blocker, and actual instructor minutes. |
| At the capstone | Use the same prompts for everyone. Ask learners to run a normal case and an edge case, then explain one decision in their code. | Whether they could build, test, and explain the program, and where they needed a prompt. |

Use one row per observed blocker with these fields:

```text
Learner ID | Module | What happened | What helped | Minutes spent | Possible change
```

Write the observation before deciding what to change. For example,
“Room Sign passed, but the learner kept debugging because Club Poster
still failed” points to a specific place to clarify the check output.

## 7. Review results and revise

- [ ] Review invitations, paid seats, capstone completions, time spent
  on required work, and instructor time per learner. Look for blockers
  that came up more than once.
- [ ] Watch two transitions in particular. In Numbers and Input, check
  whether learners understand how the runner calls their function.
  In Loops, check whether learners can separate the count, prices,
  walk-up codes, and stop signal before writing Ticket Session.
- [ ] Use those results to revise pacing and instructions and decide
  what belongs in the self-paced and mentored versions.

## If a handout is exposed

1. Identify the release and what was exposed. Remove unintended access
   you control and document where the file appeared. Downloaded copies
   can persist.
2. If the archive included solutions or private assessment material,
   issue a corrected version and replace the exposed material before
   using it for assessment.
3. If credentials were included, revoke or rotate them immediately. If
   learner information was included, restrict access, document the
   exposure, and check the applicable notification requirements.
