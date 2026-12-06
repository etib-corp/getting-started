# Mobile readiness — cross-repo plan

**Status: evan, utility and maïs are filed on GitHub (#201, #39 attached and
their milestones created). guillaume and getting-started are still drafts.**

Scope: a developer can build, install, run and iterate on this application on
an **Android phone or tablet**, with touch input and a phone-sized layout.
Meta Quest keeps working unchanged.

Excluded from this milestone set (separate later milestones):
iOS, Play Store release (signing, AAB, 16 KB page size, listing), TalkBack
bridge, performance/memory hardening, Meta Horizon Store, product features.

## Milestones, one per repository

| # | Repository | Milestone title | Entries | New issues | Estimate | State |
| --- | --- | --- | --- | --- | --- | --- |
| 00 | this document | plan and application procedure | — | — | — | — |
| 01 | `etib-corp/evan` | `Mobile Readiness - Evan` (milestone 5) | 8 (E0–E7) | 7 | — | filed |
| 02 | `etib-corp/utility` | `Mobile Readiness - Utility` (milestone 2) | 3 (U1–U3) | 3 | — | filed |
| 03 | `etib-corp/guillaume` | `Mobile Readiness - Guillaume` | 7 (G0–G6) | 6 | 27 d | draft |
| 04 | `etib-corp/mais` | `M5 - Mobile readiness on Android phones` (milestone 5) | 2 (M1–M2) | 1 | — | filed |
| 05 | `etib-corp/getting-started` | `Mobile Readiness - Android phone` | 6 (A1–A6) | 6 | 20 d | draft |

Total: **≈ 75.5 person-days ≈ 15 person-weeks**, consistent with the
14–18 person-week estimate for a usable beta.

Existing issues reused by the plan (do not duplicate):

| Repo | Issue | Role |
| --- | --- | --- |
| evan | #201 — Android windowed platform and backend | epic, in the milestone; parent of E2–E5 |
| guillaume | #273 — touch input and on-screen keyboard | epic; parent of G1, G2, G4 (draft) |
| mais | #39 — host-supplied Python home | becomes M1, in the milestone, on the mobile critical path |

## Why the order matters

`evan` is the gate: nothing runs on a phone until a windowed Vulkan surface
exists. `utility` and the `guillaume` layout work are independent and can start
the same day. `getting-started` can be written against the `evan` headers as
soon as they exist.

## Dependency graph

```text
U1 pointer event ──────┬──► E4 input ──────────┐
                       ├──► G1 touch ──┬──► G2 scroll
                       │               └──► G3 focus/back ──► G4 text (U3)
U3 text-input request ─┘
U2 docs (after U1)

E1 cmake backend ──► E2 platform ──► E3 swapchain ──► E5 view/aspect
                                 │
                                 └──► A1 phone flavor/host ──┬──► A2 wiring
                                                             ├──► A5 CI
E6 cache helper (independent)                                └──► A4 settings
G5 density/layout ────────────────────────────────► A3 sample UI
M1 python home (independent; removes the A1 workaround)
E7, G6, M2, A6 documentation, spread through the work
```

Critical path: `E1 → E2 → E3 → A1 → A3`, with `U1 → G1 → A2` in parallel.
`U3 → G4 → A1 (IME shim)` is the second path and the first thing to schedule
after `G1`.

## Phases

| Phase | Can start | Contents |
| --- | --- | --- |
| A | day 1 | E1, E6, U1, U3, M1; G5 design; A4 |
| B | after A | E2, E3, G1, U2, A1 skeleton |
| C | after B | E4, E5, G2, G3, A1, A5 |
| D | after C | G4, A2, A3, E7, G6, M2, A6, integration and device smoke |

## Definition of done for the milestone set

1. `./gradlew assemblePhoneDebug` builds an APK without
   `libopenxr_loader.so`, and `assembleQuestDebug` still builds the VR one.
2. On a physical phone: Home and all 11 gallery pages open by tap; long pages
   scroll by drag and fling; rotation keeps tap targets correct;
   background/foreground resumes rendering; Back closes overlays, menus and
   drawers before leaving the scene.
3. A text field focuses by tap, raises the soft keyboard, accepts text,
   submits and hides the keyboard on blur.
4. `scripts/app.py` runs unchanged on the phone, without the `PYTHONHOME`
   workaround, and the C++ fallback still shows a status line when the script
   fails.
5. Desktop and Quest builds are unaffected: `ctest --preset default` and the
   Quest APK content check stay green.
6. README, `docs/evan.md`, `platforms/android/README.md` and `AGENTS.md`
   describe the three targets.

## How to apply the remaining drafts

`etib-corp/evan`, `etib-corp/utility` and `etib-corp/mais` are filed: their
milestones and issues exist and this document no longer needs to create them.
Only `03-guillaume.md` and `05-getting-started.md` are drafts, and only
`guillaume#273` and getting-started have no milestone yet.

For each of those two, create the milestone first (`gh api
repos/<owner>/<repo>/milestones` with the `title` and `description` at the top
of the file, `state=open`), then, for each issue, write its body to a
temporary file and:

```sh
gh issue create --repo etib-corp/<repo> \
  --title '<title from the file>' \
  --label <labels from the file> \
  --milestone '<milestone title>' \
  --body-file /tmp/issue-body.md
```

Attach the new guillaume issues as sub-issues of the epic afterwards:

```sh
parent=$(gh api repos/etib-corp/guillaume/issues/273 --jq .id)
child=$(gh api repos/etib-corp/guillaume/issues/<new-number> --jq .id)
gh api repos/etib-corp/guillaume/issues/273/sub_issues -F sub_issue_id="$child"
```

Do not set assignees, priorities or dates: maintainers decide those.

## Check before applying

- Re-check the two epics (#201, #273) are still open at the pinned revisions;
  if a library has moved since this draft, re-validate the file/line
  references in each body.
- Confirm the backend name chosen in E1 with the evan maintainers; the
  getting-started work (A1) depends on that exact option name.
- Decide the phone `minSdk` (A1) before writing the flavor.
