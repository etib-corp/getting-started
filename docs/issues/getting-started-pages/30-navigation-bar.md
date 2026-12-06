---
title: "docs: add a getting-started page for the NavigationBar, with a runnable example page"
labels: documentation, enhancement
blocked_by: 00-index-and-template.md
estimate: 1.5 d
---

## Context

`NavigationBar` is a bottom bar of destinations, each with an icon, a label and an optional badge. The sample creates one in `src/scenes/gallery/NavigationPage.cpp:74-79`, and that code is the only description of the API. `docs/` has one page per library and no per-widget page, so a reader who wants to add this widget to a scene has to read the gallery source and the guillaume header to find the builder call.

Today the widget is one row inside `src/scenes/gallery/NavigationPage.cpp`, among the other widgets of its family, so there is no way to run this example alone. This issue adds a dedicated scene, `src/scenes/widgets/NavigationBarExamplePage.cpp`, that builds the examples this page documents; the page then quotes that scene, so the code on the page is the code the reader can run.

## Proofs

- `etib-corp/guillaume` at `15a2426` (pinned in `cmake/Dependencies.cmake:22`), `headers/guillaume/entities/navigation_bar.hpp:94` — `NavigationBar::Builder`; `makeNavigationBar()` at line 204, `addDestination()` and `setBadge()`.
- `src/scenes/gallery/NavigationPage.cpp:71-83` — the sample's call:
  ```cpp
  using Bar = entities::NavigationBar;
  Bar::Builder builder(registry, *row);
  auto bar = builder.makeNavigationBar(
      row, Bar::Variant::WithLabels,
      { { "home", "Home" }, { "explore", "Explore" },
        { "person", "Profile" } });
  bar->setOnIndexChange([](std::size_t index) {
      logger("Navigation bar: " + std::to_string(index))();
  });
  bar->setBadge(1, "3");
  ```
- `src/Application.hpp:44-51` — the scene list; today it holds the eleven family pages only, and a scene that is not listed here exists on no host.
- `src/scenes/HomeScene.cpp:56-102` — `GETTING_STARTED_PAGE` selects a family page; nothing selects a single widget.
- `docs/` — `README.md`, `evan.md`, `guillaume.md`, `mais.md` and `mobile/`; none of them creates a widget.
- `README.md:124-142` — the gallery table names the widget, not the builder call.

## Ways to fix

Add the runnable page first, then write the getting-started page against it.

**In the application**

- Add `src/scenes/widgets/NavigationBarExamplePage.{hpp,cpp}` (MIT header, Doxygen comments, declared in `src/scenes/widgets/WidgetExamples.hpp`): a `gallery::Page` whose `onEnter()` builds the two variants, a badge and the index callback, prints the same `[gallery]` lines, and ends with the back-to-Navigation row added by `00-index-and-template.md`.
- Register the scene in `src/Application.hpp` and add the `NavigationBar page`
  button to `src/scenes/gallery/NavigationPage.cpp` (include `scenes/widgets/WidgetExamples.hpp`; the
  handler calls `goToScene<widgets::NavigationBarExamplePage>()`), so the page is
  reachable by tap on desktop and on the headset.
- Add `scenes/widgets/NavigationBarExamplePage.cpp` to the `${APP_NAME}_core` sources in `src/CMakeLists.txt`; the Android build reuses the same list.
- Add the `GETTING_STARTED_WIDGET=navigation-bar` case to the selector in `src/scenes/widgets/WidgetExamples.cpp`.

**In the documentation**

Create `docs/getting-started/navigation-bar.md`, linked from `docs/getting-started/README.md` and `docs/README.md`, and follow the shared template. The page should cover:

- What a NavigationBar is for: three to five top-level destinations, not a general toolbar.
- The two variants (`WithLabels`, `WithoutLabels`) and the `(glyph, label)` destination pairs.
- `setOnIndexChange()` (and `setOnTabPress()`), `setBadge(index, text)`, `addDestination()`.
- That the bar owns its destinations: the page should not tell the reader to create `NavigationBarDestination` entities by hand.
- The difference from an `AppBar` and from a `NavigationDrawer`, with links to both pages.
- The in-app page as the example: the code block is the scene's `onEnter()`, and the page lists what to click and what each click prints.
- How to see it: `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=navigation-bar ./build/bin/getting_started`, or Home -> Widget gallery -> Navigation -> NavigationBar page; every interaction prints a `[gallery]` line.

The scene reuses builder calls that already exist, so the change adds no library code and no Python binding. The scene and its getting-started page land in the same change.

---
Found while working on etib-corp/getting-started. Reported by an AI agent.
