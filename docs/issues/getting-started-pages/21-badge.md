---
title: "docs: add a getting-started page for the Badge, with a runnable example page"
labels: documentation, enhancement
blocked_by: 00-index-and-template.md
estimate: 1 d
---

## Context

`Badge` is a small pill or dot showing a count or a short status. The sample creates one in `src/scenes/gallery/ListsPage.cpp:64` (dot), `:66` (small) and `:68` (large), and that code is the only description of the API. `docs/` has one page per library and no per-widget page, so a reader who wants to add this widget to a scene has to read the gallery source and the guillaume header to find the builder call.

Today the widget is one row inside `src/scenes/gallery/ListsPage.cpp`, among the other widgets of its family, so there is no way to run this example alone. This issue adds a dedicated scene, `src/scenes/widgets/BadgeExamplePage.cpp`, that builds the examples this page documents; the page then quotes that scene, so the code on the page is the code the reader can run.

## Proofs

- `etib-corp/guillaume` at `15a2426` (pinned in `cmake/Dependencies.cmake:22`), `headers/guillaume/entities/badge.hpp:84` — `Badge::Builder`; `makeBadge()` at line 162.
- `src/scenes/gallery/ListsPage.cpp:63-69` — the sample's call:
  ```cpp
  using Badge = entities::Badge;
  Badge::Builder builder(registry, *row);
  widgets.push_back(builder.makeBadge(row, "", Badge::Variant::Dot));
  widgets.push_back(builder.makeBadge(row, "3", Badge::Variant::Small));
  widgets.push_back(builder.makeBadge(row, "999+", Badge::Variant::Large));
  ```
- `src/scenes/gallery/NavigationPage.cpp:79` — `NavigationBar::setBadge()` shows a badge on a destination.
- `src/Application.hpp:44-51` — the scene list; today it holds the eleven family pages only, and a scene that is not listed here exists on no host.
- `src/scenes/HomeScene.cpp:56-102` — `GETTING_STARTED_PAGE` selects a family page; nothing selects a single widget.
- `docs/` — `README.md`, `evan.md`, `guillaume.md`, `mais.md` and `mobile/`; none of them creates a widget.
- `README.md:124-142` — the gallery table names the widget, not the builder call.

## Ways to fix

Add the runnable page first, then write the getting-started page against it.

**In the application**

- Add `src/scenes/widgets/BadgeExamplePage.{hpp,cpp}` (MIT header, Doxygen comments, declared in `src/scenes/widgets/WidgetExamples.hpp`): a `gallery::Page` whose `onEnter()` builds dot, small and large, with the label rules, prints the same `[gallery]` lines, and ends with the back-to-Lists row added by `00-index-and-template.md`.
- Register the scene in `src/Application.hpp` and add the `Badge page`
  button to `src/scenes/gallery/ListsPage.cpp` (include `scenes/widgets/WidgetExamples.hpp`; the
  handler calls `goToScene<widgets::BadgeExamplePage>()`), so the page is
  reachable by tap on desktop and on the headset.
- Add `scenes/widgets/BadgeExamplePage.cpp` to the `${APP_NAME}_core` sources in `src/CMakeLists.txt`; the Android build reuses the same list.
- Add the `GETTING_STARTED_WIDGET=badge` case to the selector in `src/scenes/widgets/WidgetExamples.cpp`.

**In the documentation**

Create `docs/getting-started/badge.md`, linked from `docs/getting-started/README.md` and `docs/README.md`, and follow the shared template. The page should cover:

- What a Badge is for: a count or a status attached to another control, and the three variants (`Dot`, `Small`, `Large`).
- The label rule: a `Dot` badge has no label; the other two show it.
- `setLabel()`, `setVariant()`, `setSize()`, `setColor()`, `setContainerColor()`, `setContentColor()`, `setVisible()`, `setBorderRadius()`.
- Where badges come from in the sample: standalone in the lists page, and through `NavigationBar::setBadge()` on a destination.
- The in-app page as the example: the code block is the scene's `onEnter()`, and the page lists what to click and what each click prints.
- How to see it: `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=badge ./build/bin/getting_started`, or Home -> Widget gallery -> Lists -> Badge page; every interaction prints a `[gallery]` line.

The scene reuses builder calls that already exist, so the change adds no library code and no Python binding. The scene and its getting-started page land in the same change.

---
Found while working on etib-corp/getting-started. Reported by an AI agent.
