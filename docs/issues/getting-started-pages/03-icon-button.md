---
title: "docs: add a getting-started page for the IconButton, with a runnable example page"
labels: documentation, enhancement
blocked_by: 00-index-and-template.md
estimate: 1 d
---

## Context

`IconButton` is a Material 3 icon-only button in four variants, with optional toggle and selected icon. The sample creates one in `src/scenes/gallery/ButtonsPage.cpp:106` (the four variants) and `:110` (a toggle), and that code is the only description of the API. `docs/` has one page per library and no per-widget page, so a reader who wants to add this widget to a scene has to read the gallery source and the guillaume header to find the builder call.

Today the widget is one row inside `src/scenes/gallery/ButtonsPage.cpp`, among the other widgets of its family, so there is no way to run this example alone. This issue adds a dedicated scene, `src/scenes/widgets/IconButtonExamplePage.cpp`, that builds the examples this page documents; the page then quotes that scene, so the code on the page is the code the reader can run.

## Proofs

- `etib-corp/guillaume` at `15a2426` (pinned in `cmake/Dependencies.cmake:22`), `headers/guillaume/entities/icon_button.hpp:76` — `IconButton::Builder`; `makeIconButton()` at line 225.
- `src/scenes/gallery/ButtonsPage.cpp:93-119` — the sample's call:
  ```cpp
  using IconButton = entities::IconButton;
  IconButton::Builder builder(registry, *row);
  auto filled = builder.makeIconButton(
      row, "favorite", logger("Filled icon button clicked"),
      IconButton::Variant::Filled, IconButton::Size::Medium);
  auto toggle = builder.makeIconButton(
      row, "bookmark", logger("Toggle icon button"),
      IconButton::Variant::Filled, IconButton::Size::Medium);
  toggle->setIsToggle(true);
  toggle->setSelectedIconGlyphName("bookmark_added");
  ```
- `src/Application.hpp:44-51` — the scene list; today it holds the eleven family pages only, and a scene that is not listed here exists on no host.
- `src/scenes/HomeScene.cpp:56-102` — `GETTING_STARTED_PAGE` selects a family page; nothing selects a single widget.
- `docs/` — `README.md`, `evan.md`, `guillaume.md`, `mais.md` and `mobile/`; none of them creates a widget.
- `README.md:124-142` — the gallery table names the widget, not the builder call.

## Ways to fix

Add the runnable page first, then write the getting-started page against it.

**In the application**

- Add `src/scenes/widgets/IconButtonExamplePage.{hpp,cpp}` (MIT header, Doxygen comments, declared in `src/scenes/widgets/WidgetExamples.hpp`): a `gallery::Page` whose `onEnter()` builds the four variants, the three sizes and the toggle, prints the same `[gallery]` lines, and ends with the back-to-Buttons row added by `00-index-and-template.md`.
- Register the scene in `src/Application.hpp` and add the `IconButton page`
  button to `src/scenes/gallery/ButtonsPage.cpp` (include `scenes/widgets/WidgetExamples.hpp`; the
  handler calls `goToScene<widgets::IconButtonExamplePage>()`), so the page is
  reachable by tap on desktop and on the headset.
- Add `scenes/widgets/IconButtonExamplePage.cpp` to the `${APP_NAME}_core` sources in `src/CMakeLists.txt`; the Android build reuses the same list.
- Add the `GETTING_STARTED_WIDGET=icon-button` case to the selector in `src/scenes/widgets/WidgetExamples.cpp`.

**In the documentation**

Create `docs/getting-started/icon-button.md`, linked from `docs/getting-started/README.md` and `docs/README.md`, and follow the shared template. The page should cover:

- What an IconButton is, and how it differs from `Button::Builder::makeIconButton()` (icon and label) and from a `FloatingActionButton`.
- The four variants (`Standard`, `Filled`, `Tonal`, `Outlined`) and the three sizes.
- The `with...` options: `withIcon()`, `withIconStyle()`, `withSelectedIcon()`, `withToggle()`, `withSize()`, `withDisabled()`, `withAccessibilityLabel()`.
- Toggle icon buttons: `setIsToggle()`, `setSelectedIconGlyphName()` and the selected state.
- Accessibility: an icon-only control needs a label, so always set `withAccessibilityLabel()` or explain why not.
- The in-app page as the example: the code block is the scene's `onEnter()`, and the page lists what to click and what each click prints.
- How to see it: `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=icon-button ./build/bin/getting_started`, or Home -> Widget gallery -> Buttons -> IconButton page; every interaction prints a `[gallery]` line.

The scene reuses builder calls that already exist, so the change adds no library code and no Python binding. The scene and its getting-started page land in the same change.

---
Found while working on etib-corp/getting-started. Reported by an AI agent.
