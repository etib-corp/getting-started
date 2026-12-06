---
title: "docs: add a getting-started page for the Icon, with a runnable example page"
labels: documentation, enhancement
blocked_by: 00-index-and-template.md
estimate: 1 d
---

## Context

`Icon` is a Material Symbols glyph chosen by name and drawn with the bundled icon font. The sample creates one in `src/scenes/gallery/TextPage.cpp:83`, and that code is the only description of the API. `docs/` has one page per library and no per-widget page, so a reader who wants to add this widget to a scene has to read the gallery source and the guillaume header to find the builder call.

Today the widget is one row inside `src/scenes/gallery/TextPage.cpp`, among the other widgets of its family, so there is no way to run this example alone. This issue adds a dedicated scene, `src/scenes/widgets/IconExamplePage.cpp`, that builds the examples this page documents; the page then quotes that scene, so the code on the page is the code the reader can run.

## Proofs

- `etib-corp/guillaume` at `15a2426` (pinned in `cmake/Dependencies.cmake:22`), `headers/guillaume/entities/icon.hpp:77` — `Icon::Builder`; `makeIcon()` at line 166.
- `src/scenes/gallery/TextPage.cpp:78-91` — the sample's call:
  ```cpp
  entities::Icon::Builder builder(registry, *row);
  for (const std::string glyph:
       { "home", "search", "settings", "favorite", "delete" }) {
      widgets.push_back(builder.makeIcon(
          row, glyph, 32.0f, color(SchemeColorRole::Primary),
          guillaume::components::Glyph::Style::Outlined));
  }
  ```
- `src/Application.hpp:44-51` — the scene list; today it holds the eleven family pages only, and a scene that is not listed here exists on no host.
- `src/scenes/HomeScene.cpp:56-102` — `GETTING_STARTED_PAGE` selects a family page; nothing selects a single widget.
- `docs/` — `README.md`, `evan.md`, `guillaume.md`, `mais.md` and `mobile/`; none of them creates a widget.
- `README.md:124-142` — the gallery table names the widget, not the builder call.

## Ways to fix

Add the runnable page first, then write the getting-started page against it.

**In the application**

- Add `src/scenes/widgets/IconExamplePage.{hpp,cpp}` (MIT header, Doxygen comments, declared in `src/scenes/widgets/WidgetExamples.hpp`): a `gallery::Page` whose `onEnter()` builds a row of glyphs at several font sizes and colours, prints the same `[gallery]` lines, and ends with the back-to-Text row added by `00-index-and-template.md`.
- Register the scene in `src/Application.hpp` and add the `Icon page`
  button to `src/scenes/gallery/TextPage.cpp` (include `scenes/widgets/WidgetExamples.hpp`; the
  handler calls `goToScene<widgets::IconExamplePage>()`), so the page is
  reachable by tap on desktop and on the headset.
- Add `scenes/widgets/IconExamplePage.cpp` to the `${APP_NAME}_core` sources in `src/CMakeLists.txt`; the Android build reuses the same list.
- Add the `GETTING_STARTED_WIDGET=icon` case to the selector in `src/scenes/widgets/WidgetExamples.cpp`.

**In the documentation**

Create `docs/getting-started/icon.md`, linked from `docs/getting-started/README.md` and `docs/README.md`, and follow the shared template. The page should cover:

- What an Icon is: a glyph name from the icon font, not a texture, so it scales without a bitmap.
- The arguments of `makeIcon()`: name, font size, colour, `Glyph::Style` (`Outlined`, `Rounded`, `Sharp`).
- The `with...` options: `withGlyphName()`, `withFontSize()`, `withColor()`, `withStyle()`.
- How to tell whether a name exists: a name missing from the font's code point table is drawn as `?`, so the gallery set is the safe list.
- Two pitfalls from the header: the Bound is overwritten every frame with the measured size, so size an icon with its font size; and both systems load the Material Symbols Outlined font whatever `style` says.
- Accessibility: an icon is decorative until `setAccessibilityLabel()` gives it a label.
- The difference from a `Text` that happens to contain a symbol, and from an `Image`.
- The in-app page as the example: the code block is the scene's `onEnter()`, and the page lists what to click and what each click prints.
- How to see it: `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=icon ./build/bin/getting_started`, or Home -> Widget gallery -> Text -> Icon page; every interaction prints a `[gallery]` line.

The scene reuses builder calls that already exist, so the change adds no library code and no Python binding. The scene and its getting-started page land in the same change.

---
Found while working on etib-corp/getting-started. Reported by an AI agent.
