---
title: "docs: add a getting-started page for the LoadingIndicator, with a runnable example page"
labels: documentation, enhancement
blocked_by: 00-index-and-template.md
estimate: 1 d
---

## Context

`LoadingIndicator` is a looping animation shown while work is in progress. The sample creates one in `src/scenes/gallery/FeedbackPage.cpp:71` and `:73`, and that code is the only description of the API. `docs/` has one page per library and no per-widget page, so a reader who wants to add this widget to a scene has to read the gallery source and the guillaume header to find the builder call.

Today the widget is one row inside `src/scenes/gallery/FeedbackPage.cpp`, among the other widgets of its family, so there is no way to run this example alone. This issue adds a dedicated scene, `src/scenes/widgets/LoadingIndicatorExamplePage.cpp`, that builds the examples this page documents; the page then quotes that scene, so the code on the page is the code the reader can run.

## Proofs

- `etib-corp/guillaume` at `15a2426` (pinned in `cmake/Dependencies.cmake:22`), `headers/guillaume/entities/loading_indicator.hpp:90` — `LoadingIndicator::Builder`; `makeLoadingIndicator()` at line 170.
- `src/scenes/gallery/FeedbackPage.cpp:56-75` — the sample's call:
  ```cpp
  using Loading = entities::LoadingIndicator;
  Loading::Builder builder(registry, *row);
  widgets.push_back(builder.makeLoadingIndicator(
      row, Loading::Variant::Circular));
  widgets.push_back(builder.makeLoadingIndicator(
      row, Loading::Variant::Linear));
  ```
- `src/Application.hpp:44-51` — the scene list; today it holds the eleven family pages only, and a scene that is not listed here exists on no host.
- `src/scenes/HomeScene.cpp:56-102` — `GETTING_STARTED_PAGE` selects a family page; nothing selects a single widget.
- `docs/` — `README.md`, `evan.md`, `guillaume.md`, `mais.md` and `mobile/`; none of them creates a widget.
- `README.md:124-142` — the gallery table names the widget, not the builder call.

## Ways to fix

Add the runnable page first, then write the getting-started page against it.

**In the application**

- Add `src/scenes/widgets/LoadingIndicatorExamplePage.{hpp,cpp}` (MIT header, Doxygen comments, declared in `src/scenes/widgets/WidgetExamples.hpp`): a `gallery::Page` whose `onEnter()` builds linear and circular, with the start and stop controls, prints the same `[gallery]` lines, and ends with the back-to-Feedback row added by `00-index-and-template.md`.
- Register the scene in `src/Application.hpp` and add the `LoadingIndicator page`
  button to `src/scenes/gallery/FeedbackPage.cpp` (include `scenes/widgets/WidgetExamples.hpp`; the
  handler calls `goToScene<widgets::LoadingIndicatorExamplePage>()`), so the page is
  reachable by tap on desktop and on the headset.
- Add `scenes/widgets/LoadingIndicatorExamplePage.cpp` to the `${APP_NAME}_core` sources in `src/CMakeLists.txt`; the Android build reuses the same list.
- Add the `GETTING_STARTED_WIDGET=loading-indicator` case to the selector in `src/scenes/widgets/WidgetExamples.cpp`.

**In the documentation**

Create `docs/getting-started/loading-indicator.md`, linked from `docs/getting-started/README.md` and `docs/README.md`, and follow the shared template. The page should cover:

- What a LoadingIndicator is and the two variants (`Linear`, `Circular`).
- How it differs from an indeterminate `ProgressIndicator`, with a link to that page.
- `setSize()`, `setIndicatorColor()`, `setHidesWhenStopped()`, and the `with...` options `withVariant()`, `withSize()`, `withPose()`.
- The lifecycle: it runs from creation until `stop()`, `start()` brings it back, and the 200 ms fade between the two; `setHidesWhenStopped()` decides whether a stopped indicator stays invisible.
- The in-app page as the example: the code block is the scene's `onEnter()`, and the page lists what to click and what each click prints.
- How to see it: `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=loading-indicator ./build/bin/getting_started`, or Home -> Widget gallery -> Feedback -> LoadingIndicator page; every interaction prints a `[gallery]` line.

The scene reuses builder calls that already exist, so the change adds no library code and no Python binding. The scene and its getting-started page land in the same change.

---
Found while working on etib-corp/getting-started. Reported by an AI agent.
