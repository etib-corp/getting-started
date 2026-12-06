---
title: "docs: add a getting-started page for the RadioButton, with a runnable example page"
labels: documentation, enhancement
blocked_by: 00-index-and-template.md
estimate: 1 d
---

## Context

`RadioButton` is one option of a mutually exclusive set, with a label. The sample creates one in `src/scenes/gallery/SelectionPage.cpp:95` and `:100`, and that code is the only description of the API. `docs/` has one page per library and no per-widget page, so a reader who wants to add this widget to a scene has to read the gallery source and the guillaume header to find the builder call.

Today the widget is one row inside `src/scenes/gallery/SelectionPage.cpp`, among the other widgets of its family, so there is no way to run this example alone. This issue adds a dedicated scene, `src/scenes/widgets/RadioButtonExamplePage.cpp`, that builds the examples this page documents; the page then quotes that scene, so the code on the page is the code the reader can run.

## Proofs

- `etib-corp/guillaume` at `15a2426` (pinned in `cmake/Dependencies.cmake:22`), `headers/guillaume/entities/radio_button.hpp:84` — `RadioButton::Builder`; `makeRadioButton()` at line 173.
- `src/scenes/gallery/SelectionPage.cpp:90-103` — the sample's call:
  ```cpp
  using Radio = entities::RadioButton;
  Radio::Builder builder(registry, *row);
  auto enabled = builder.makeRadioButton(row, Radio::Variant::Enabled,
                                         "Enabled");
  enabled->setOnPress(logger("Radio pressed"));
  widgets.push_back(
      builder.makeRadioButton(row, Radio::Variant::Error, "Error"));
  ```
- `src/Application.hpp:44-51` — the scene list; today it holds the eleven family pages only, and a scene that is not listed here exists on no host.
- `src/scenes/HomeScene.cpp:56-102` — `GETTING_STARTED_PAGE` selects a family page; nothing selects a single widget.
- `docs/` — `README.md`, `evan.md`, `guillaume.md`, `mais.md` and `mobile/`; none of them creates a widget.
- `README.md:124-142` — the gallery table names the widget, not the builder call.

## Ways to fix

Add the runnable page first, then write the getting-started page against it.

**In the application**

- Add `src/scenes/widgets/RadioButtonExamplePage.{hpp,cpp}` (MIT header, Doxygen comments, declared in `src/scenes/widgets/WidgetExamples.hpp`): a `gallery::Page` whose `onEnter()` builds the three variants and the press callback, prints the same `[gallery]` lines, and ends with the back-to-Selection row added by `00-index-and-template.md`.
- Register the scene in `src/Application.hpp` and add the `RadioButton page`
  button to `src/scenes/gallery/SelectionPage.cpp` (include `scenes/widgets/WidgetExamples.hpp`; the
  handler calls `goToScene<widgets::RadioButtonExamplePage>()`), so the page is
  reachable by tap on desktop and on the headset.
- Add `scenes/widgets/RadioButtonExamplePage.cpp` to the `${APP_NAME}_core` sources in `src/CMakeLists.txt`; the Android build reuses the same list.
- Add the `GETTING_STARTED_WIDGET=radio-button` case to the selector in `src/scenes/widgets/WidgetExamples.cpp`.

**In the documentation**

Create `docs/getting-started/radio-button.md`, linked from `docs/getting-started/README.md` and `docs/README.md`, and follow the shared template. The page should cover:

- What a radio button is for, and the rule that a single radio does not keep a group selection.
- The three variants (`Enabled`, `Disabled`, `Error`) and `setOnPress()`.
- Why the page should send the reader to `RadioGroup` when the options share one value, with a link to that page.
- The `with...` options: `withVariant()`, `withLabel()`, `withPose()`.
- The in-app page as the example: the code block is the scene's `onEnter()`, and the page lists what to click and what each click prints.
- How to see it: `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=radio-button ./build/bin/getting_started`, or Home -> Widget gallery -> Selection -> RadioButton page; every interaction prints a `[gallery]` line.

The scene reuses builder calls that already exist, so the change adds no library code and no Python binding. The scene and its getting-started page land in the same change.

---
Found while working on etib-corp/getting-started. Reported by an AI agent.
