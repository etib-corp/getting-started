---
title: "docs: add a getting-started page for the View, with a runnable example page"
labels: documentation, enhancement
blocked_by: 00-index-and-template.md
estimate: 1.5 d
---

## Context

`View` is a rectangle that lays its children in a row or a column, filled or transparent; the start-up scene and every gallery page are built from it. The sample creates one in `src/scenes/gallery/Page.cpp:66` (the page root) and `:85` (a row), and that code is the only description of the API. `docs/` has one page per library and no per-widget page, so a reader who wants to add this widget to a scene has to read the gallery source and the guillaume header to find the builder call.

Today the View appears only as the container the pages are built in: every gallery page creates one, and none of them isolates the layout options. This issue adds a dedicated scene, `src/scenes/widgets/ViewExamplePage.cpp`, that builds the examples this page documents; the page then quotes that scene, so the code on the page is the code the reader can run.

## Proofs

- `etib-corp/guillaume` at `15a2426` (pinned in `cmake/Dependencies.cmake:22`), `headers/guillaume/entities/view.hpp:98` — `View::Builder`; `makeDefaultView()` at line 272 and `makeColorView()` at line 289.
- `src/scenes/gallery/Page.cpp:66-90` — the sample's call:
  ```cpp
  entities::View::Builder pageBuilder(getComponentRegistry(),
                                      getEntityRegistry());
  _page = pageBuilder.makeColorView(
      nullptr, PoseF(), color(SchemeColorRole::Surface), {});
  _page->setAxis(entities::View::Axis::Vertical)
      .setCrossAxisAlignment(entities::View::CrossAxisAlignment::Start)
      .setSpacing(20.0f)
      .setPadding(32.0f)
      .setBorderRadius(28.0f);

  entities::View::Builder rowBuilder(getComponentRegistry(), *_page);
  auto row = rowBuilder.makeDefaultView(_page, PoseF(), {});
  row->setAxis(entities::View::Axis::Horizontal)
      .setSpacing(16.0f);
  ```
- `src/scenes/HomeScene.cpp:113-121` — the start-up scene builds the same column, so the page covers both places.
- `src/Application.hpp:44-51` — the scene list; today it holds the eleven family pages only, and a scene that is not listed here exists on no host.
- `src/scenes/HomeScene.cpp:56-102` — `GETTING_STARTED_PAGE` selects a family page; nothing selects a single widget.
- `docs/` — `README.md`, `evan.md`, `guillaume.md`, `mais.md` and `mobile/`; none of them creates a widget.
- `README.md:124-142` — the gallery table names the widget, not the builder call.

## Ways to fix

Add the runnable page first, then write the getting-started page against it.

**In the application**

- Add `src/scenes/widgets/ViewExamplePage.{hpp,cpp}` (MIT header, Doxygen comments, declared in `src/scenes/widgets/WidgetExamples.hpp`): a `gallery::Page` whose `onEnter()` builds the column and row examples, with axis, spacing, padding, border radius and a fixed size, prints the same `[gallery]` lines, and ends with the back-to-Containers row added by `00-index-and-template.md`.
- Register the scene in `src/Application.hpp` and add the `View page`
  button to `src/scenes/gallery/ContainersPage.cpp` (include `scenes/widgets/WidgetExamples.hpp`; the
  handler calls `goToScene<widgets::ViewExamplePage>()`), so the page is
  reachable by tap on desktop and on the headset.
- Add `scenes/widgets/ViewExamplePage.cpp` to the `${APP_NAME}_core` sources in `src/CMakeLists.txt`; the Android build reuses the same list.
- Add the `GETTING_STARTED_WIDGET=view` case to the selector in `src/scenes/widgets/WidgetExamples.cpp`.

**In the documentation**

Create `docs/getting-started/view.md`, linked from `docs/getting-started/README.md` and `docs/README.md`, and follow the shared template. The page should cover:

- What a View is: a rectangle that lays its children out, colored or transparent, and the container every other widget is placed in.
- The two factories: `makeDefaultView(parent, pose, children)` for a transparent container and `makeColorView(parent, pose, color, children)` for a filled one.
- The layout methods: `setAxis()`, `setMainAxisAlignment()`, `setCrossAxisAlignment()`, `setSpacing()`, `setPadding()`, `setBorderRadius()`, `setColor()`, `setFixedWidth()`, `setFixedHeight()`.
- Ownership: a row is a View owned by the page View; each widget's builder takes the owning View as its registry.
- Root versus child: a root View passes `nullptr` as parent and is placed in front of the camera when the scene is entered; a child passes its parent.
- When to use a `Surface` instead (elevation and shadow), with a link to that page.
- The in-app page as the example: the code block is the scene's `onEnter()`, and the page lists what to click and what each click prints.
- How to see it: `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=view ./build/bin/getting_started`, or Home -> Widget gallery -> Containers -> View page; every interaction prints a `[gallery]` line.

The scene reuses builder calls that already exist, so the change adds no library code and no Python binding. The scene and its getting-started page land in the same change.

---
Found while working on etib-corp/getting-started. Reported by an AI agent.
