---
title: "docs: add a getting-started page for the NavigationDrawer, with a runnable example page"
labels: documentation, enhancement
blocked_by: 00-index-and-template.md
estimate: 1.5 d
---

## Context

`NavigationDrawer` is a side sheet of destinations in standard, modal or collapsed form. The sample creates one in `src/scenes/gallery/DrawerPage.cpp:59` (standard) and `:67` (collapsed), and that code is the only description of the API. `docs/` has one page per library and no per-widget page, so a reader who wants to add this widget to a scene has to read the gallery source and the guillaume header to find the builder call.

Today the widget is one row inside `src/scenes/gallery/DrawerPage.cpp`, among the other widgets of its family, so there is no way to run this example alone. This issue adds a dedicated scene, `src/scenes/widgets/NavigationDrawerExamplePage.cpp`, that builds the examples this page documents; the page then quotes that scene, so the code on the page is the code the reader can run.

## Proofs

- `etib-corp/guillaume` at `15a2426` (pinned in `cmake/Dependencies.cmake:22`), `headers/guillaume/entities/navigation_drawer.hpp:105` — `NavigationDrawer::Builder`; `makeNavigationDrawer()` at line 233, `addDestination()`, `addSection()` and `addDivider()`.
- `src/scenes/gallery/DrawerPage.cpp:53-71` — the sample's call:
  ```cpp
  using Drawer = entities::NavigationDrawer;
  Drawer::Builder builder(registry, *row);
  auto drawer = builder.makeNavigationDrawer(
      row, Drawer::Variant::Standard,
      { { "inbox", "Inbox" }, { "send", "Sent" }, { "delete", "Trash" } });
  drawer->setOnIndexChange([](std::size_t index) {
      logger("Drawer: " + std::to_string(index))();
  });
  auto collapsed = builder.makeNavigationDrawer(
      row, Drawer::Variant::Collapsed,
      { { "inbox", "Inbox" }, { "send", "Sent" } });
  ```
- `src/Application.hpp:44-51` — the scene list; today it holds the eleven family pages only, and a scene that is not listed here exists on no host.
- `src/scenes/HomeScene.cpp:56-102` — `GETTING_STARTED_PAGE` selects a family page; nothing selects a single widget.
- `docs/` — `README.md`, `evan.md`, `guillaume.md`, `mais.md` and `mobile/`; none of them creates a widget.
- `README.md:124-142` — the gallery table names the widget, not the builder call.

## Ways to fix

Add the runnable page first, then write the getting-started page against it.

**In the application**

- Add `src/scenes/widgets/NavigationDrawerExamplePage.{hpp,cpp}` (MIT header, Doxygen comments, declared in `src/scenes/widgets/WidgetExamples.hpp`): a `gallery::Page` whose `onEnter()` builds standard, modal and collapsed, with sections and a divider, prints the same `[gallery]` lines, and ends with the back-to-Drawers row added by `00-index-and-template.md`.
- Register the scene in `src/Application.hpp` and add the `NavigationDrawer page`
  button to `src/scenes/gallery/DrawerPage.cpp` (include `scenes/widgets/WidgetExamples.hpp`; the
  handler calls `goToScene<widgets::NavigationDrawerExamplePage>()`), so the page is
  reachable by tap on desktop and on the headset.
- Add `scenes/widgets/NavigationDrawerExamplePage.cpp` to the `${APP_NAME}_core` sources in `src/CMakeLists.txt`; the Android build reuses the same list.
- Add the `GETTING_STARTED_WIDGET=navigation-drawer` case to the selector in `src/scenes/widgets/WidgetExamples.cpp`.

**In the documentation**

Create `docs/getting-started/navigation-drawer.md`, linked from `docs/getting-started/README.md` and `docs/README.md`, and follow the shared template. The page should cover:

- What a drawer is for and the three variants (`Standard`, `Modal`, `Collapsed`), and when each is appropriate.
- The `(glyph, label)` destination pairs of `makeNavigationDrawer()`, and the builder form with `addDestination()`, `addSection()` and `addDivider()`.
- That a modal drawer builds its own backdrop, so the page must not tell the reader to create one.
- `EntryKind` (`Destination`, `Section`, `Divider`), trailing text on a destination, `setOnIndexChange()`.
- That destinations are internal to the drawer: do not create `NavigationDrawerDestination` entities by hand.
- The in-app page as the example: the code block is the scene's `onEnter()`, and the page lists what to click and what each click prints.
- How to see it: `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=navigation-drawer ./build/bin/getting_started`, or Home -> Widget gallery -> Drawers -> NavigationDrawer page; every interaction prints a `[gallery]` line.

The scene reuses builder calls that already exist, so the change adds no library code and no Python binding. The scene and its getting-started page land in the same change.

---
Found while working on etib-corp/getting-started. Reported by an AI agent.
