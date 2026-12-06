---
title: "docs: add a getting-started page for the SegmentedButton, with a runnable example page"
labels: documentation, enhancement
blocked_by: 00-index-and-template.md
estimate: 1 d
---

## Context

`SegmentedButton` is a row of joined toggle buttons with single or multi selection. The sample creates one in `src/scenes/gallery/ButtonsPage.cpp:166` (single) and `:171` (multi), and that code is the only description of the API. `docs/` has one page per library and no per-widget page, so a reader who wants to add this widget to a scene has to read the gallery source and the guillaume header to find the builder call.

Today the widget is one row inside `src/scenes/gallery/ButtonsPage.cpp`, among the other widgets of its family, so there is no way to run this example alone. This issue adds a dedicated scene, `src/scenes/widgets/SegmentedButtonExamplePage.cpp`, that builds the examples this page documents; the page then quotes that scene, so the code on the page is the code the reader can run.

## Proofs

- `etib-corp/guillaume` at `15a2426` (pinned in `cmake/Dependencies.cmake:22`), `headers/guillaume/entities/segmented_button.hpp:85` — `SegmentedButton::Builder`; `makeSegmentedButton()` at line 215.
- `src/scenes/gallery/ButtonsPage.cpp:161-178` — the sample's call:
  ```cpp
  using Segmented = entities::SegmentedButton;
  Segmented::Builder builder(registry, *row);
  auto single = builder.makeSegmentedButton(
      row, { "Day", "Week", "Month" },
      Segmented::SelectionMode::Single, [](std::size_t index) {
          logger("Segment selected: " + std::to_string(index))();
      });
  auto multi = builder.makeSegmentedButton(
      row, { "Bold", "Italic", "Underline" },
      Segmented::SelectionMode::Multi, [](std::size_t index) {
          logger("Segment toggled: " + std::to_string(index))();
      });
  multi->setSegmentDisabled(2, true);
  ```
- `src/Application.hpp:44-51` — the scene list; today it holds the eleven family pages only, and a scene that is not listed here exists on no host.
- `src/scenes/HomeScene.cpp:56-102` — `GETTING_STARTED_PAGE` selects a family page; nothing selects a single widget.
- `docs/` — `README.md`, `evan.md`, `guillaume.md`, `mais.md` and `mobile/`; none of them creates a widget.
- `README.md:124-142` — the gallery table names the widget, not the builder call.

## Ways to fix

Add the runnable page first, then write the getting-started page against it.

**In the application**

- Add `src/scenes/widgets/SegmentedButtonExamplePage.{hpp,cpp}` (MIT header, Doxygen comments, declared in `src/scenes/widgets/WidgetExamples.hpp`): a `gallery::Page` whose `onEnter()` builds single and multiple selection, with a disabled segment, prints the same `[gallery]` lines, and ends with the back-to-Buttons row added by `00-index-and-template.md`.
- Register the scene in `src/Application.hpp` and add the `SegmentedButton page`
  button to `src/scenes/gallery/ButtonsPage.cpp` (include `scenes/widgets/WidgetExamples.hpp`; the
  handler calls `goToScene<widgets::SegmentedButtonExamplePage>()`), so the page is
  reachable by tap on desktop and on the headset.
- Add `scenes/widgets/SegmentedButtonExamplePage.cpp` to the `${APP_NAME}_core` sources in `src/CMakeLists.txt`; the Android build reuses the same list.
- Add the `GETTING_STARTED_WIDGET=segmented-button` case to the selector in `src/scenes/widgets/WidgetExamples.cpp`.

**In the documentation**

Create `docs/getting-started/segmented-button.md`, linked from `docs/getting-started/README.md` and `docs/README.md`, and follow the shared template. The page should cover:

- What a segmented button is for: a small set of mutually exclusive or independent options, not navigation.
- `SelectionMode::Single` versus `SelectionMode::Multi` and what the `onChange` index means in each.
- The `with...` options: `withLabels()`, `withSegments()`, `withSelectionMode()`, `withOnChange()`.
- `setSegmentDisabled()` and the minimum segment width constant (`MinSegmentWidth`, 76 dp).
- The in-app page as the example: the code block is the scene's `onEnter()`, and the page lists what to click and what each click prints.
- How to see it: `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=segmented-button ./build/bin/getting_started`, or Home -> Widget gallery -> Buttons -> SegmentedButton page; every interaction prints a `[gallery]` line.

The scene reuses builder calls that already exist, so the change adds no library code and no Python binding. The scene and its getting-started page land in the same change.

---
Found while working on etib-corp/getting-started. Reported by an AI agent.
