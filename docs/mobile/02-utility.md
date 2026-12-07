# Milestone: `Mobile Readiness - Utility`

Repository: `etib-corp/utility`
Milestone: [Mobile Readiness - Utility](https://github.com/etib-corp/utility/milestone/2) (number 2)
Total: 3 new issues, **≈ 4.5 person-days**. All filed; the numbers are the
created issues.

Goal: the event vocabulary and the engine interface stop assuming a mouse and
a hardware keyboard, without breaking the desktop or XR platforms.

Why here: every other layer consumes `utility::event` values and
`utility::Engine`. Adding the vocabulary once, here, avoids Guillaumes and
evan inventing their own.

---

## U1 — `feat(event): add pointer events for touch and pen`

- Labels: `enhancement`, `event`
- Depends on: none
- Estimate: 3 d
- [#135](https://github.com/etib-corp/utility/issues/135)

**Body**

```markdown
## Context

The event set under `headers/utility/event/` has mouse, keyboard, text input,
quit, file drop and the XR hand family. There is no touch or pointer event, so
a platform has either to pretend a finger is a mouse — losing multi-touch,
pointer identity and cancel semantics — or to define its own type outside the
library.

## Proofs

- `headers/utility/event/` — no `touch*`, `pointer*` or `gesture*` header.
- `MouseButtonEvent`/`MouseMotionEvent` carry a single position and no
  pointer identifier (`headers/utility/event/mouse_button_event.hpp`,
  `mouse_motion_event.hpp`).
- Events follow one pattern: a class deriving `Event`, a nested
  `Factory : Event::AbstractFactory` with `create()` and `createTyped()`, a
  source file under `sources/event/`, and an entry in `cmake/Sources.cmake`
  (for example `sources/event/mouse_motion_event.cpp`).

## Ways to fix

Add `sources/event/pointer_event.{hpp,cpp}` and the matching header:

- `PointerPhase { Down, Move, Up, Cancel }`,
- `PointerKind { Touch, Mouse, Pen }`,
- a pointer identifier (stable per finger for the duration of a touch),
- position in surface pixels, plus optional pressure and a timestamp,
- the usual `Factory`, `createTyped()`, setters/getters and
  `operator<<`.

Register the source in `cmake/Sources.cmake`, add unit tests under
`tests/sources/event/`, and keep the existing mouse events untouched: a
desktop platform may emit both, with `PointerKind::Mouse`.
```

---

## U2 — `docs(api): document the pointer model and where a platform emits it`

- Labels: `documentation`
- Depends on: U1
- Estimate: 0.5 d
- [#136](https://github.com/etib-corp/utility/issues/136)

**Body**

```markdown
## Context

After U1 the library has two overlapping input vocabularies (mouse events and
pointer events). Consumers need one documented rule about which to listen to,
otherwise guillaume, evan and applications will each choose differently.

## Proofs

- `docs/ARCHITECTURE.md` and `docs/MODULES.md` describe the event module
  without a pointer concept; the mouse events are documented as the desktop
  input path.
- `headers/utility/event/mouse_motion_event.hpp` states its position is a 2D
  screen position, with no statement about touch or DPI.

## Ways to fix

Document, with a short section in `docs/ARCHITECTURE.md` (and a pointer in the
event headers):

- pointer events are the platform-neutral input for touch and pen; mouse
  events stay the desktop contract and platforms may emit both;
- the coordinate space (surface pixels, origin top-left) and who converts to
  density-independent units (the consumer, using a density scale it receives
  from its host);
- the guarantee a platform must provide on focus loss: one
  `PointerPhase::Cancel` per pressed pointer;
- the migration note for consumers that only handle mouse events today.
```

---

## U3 — `feat(engine): let the UI ask the platform for text input`

- Labels: `enhancement`, `core`
- Depends on: none
- Estimate: 1 d
- [#137](https://github.com/etib-corp/utility/issues/137)

**Body**

```markdown
## Context

`utility::Engine` is the single platform integration point of the UI
(guillaume's `docs/ENGINE_COUPLING.md` makes that decision explicit). It can
create objects, draw, present and poll events, but it has no way to ask the
host to raise an on-screen keyboard or to read the editing state of a field.
On a phone, text entry therefore cannot be implemented above this line.

## Proofs

- `headers/utility/engine.hpp` — the interface offers rendering, object
  lifecycle, viewport input capture and the event callback; no text-input
  method.
- guillaume's `systems::TextInput` only reacts to `TextInputEvent`
  (`sources/systems/text_input.cpp` in guillaume), which a soft keyboard
  cannot deliver without a host-side bridge.

## Ways to fix

Add non-breaking virtuals with a default no-op and an "unsupported" result,
the way `IPlatform::setAREnabled` does in evan:

- `virtual void requestTextInput(const TextInputRequest &)` — show the
  keyboard, with the current text, selection and input type (text, number,
  multiline);
- `virtual void cancelTextInput()` — hide it, on blur or scene change;
- an optional `virtual bool isTextInputAvailable() const`.

Keep `TextInputEvent` as the delivery path for committed text and
`TextEditingEvent` for incremental edits, so a host that has no keyboard can
still drive the field from a physical one. Unit-test the defaults and document
the contract in `docs/ARCHITECTURE.md`.
```

---

## Applying later

```sh
gh api repos/etib-corp/utility/milestones \
  -f title='Mobile Readiness - Utility' \
  -f description='Pointer events and a text-input request, so touch devices can drive the UI.' \
  -f state=open
gh issue create --repo etib-corp/utility --title 'feat(event): add pointer events for touch and pen' \
  --label enhancement,event --milestone 'Mobile Readiness - Utility' --body-file /tmp/body.md
```
