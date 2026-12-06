---
title: "docs: add a getting-started page for the Surface, with a runnable example page"
labels: documentation, enhancement
blocked_by: 00-index-and-template.md
estimate: 1.5 d
---

## Context

`Surface` is a panel whose fill gets lighter or darker with its elevation and which can cast a shadow. The sample creates one in `src/scenes/gallery/ContainersPage.cpp:64` (four elevation levels) and `:70` (flat), and that code is the only description of the API. `docs/` has one page per library and no per-widget page, so a reader who wants to add this widget to a scene has to read the gallery source and the guillaume header to find the builder call.

Today the widget is one row inside `src/scenes/gallery/ContainersPage.cpp`, among the other widgets of its family, so there is no way to run this example alone. This issue adds a dedicated scene, `src/scenes/widgets/SurfaceExamplePage.cpp`, that builds the examples this page documents; the page then quotes that scene, so the code on the page is the code the reader can run.

## Proofs

- `etib-corp/guillaume` at `15a2426` (pinned in `cmake/Dependencies.cmake:22`), `headers/guillaume/entities/surface.hpp:387` — `Surface::Builder`; `makeSurface()` at line 498 and `withElevation()`/`withMode()`/`withShape()`.
- `src/scenes/gallery/ContainersPage.cpp:52-76` — the sample's call:
  ```cpp
  using Surface = entities::Surface;
  Surface::Builder builder(registry, *row);
  auto surface = builder.withShape(theme::ShapeRole::Medium)
                     .makeSurface(row, theme::ElevationLevel::Level3);
  surface->setSurfaceConfig(surface->getSurfaceConfig()
                                .setFixedWidth(72.0f)
                                .setFixedHeight(48.0f));
  auto flat = builder.makeSurface(row, theme::ElevationLevel::Level3,
                                  Surface::Mode::Flat);
  ```
- `src/scenes/gallery/ThemePage.cpp:131` — a Surface is also the panel the theme page restyles, so link it as the second example.
- `src/Application.hpp:44-51` — the scene list; today it holds the eleven family pages only, and a scene that is not listed here exists on no host.
- `src/scenes/HomeScene.cpp:56-102` — `GETTING_STARTED_PAGE` selects a family page; nothing selects a single widget.
- `docs/` — `README.md`, `evan.md`, `guillaume.md`, `mais.md` and `mobile/`; none of them creates a widget.
- `README.md:124-142` — the gallery table names the widget, not the builder call.

## Ways to fix

Add the runnable page first, then write the getting-started page against it.

**In the application**

- Add `src/scenes/widgets/SurfaceExamplePage.{hpp,cpp}` (MIT header, Doxygen comments, declared in `src/scenes/widgets/WidgetExamples.hpp`): a `gallery::Page` whose `onEnter()` builds the elevation levels and the flat and elevated modes, prints the same `[gallery]` lines, and ends with the back-to-Containers row added by `00-index-and-template.md`.
- Register the scene in `src/Application.hpp` and add the `Surface page`
  button to `src/scenes/gallery/ContainersPage.cpp` (include `scenes/widgets/WidgetExamples.hpp`; the
  handler calls `goToScene<widgets::SurfaceExamplePage>()`), so the page is
  reachable by tap on desktop and on the headset.
- Add `scenes/widgets/SurfaceExamplePage.cpp` to the `${APP_NAME}_core` sources in `src/CMakeLists.txt`; the Android build reuses the same list.
- Add the `GETTING_STARTED_WIDGET=surface` case to the selector in `src/scenes/widgets/WidgetExamples.cpp`.

**In the documentation**

Create `docs/getting-started/surface.md`, linked from `docs/getting-started/README.md` and `docs/README.md`, and follow the shared template. The page should cover:

- What a Surface is for: grouping widgets on a visible panel, with an elevation level and an optional shadow.
- The elevation levels (`theme::ElevationLevel::Level0` to `Level5`) and `Mode::Flat` versus `Mode::Elevated`.
- `withElevation()`, `withMode()`, `withShape()`, `withConfig()`, plus the inherited layout methods (`setAxis()`, `setSpacing()`, `setPadding()`, `setFixedWidth()`).
- The rule worth stating: `setColor()` does not last, because the system recomputes the fill from the elevation every frame.
- When to use a colored `View` instead of a Surface, with a link to the View page.
- The in-app page as the example: the code block is the scene's `onEnter()`, and the page lists what to click and what each click prints.
- How to see it: `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=surface ./build/bin/getting_started`, or Home -> Widget gallery -> Containers -> Surface page; every interaction prints a `[gallery]` line.

The scene reuses builder calls that already exist, so the change adds no library code and no Python binding. The scene and its getting-started page land in the same change.

---
Found while working on etib-corp/getting-started. Reported by an AI agent.
