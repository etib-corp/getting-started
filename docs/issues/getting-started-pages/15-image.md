---
title: "docs: add a getting-started page for the Image, with a runnable example page"
labels: documentation, enhancement
blocked_by: 00-index-and-template.md
estimate: 1 d
---

## Context

`Image` is a picture loaded from a texture file and stretched over its bounds. The sample creates one in `src/scenes/gallery/TextPage.cpp:89-91`, and that code is the only description of the API. `docs/` has one page per library and no per-widget page, so a reader who wants to add this widget to a scene has to read the gallery source and the guillaume header to find the builder call.

Today the widget is one row inside `src/scenes/gallery/TextPage.cpp`, among the other widgets of its family, so there is no way to run this example alone. This issue adds a dedicated scene, `src/scenes/widgets/ImageExamplePage.cpp`, that builds the examples this page documents; the page then quotes that scene, so the code on the page is the code the reader can run.

## Proofs

- `etib-corp/guillaume` at `15a2426` (pinned in `cmake/Dependencies.cmake:22`), `headers/guillaume/entities/image.hpp:74` — `Image::Builder`; `makeImage()` at line 161.
- `src/scenes/gallery/TextPage.cpp:86-92` — the sample's call:
  ```cpp
  entities::Image::Builder imageBuilder(registry, *row);
  auto image = imageBuilder.makeImage(row, "textures/default_texture.png");
  image->setSize(64.0f, 64.0f);
  ```
- `src/Application.hpp:44-51` — the scene list; today it holds the eleven family pages only, and a scene that is not listed here exists on no host.
- `src/scenes/HomeScene.cpp:56-102` — `GETTING_STARTED_PAGE` selects a family page; nothing selects a single widget.
- `docs/` — `README.md`, `evan.md`, `guillaume.md`, `mais.md` and `mobile/`; none of them creates a widget.
- `README.md:124-142` — the gallery table names the widget, not the builder call.

## Ways to fix

Add the runnable page first, then write the getting-started page against it.

**In the application**

- Add `src/scenes/widgets/ImageExamplePage.{hpp,cpp}` (MIT header, Doxygen comments, declared in `src/scenes/widgets/WidgetExamples.hpp`): a `gallery::Page` whose `onEnter()` builds a texture and a missing texture resolved through the fallback path, prints the same `[gallery]` lines, and ends with the back-to-Text row added by `00-index-and-template.md`.
- Register the scene in `src/Application.hpp` and add the `Image page`
  button to `src/scenes/gallery/TextPage.cpp` (include `scenes/widgets/WidgetExamples.hpp`; the
  handler calls `goToScene<widgets::ImageExamplePage>()`), so the page is
  reachable by tap on desktop and on the headset.
- Add `scenes/widgets/ImageExamplePage.cpp` to the `${APP_NAME}_core` sources in `src/CMakeLists.txt`; the Android build reuses the same list.
- Add the `GETTING_STARTED_WIDGET=image` case to the selector in `src/scenes/widgets/WidgetExamples.cpp`.

**In the documentation**

Create `docs/getting-started/image.md`, linked from `docs/getting-started/README.md` and `docs/README.md`, and follow the shared template. The page should cover:

- What an Image is and where its texture comes from: a path relative to the assets directory (`assets/README.md`); the engine files such as `textures/default_texture.png` are copied from the pinned libraries by `cmake/EngineAssets.cmake`, and a file under `assets/` with the same path overrides them.
- The arguments of `makeImage()` and the `with...` options: `withTexturePath()`, `withFallbackPath()`, `withSize()`.
- `LoadState` (`Pending`, `Loaded`, `Failed`) and the fallback path when the texture is missing.
- `setSize()` and `setAspectRatio()`: the widget stretches over its bounds unless one is set.
- The difference from an `Icon` (a font glyph) and a `Mesh` (a 3D model).
- The in-app page as the example: the code block is the scene's `onEnter()`, and the page lists what to click and what each click prints.
- How to see it: `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=image ./build/bin/getting_started`, or Home -> Widget gallery -> Text -> Image page; every interaction prints a `[gallery]` line.

The scene reuses builder calls that already exist, so the change adds no library code and no Python binding. The scene and its getting-started page land in the same change.

---
Found while working on etib-corp/getting-started. Reported by an AI agent.
