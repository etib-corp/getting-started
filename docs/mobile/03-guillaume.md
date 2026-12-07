# Milestone: `Mobile Readiness - Guillaume`

Repository: `etib-corp/guillaume`
Milestone title to create: `Mobile Readiness - Guillaume`
Description: `Touch-first interactions, on-screen keyboard support and density-aware layout.`
Total: 6 new issues + 1 existing epic, **≈ 27 person-days**.

Goal: the same scenes work with a finger on a phone-sized screen — tap, drag,
fling, focus, back and text entry — and look right at any density.

Existing entry to attach unchanged:

| # | Issue | Role |
| --- | --- | --- |
| G0 | [#273](https://github.com/etib-corp/guillaume/issues/273) `feat: support touch input and the on-screen keyboard` | Epic. G1, G2 and G4 are its sub-issues. |

Design decision taken here for a first increment: **normalize a pointer to
the existing mouse interaction model at the event bus**, and add first-class
pointer components later. That keeps the widget API stable, gets every
existing widget working on touch, and confines the multi-touch limitation to
a documented follow-up.

---

## G1 — `feat(input): drive the existing interactions from a pointer and drop hover on touch`

- Labels: `enhancement`
- Depends on: U1 (`utility` pointer event)
- Estimate: 6 d
- New issue; sub-issue of #273

**Body**

```markdown
## Context

Every interactive widget is built by `makeInteractive()`, which wires
`MouseHoverInteraction`, `MouseButtonInteraction` and their hand equivalents
(`sources/systems/interaction_helpers.cpp:51-102`). Hit testing starts from
mouse events: `sources/systems/mouse_button.cpp:67` and
`sources/systems/mouse_motion.cpp:63` call
`engine.getView().viewPointToRay(position)`. A touch screen delivers pointer
down/move/up/cancel, so a tap works once the events exist, but hover state,
drag and press cancellation do not.

## Proofs

- `headers/guillaume/components/mouse_hover_interaction.hpp:59` — the only
  hover source; `systems::MouseMotion` sets it from motion events, so a touch
  that ends leaves an entity hovered until the next motion.
- `systems::Drag` (`sources/systems/drag.cpp`) requires a pressed
  `MouseButtonInteraction` or `HandButtonInteraction`; nothing sets those from
  a pointer.
- `systems::Focus` moves with Tab (`sources/systems/focus.cpp:313`).
- New systems must be registered in `sources/systems/core_systems.cpp`, the
  single list documented in `headers/guillaume/systems/core_systems.hpp`.

## Ways to fix

- Add `systems::Pointer` in the Event phase, registered after
  `MouseMotion`/`MouseButton` and before `Focus`/`StyleState`: on
  `PointerPhase::Down` inside an interactive entity, set
  `MouseButtonInteraction`'s left button; on `Up`, release it and clear
  hover; on `Cancel`, release every pressed pointer without firing handlers.
- Add tap slop (start from `theme::SpacingScale::MinTouchTarget`, 48) so a
  small move does not turn a tap into a drag, and a long-press threshold that
  can be handled by the existing button press handler.
- Make `isHovered()` return false while the driving pointer is a touch, and
  clear hover on `PointerPhase::Up`.
- Keep `MouseMotionEvent` handling untouched for desktop.
- Tests: a tap fires the release handler, a cancel does not, hover never
  sticks, and the system ordering constraints stay valid.
```

---

## G2 — `feat(scroll): drag and fling scrolling for touch`

- Labels: `enhancement`
- Depends on: G1
- Estimate: 5 d
- New issue; sub-issue of #273

**Body**

```markdown
## Context

`systems::Scroll` consumes `MouseWheelEvent` only
(`sources/systems/scroll.cpp:30`) and applies `offset * step` to the
`Scrollable` content offset, clamped against `Bound`. On a phone there is no
wheel, so a long page cannot be scrolled at all.

## Proofs

- `sources/systems/scroll.cpp:30` — `EventManager<MouseWheelEvent>`.
- `headers/guillaume/components/scrollable.hpp:122` — `getScrollStep()`;
  there is no velocity, momentum or drag path.
- `systems::Drag` exists but is attached to widgets that opt into
  `DragInteraction`, not to scroll containers.

## Ways to fix

- Extend `Scroll` (or add `systems::TouchScroll` in the Event phase after the
  pointer systems) to consume pointer motion while a pointer is down inside a
  `Scrollable` entity: accumulate the delta, apply it to `contentOffset`,
  clamp with the existing `clampOffset(bound)`.
- When the drag exceeds the tap slop, mark the gesture as a scroll so the
  button release handler of the widget under the finger is not fired.
- Add fling: keep the last few deltas, or a velocity estimate with a decay
  curve, and continue the offset after `PointerPhase::Up` until it falls
  below a threshold or the bounds clamp it.
- Nested scrollables: the nearest ancestor consumes the gesture; the root
  scene keeps the existing behaviour otherwise.
- Keep the wheel path for desktops; add a `Scrollable` flag if a container
  must not scroll by touch.
- Tests: drag scrolls, fling decelerates and clamps, a drag does not click,
  the wheel still works.
```

---

## G3 — `feat(focus): blur on an outside tap and map the back action`

- Labels: `enhancement`
- Depends on: G1
- Estimate: 2 d
- New issue

**Body**

```markdown
## Context

Focus already follows a press: `systems::Focus::update()` sets the focus when
the left mouse button (or a hand button, pinch or poke) is pressed on an
interactive entity, and it calls `engine.setShouldCaptureViewportInput(false)`
at the same time (`sources/systems/focus.cpp:172-231`). Once G1 turns a touch
into that press, tapping focuses a field on a phone without extra work. What
a phone still lacks is leaving a control and closing overlays, which need
Escape today.

## Proofs

- `sources/systems/focus.cpp:101` — `clearFocus()` exists, but its only call
  site is `:148`, when the focused entity stops being interactive. A press
  anywhere else moves the focus only if that entity is focusable; otherwise
  the old field keeps the focus.
- `sources/systems/focus.cpp:313-321` — Tab/Shift+Tab traversal.
- `sources/systems/overlay.cpp:51-52` — the top overlay closes on
  `KeyboardEvent::ScanCode::Escape` and nothing else.
- `sources/systems/focus.cpp:225-231` — focus toggles the engine's viewport
  input capture, so a phone host must keep camera controls off (see
  getting-started A2).

## Ways to fix

- Blur on an outside press: in the Event phase, when a press lands on no
  focusable entity, call `clearFocus()` (and let G4 cancel the text input).
- Map the host's back action to Escape instead of inventing a new event: the
  platform emits a `KeyboardEvent` with `ScanCode::Escape`, which closes the
  top overlay, dialog or menu in the existing order. Document that contract in
  the platform notes so a host can implement it without a new event type.
- Tests: an outside tap blurs, a tap on a focusable entity moves the focus, a
  back key closes a drawer, then a dialog, then a menu, and the focus ring
  follows.
```

---

## G4 — `feat(text): use the host text input for TextField and Search`

- Labels: `enhancement`
- Depends on: G3, U3 (`utility::Engine` text input request)
- Estimate: 5 d
- New issue; sub-issue of #273

**Body**

```markdown
## Context

Text entry only works with a hardware keyboard: `systems::TextInput`
appends whatever `TextInputEvent` carries
(`sources/systems/text_input.cpp:31`). `TextField` and `Search` have focus,
selection and callbacks (`components/text_field_configuration.hpp`:
`ChangeHandler`, `onFocus`, `onBlur`, `MinWidth`), but no way to ask for an
on-screen keyboard.

## Proofs

- `sources/systems/text_input.cpp:31` — the only text source.
- `headers/guillaume/components/text_field_configuration.hpp` — no input
  type, selection or editing-state field, and nothing calls the engine.
- `utility::Engine` has no text-input method today (see utility U3).

## Ways to fix

- On focus of a `TextField`/`Search`, call
  `engine.requestTextInput(...)` (U3) with the current content, the input
  type (text, number, multiline) and the selection; on blur, scene change or
  back, call `cancelTextInput()`.
- Deliver committed text through the existing `TextInputEvent` and
  incremental edits through `TextEditingEvent`; the host implements the
  bridge, guillaume stays platform-free.
- Add the missing editing state to `TextFieldConfiguration` (selection range,
  input type, keyboard action) without breaking the builder defaults.
- Handle multi-line and send/submit actions through the existing change and
  focus callbacks.
- Tests: focus asks the engine, blur cancels, committed text lands in the
  field, a scene switch cancels the request.
```

---

## G5 — `feat(layout): density, safe areas and a phone-sized root layout`

- Labels: `enhancement`
- Depends on: U2 (documented coordinate/DPI contract)
- Estimate: 8 d
- New issue

**Body**

```markdown
## Context

A scene is placed 300 world units in front of the camera with a 50-unit gap
between root entities (`sources/scene.cpp`, `placeEntitiesInFrontOfView`).
Widget metrics are "dp-like" numbers (`MinTouchTarget = 48`,
`theme::SpacingScale`, `TextFieldConfiguration::MinWidth = 100`, fixed widths
in the samples). Nothing converts those to a device density, and nothing
keeps content inside a phone's rounded corners, notch or navigation bar.

## Proofs

- `sources/scene.cpp` — `constexpr float distance = 300.0f;` and
  `gap = 50.0f`, independent of the view's field of view and aspect ratio.
- `headers/guillaume/theme/tokens.hpp:434` — `MinTouchTarget = 48`; no scale
  factor is applied anywhere.
- `docs/audit/09-paper-parity.md:981` lists `statusBarHeight` and
  `safeAreaInsets` as unsupported.
- `headers/utility/graphic/view.hpp` exposes `setPerspective` and
  `getFieldOfView`, so the view can report the visible extent, but guillaume
  never uses it.

## Ways to fix

- Add a density scale to the application shell (set by the host, for example
  `Application::setDensity(scale)` or through the theme), and apply it where
  dp values become bounds and offsets. Keep the tokens in dp.
- Add safe-area insets (`top`, `right`, `bottom`, `left`, in dp) and apply
  them to the scene root placement and to full-screen containers.
- Replace the fixed 300-unit placement with a computed one: from the view's
  field of view and the container's height, choose the distance and scale
  that make the panel fit the visible width, with a minimum readable size.
- Provide a layout mode or breakpoint so a root `View` can stack horizontally
  on wide screens and vertically on narrow ones, and cap the width of a page
  at a readable maximum.
- Tests: scale and insets are applied, the root fits a 20:9 portrait view and
  a 16:9 landscape view, and the existing desktop/XR geometry does not change
  when density is 1 and insets are zero.
```

---

## G6 — `docs: describe the touch, IME and density behaviour`

- Labels: `documentation`
- Depends on: G1–G5
- Estimate: 1 d
- New issue

**Body**

```markdown
## Context

The library documents itself as "desktop and extended reality (XR)"
(`README.md`) and the interaction architecture assumes a mouse and a
keyboard. After G1–G5 the behaviour differs per input kind, which must be
written down or it will be re-guessed.

## Proofs

- `README.md` — the positioning sentence.
- `docs/ARCHITECTURE.md`, `docs/HOW_GUILLAUME_WORKS.md` — event flow described
  for mouse, keyboard and hands only.
- `docs/ENGINE_COUPLING.md` — the engine interface is the integration point;
  the new text-input methods (U3) belong there.

## Ways to fix

Document: the pointer-to-interaction normalization and its multi-touch
limitation, the drag/fling scroll semantics and tap slop, the back-as-Escape
contract, the text-input request lifecycle, the density and safe-area
contract including who supplies them, and the phone layout mode. Update
`README.md`, `docs/ARCHITECTURE.md`, `docs/HOW_GUILLAUME_WORKS.md` and
`docs/ENGINE_COUPLING.md` in the same change.
```

---

## Out of scope for this milestone (follow-ups)

- First-class multi-touch (pinch, two-finger scroll) as pointer components
  replacing the mouse normalization.
- Bridging `components::Accessibility` to a platform accessibility service.
- Visual regression tests on mobile aspect ratios.

## Applying later

```sh
gh api repos/etib-corp/guillaume/milestones \
  -f title='Mobile Readiness - Guillaume' \
  -f description='Touch-first interactions, on-screen keyboard support and density-aware layout.' \
  -f state=open
gh issue create --repo etib-corp/guillaume \
  --title 'feat(input): drive the existing interactions from a pointer and drop hover on touch' \
  --label enhancement --milestone 'Mobile Readiness - Guillaume' --body-file /tmp/body.md
```
