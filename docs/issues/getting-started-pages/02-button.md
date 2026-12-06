---
title: "docs: add a getting-started page for the Button, with a runnable example page"
labels: documentation, enhancement
blocked_by: 00-index-and-template.md
estimate: 1.5 d
---

## Context

`Button` is a Material 3 common button: a clickable container with a text label and an optional icon, in six colour styles. The sample creates one in `src/scenes/gallery/ButtonsPage.cpp:73` (label only, one per colour style) and `:77` (icon and label), and that code is the only description of the API. `docs/` has one page per library and no per-widget page, so a reader who wants to add this widget to a scene has to read the gallery source and the guillaume header to find the builder call.

Today the widget is one row inside `src/scenes/gallery/ButtonsPage.cpp`, among the other widgets of its family, so there is no way to run this example alone. This issue adds a dedicated scene, `src/scenes/widgets/ButtonExamplePage.cpp`, that builds the examples this page documents; the page then quotes that scene, so the code on the page is the code the reader can run.

## Proofs

- `etib-corp/guillaume` at `15a2426` (pinned in `cmake/Dependencies.cmake:22`), `headers/guillaume/entities/button.hpp:75` — `Button::Builder`; `makeButton()` at line 261 and `makeIconButton()` at line 286.
- `src/scenes/gallery/ButtonsPage.cpp:58-89` — the sample's call:
  ```cpp
  using Button = entities::Button;
  Button::Builder builder(registry, *row);
  auto filled = builder.makeButton(
      row, "Filled", logger("Filled button clicked"),
      Button::Color::Filled, Button::Shape::Round,
      Button::Size::Small, false);
  auto withIcon = builder.makeIconButton(
      row, "With icon", "add",
      guillaume::components::Glyph::Style::Outlined,
      logger("Icon + label button clicked"), Button::Color::Filled,
      Button::Shape::Square, Button::Size::Small, false);
  auto disabled = builder.makeButton(
      row, "Disabled", {}, Button::Color::Filled,
      Button::Shape::Round, Button::Size::Small, false);
  disabled->setDisabled(true);
  ```
- `src/scenes/HomeScene.cpp:140-148` — the start-up scene creates the clickable button with the same builder.
- `src/Application.hpp:44-51` — the scene list; today it holds the eleven family pages only, and a scene that is not listed here exists on no host.
- `src/scenes/HomeScene.cpp:56-102` — `GETTING_STARTED_PAGE` selects a family page; nothing selects a single widget.
- `docs/` — `README.md`, `evan.md`, `guillaume.md`, `mais.md` and `mobile/`; none of them creates a widget.
- `README.md:124-142` — the gallery table names the widget, not the builder call.

## Ways to fix

Add the runnable page first, then write the getting-started page against it.

**In the application**

- Add `src/scenes/widgets/ButtonExamplePage.{hpp,cpp}` (MIT header, Doxygen comments, declared in `src/scenes/widgets/WidgetExamples.hpp`): a `gallery::Page` whose `onEnter()` builds the smallest Button, then one per colour style, the disabled one and the icon-and-label variant, prints the same `[gallery]` lines, and ends with the back-to-Buttons row added by `00-index-and-template.md`.
- Register the scene in `src/Application.hpp` and add the `Button page`
  button to `src/scenes/gallery/ButtonsPage.cpp` (include `scenes/widgets/WidgetExamples.hpp`; the
  handler calls `goToScene<widgets::ButtonExamplePage>()`), so the page is
  reachable by tap on desktop and on the headset.
- Add `scenes/widgets/ButtonExamplePage.cpp` to the `${APP_NAME}_core` sources in `src/CMakeLists.txt`; the Android build reuses the same list.
- Add the `GETTING_STARTED_WIDGET=button` case to the selector in `src/scenes/widgets/WidgetExamples.cpp`.

**In the documentation**

Create `docs/getting-started/button.md`, linked from `docs/getting-started/README.md` and `docs/README.md`, and follow the shared template. The page should cover:

- What a Button is, and the difference between a Button (label and optional icon) and an IconButton (icon only).
- `makeButton(parent, label, onClick, color, shape, size, morph)` and `makeIconButton(parent, icon, label, glyphStyle, onClick, color, shape, size, morph)` — the second is the icon-and-label button on the same builder, not the `IconButton` entity.
- The six colour styles (`Elevated`, `Filled`, `Tonal`, `Outlined`, `Text`, `Segmented`), the two shapes and the five sizes.
- The `with...` options: `withIcon()`, `withIconStyle()`, `withToggle()`, `withMorph()`, `withDisabled()`, `withTrailingIcon()`, `withAccessibilityLabel()`.
- Behavior worth stating: the size is computed from the content and its Bound is rewritten every frame; `setSelected()` does not call the click handler, only a user click does.
- How a click reaches the application: the `[gallery]` logger in the gallery, and `app::Context` in `HomeScene` where the script reads it.
- The in-app page as the example: the code block is the scene's `onEnter()`, and the page lists what to click and what each click prints.
- How to see it: `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=button ./build/bin/getting_started`, or Home -> Widget gallery -> Buttons -> Button page; every interaction prints a `[gallery]` line.

The scene reuses builder calls that already exist, so the change adds no library code and no Python binding. The scene and its getting-started page land in the same change.

---
Found while working on etib-corp/getting-started. Reported by an AI agent.
