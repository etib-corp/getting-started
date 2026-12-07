---
title: "docs: add a getting-started page for the Search, with a runnable example page"
labels: documentation, enhancement
blocked_by: 00-index-and-template.md
estimate: 1 d
---

## Context

`Search` is a search field with a leading icon and an editable query. The sample creates one in `src/scenes/gallery/TextPage.cpp:124`, and that code is the only description of the API. `docs/` has one page per library and no per-widget page, so a reader who wants to add this widget to a scene has to read the gallery source and the guillaume header to find the builder call.

Today the widget is one row inside `src/scenes/gallery/TextPage.cpp`, among the other widgets of its family, so there is no way to run this example alone. This issue adds a dedicated scene, `src/scenes/widgets/SearchExamplePage.cpp`, that builds the examples this page documents; the page then quotes that scene, so the code on the page is the code the reader can run.

## Proofs

- `etib-corp/guillaume` at `15a2426` (pinned in `cmake/Dependencies.cmake:22`), `headers/guillaume/entities/search.hpp:98` — `Search::Builder`; `makeSearch()` at line 190.
- `src/scenes/gallery/TextPage.cpp:121-127` — the sample's call:
  ```cpp
  entities::Search::Builder builder(registry, *row);
  auto search = builder.makeSearch(
      row, entities::Search::Variant::SearchBar, "Search the gallery");
  search->setOnIconPress(logger("Search icon pressed"));
  ```
- `src/Application.hpp:44-51` — the scene list; today it holds the eleven family pages only, and a scene that is not listed here exists on no host.
- `src/scenes/HomeScene.cpp:56-102` — `GETTING_STARTED_PAGE` selects a family page; nothing selects a single widget.
- `docs/` — `README.md`, `evan.md`, `guillaume.md`, `mais.md` and `mobile/`; none of them creates a widget.
- `README.md:124-142` — the gallery table names the widget, not the builder call.

## Ways to fix

Add the runnable page first, then write the getting-started page against it.

**In the application**

- Add `src/scenes/widgets/SearchExamplePage.{hpp,cpp}` (MIT header, Doxygen comments, declared in `src/scenes/widgets/WidgetExamples.hpp`): a `gallery::Page` whose `onEnter()` builds the two variants and the icon and clear callbacks, prints the same `[gallery]` lines, and ends with the back-to-Text row added by `00-index-and-template.md`.
- Register the scene in `src/Application.hpp` and add the `Search page`
  button to `src/scenes/gallery/TextPage.cpp` (include `scenes/widgets/WidgetExamples.hpp`; the
  handler calls `goToScene<widgets::SearchExamplePage>()`), so the page is
  reachable by tap on desktop and on the headset.
- Add `scenes/widgets/SearchExamplePage.cpp` to the `${APP_NAME}_core` sources in `src/CMakeLists.txt`; the Android build reuses the same list.
- Add the `GETTING_STARTED_WIDGET=search` case to the selector in `src/scenes/widgets/WidgetExamples.cpp`.

**In the documentation**

Create `docs/getting-started/search.md`, linked from `docs/getting-started/README.md` and `docs/README.md`, and follow the shared template. The page should cover:

- What a Search is: a text field with a leading icon, a clear affordance and the search-specific layout.
- The variants: `SearchBar` (pill, 56 dp) and `FullScreen` (square, 72 dp with a divider); `View` is another name for `FullScreen`.
- `setOnIconPress()`, `setOnClearIconPress()`, `setPlaceholder()`, `setText()`, `setTrailingIcon()`, `setLoading()`.
- The difference from a `TextField` and when to choose one over the other.
- The `with...` options: `withVariant()`, `withPlaceholder()`, `withText()`, `withPose()`.
- The in-app page as the example: the code block is the scene's `onEnter()`, and the page lists what to click and what each click prints.
- How to see it: `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=search ./build/bin/getting_started`, or Home -> Widget gallery -> Text -> Search page; every interaction prints a `[gallery]` line.

The scene reuses builder calls that already exist, so the change adds no library code and no Python binding. The scene and its getting-started page land in the same change.

---
Found while working on etib-corp/getting-started. Reported by an AI agent.
