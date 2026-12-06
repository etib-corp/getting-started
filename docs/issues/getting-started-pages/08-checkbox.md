---
title: "docs: add a getting-started page for the Checkbox, with a runnable example page"
labels: documentation, enhancement
blocked_by: 00-index-and-template.md
estimate: 1 d
---

## Context

`Checkbox` is a box the user checks, unchecks or leaves indeterminate, with a label. The sample creates one in `src/scenes/gallery/SelectionPage.cpp:66` (the three states) and `:84` (the error and disabled variants), and that code is the only description of the API. `docs/` has one page per library and no per-widget page, so a reader who wants to add this widget to a scene has to read the gallery source and the guillaume header to find the builder call.

Today the widget is one row inside `src/scenes/gallery/SelectionPage.cpp`, among the other widgets of its family, so there is no way to run this example alone. This issue adds a dedicated scene, `src/scenes/widgets/CheckboxExamplePage.cpp`, that builds the examples this page documents; the page then quotes that scene, so the code on the page is the code the reader can run.

## Proofs

- `etib-corp/guillaume` at `15a2426` (pinned in `cmake/Dependencies.cmake:22`), `headers/guillaume/entities/checkbox.hpp:89` — `Checkbox::Builder`; `makeCheckbox()` at line 191.
- `src/scenes/gallery/SelectionPage.cpp:54-90` — the sample's call:
  ```cpp
  using Checkbox = entities::Checkbox;
  Checkbox::Builder builder(registry, *row);
  auto checked = builder.makeCheckbox(
      row, Checkbox::State::Checked, Checkbox::Variant::Enabled, "Checked");
  checked->setOnValueChange([](Checkbox::State state) {
      logger("Checkbox state: "
             + std::to_string(static_cast<int>(state)))();
  });
  ```
- `src/Application.hpp:44-51` — the scene list; today it holds the eleven family pages only, and a scene that is not listed here exists on no host.
- `src/scenes/HomeScene.cpp:56-102` — `GETTING_STARTED_PAGE` selects a family page; nothing selects a single widget.
- `docs/` — `README.md`, `evan.md`, `guillaume.md`, `mais.md` and `mobile/`; none of them creates a widget.
- `README.md:124-142` — the gallery table names the widget, not the builder call.

## Ways to fix

Add the runnable page first, then write the getting-started page against it.

**In the application**

- Add `src/scenes/widgets/CheckboxExamplePage.{hpp,cpp}` (MIT header, Doxygen comments, declared in `src/scenes/widgets/WidgetExamples.hpp`): a `gallery::Page` whose `onEnter()` builds the three states, the error and disabled variants, and the change callback, prints the same `[gallery]` lines, and ends with the back-to-Selection row added by `00-index-and-template.md`.
- Register the scene in `src/Application.hpp` and add the `Checkbox page`
  button to `src/scenes/gallery/SelectionPage.cpp` (include `scenes/widgets/WidgetExamples.hpp`; the
  handler calls `goToScene<widgets::CheckboxExamplePage>()`), so the page is
  reachable by tap on desktop and on the headset.
- Add `scenes/widgets/CheckboxExamplePage.cpp` to the `${APP_NAME}_core` sources in `src/CMakeLists.txt`; the Android build reuses the same list.
- Add the `GETTING_STARTED_WIDGET=checkbox` case to the selector in `src/scenes/widgets/WidgetExamples.cpp`.

**In the documentation**

Create `docs/getting-started/checkbox.md`, linked from `docs/getting-started/README.md` and `docs/README.md`, and follow the shared template. The page should cover:

- What a checkbox is for: an independent choice that can be on, off or mixed.
- The three states (`Unchecked`, `Checked`, `Indeterminate`) and the three variants (`Enabled`, `Disabled`, `Error`).
- `setOnValueChange()`: it receives the new `State`; say that indeterminate is a state, not a third variant.
- The `with...` options: `withState()`, `withVariant()`, `withLabel()`, `withPose()`.
- The in-app page as the example: the code block is the scene's `onEnter()`, and the page lists what to click and what each click prints.
- How to see it: `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=checkbox ./build/bin/getting_started`, or Home -> Widget gallery -> Selection -> Checkbox page; every interaction prints a `[gallery]` line.

The scene reuses builder calls that already exist, so the change adds no library code and no Python binding. The scene and its getting-started page land in the same change.

---
Found while working on etib-corp/getting-started. Reported by an AI agent.
