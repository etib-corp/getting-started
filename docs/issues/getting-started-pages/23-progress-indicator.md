---
title: "docs: add a getting-started page for the ProgressIndicator, with a runnable example page"
labels: documentation, enhancement
blocked_by: 00-index-and-template.md
estimate: 1 d
---

## Context

`ProgressIndicator` is a bar or a ring that shows how far a task has got, determinate or not. The sample creates one in `src/scenes/gallery/FeedbackPage.cpp:63-69` (the four variants), and that code is the only description of the API. `docs/` has one page per library and no per-widget page, so a reader who wants to add this widget to a scene has to read the gallery source and the guillaume header to find the builder call.

Today the widget is one row inside `src/scenes/gallery/FeedbackPage.cpp`, among the other widgets of its family, so there is no way to run this example alone. This issue adds a dedicated scene, `src/scenes/widgets/ProgressIndicatorExamplePage.cpp`, that builds the examples this page documents; the page then quotes that scene, so the code on the page is the code the reader can run.

## Proofs

- `etib-corp/guillaume` at `15a2426` (pinned in `cmake/Dependencies.cmake:22`), `headers/guillaume/entities/progress_indicator.hpp:104` — `ProgressIndicator::Builder`; `makeProgressIndicator()` at line 205.
- `src/scenes/gallery/FeedbackPage.cpp:56-70` — the sample's call:
  ```cpp
  using Progress = entities::ProgressIndicator;
  Progress::Builder builder(registry, *row);
  widgets.push_back(builder.makeProgressIndicator(
      row, Progress::Variant::LinearDeterminate, 0.6f));
  widgets.push_back(builder.makeProgressIndicator(
      row, Progress::Variant::CircularIndeterminate, 0.0f));
  ```
- `src/Application.hpp:44-51` — the scene list; today it holds the eleven family pages only, and a scene that is not listed here exists on no host.
- `src/scenes/HomeScene.cpp:56-102` — `GETTING_STARTED_PAGE` selects a family page; nothing selects a single widget.
- `docs/` — `README.md`, `evan.md`, `guillaume.md`, `mais.md` and `mobile/`; none of them creates a widget.
- `README.md:124-142` — the gallery table names the widget, not the builder call.

## Ways to fix

Add the runnable page first, then write the getting-started page against it.

**In the application**

- Add `src/scenes/widgets/ProgressIndicatorExamplePage.{hpp,cpp}` (MIT header, Doxygen comments, declared in `src/scenes/widgets/WidgetExamples.hpp`): a `gallery::Page` whose `onEnter()` builds the four variants and a value changed at run time, prints the same `[gallery]` lines, and ends with the back-to-Feedback row added by `00-index-and-template.md`.
- Register the scene in `src/Application.hpp` and add the `ProgressIndicator page`
  button to `src/scenes/gallery/FeedbackPage.cpp` (include `scenes/widgets/WidgetExamples.hpp`; the
  handler calls `goToScene<widgets::ProgressIndicatorExamplePage>()`), so the page is
  reachable by tap on desktop and on the headset.
- Add `scenes/widgets/ProgressIndicatorExamplePage.cpp` to the `${APP_NAME}_core` sources in `src/CMakeLists.txt`; the Android build reuses the same list.
- Add the `GETTING_STARTED_WIDGET=progress-indicator` case to the selector in `src/scenes/widgets/WidgetExamples.cpp`.

**In the documentation**

Create `docs/getting-started/progress-indicator.md`, linked from `docs/getting-started/README.md` and `docs/README.md`, and follow the shared template. The page should cover:

- The four variants (`LinearDeterminate`, `LinearIndeterminate`, `CircularDeterminate`, `CircularIndeterminate`).
- The `value` in `[0, 1]` for the determinate variants, and that the indeterminate ones ignore it.
- `setValue()` to update a running task, `withWidth()`, `withSize()`, `setIndicatorColor()`, `setVisible()`.
- When to use this and when a `LoadingIndicator` is the better fit, with a link to that page.
- The in-app page as the example: the code block is the scene's `onEnter()`, and the page lists what to click and what each click prints.
- How to see it: `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=progress-indicator ./build/bin/getting_started`, or Home -> Widget gallery -> Feedback -> ProgressIndicator page; every interaction prints a `[gallery]` line.

The scene reuses builder calls that already exist, so the change adds no library code and no Python binding. The scene and its getting-started page land in the same change.

---
Found while working on etib-corp/getting-started. Reported by an AI agent.
