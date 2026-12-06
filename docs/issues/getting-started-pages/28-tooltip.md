---
title: "docs: add a getting-started page for the Tooltip, with a runnable example page"
labels: documentation, enhancement
blocked_by: 00-index-and-template.md
estimate: 1 d
---

## Context

`Tooltip` is a small label that appears next to another entity while it is hovered. The sample creates one in `src/scenes/gallery/FeedbackPage.cpp:146-148`, and that code is the only description of the API. `docs/` has one page per library and no per-widget page, so a reader who wants to add this widget to a scene has to read the gallery source and the guillaume header to find the builder call.

Today the widget is one row inside `src/scenes/gallery/FeedbackPage.cpp`, among the other widgets of its family, so there is no way to run this example alone. This issue adds a dedicated scene, `src/scenes/widgets/TooltipExamplePage.cpp`, that builds the examples this page documents; the page then quotes that scene, so the code on the page is the code the reader can run.

## Proofs

- `etib-corp/guillaume` at `15a2426` (pinned in `cmake/Dependencies.cmake:22`), `headers/guillaume/entities/tooltip.hpp:105` — `Tooltip::Builder`; `makeTooltip()` at line 218 and `setAnchor()`.
- `src/scenes/gallery/FeedbackPage.cpp:143-152` — the sample's call:
  ```cpp
  using Button = entities::Button;
  Button::Builder buttonBuilder(registry, *row);
  auto anchor = buttonBuilder.makeButton(
      row, "Hover me", logger("Tooltip anchor clicked"),
      Button::Color::Outlined, Button::Shape::Round,
      Button::Size::Small, false);
  entities::Tooltip::Builder builder(registry, *row);
  auto tooltip = builder.makeTooltip(
      row, entities::Tooltip::Variant::Plain, "A plain tooltip");
  tooltip->setAnchor(anchor);
  ```
- `src/Application.hpp:44-51` — the scene list; today it holds the eleven family pages only, and a scene that is not listed here exists on no host.
- `src/scenes/HomeScene.cpp:56-102` — `GETTING_STARTED_PAGE` selects a family page; nothing selects a single widget.
- `docs/` — `README.md`, `evan.md`, `guillaume.md`, `mais.md` and `mobile/`; none of them creates a widget.
- `README.md:124-142` — the gallery table names the widget, not the builder call.

## Ways to fix

Add the runnable page first, then write the getting-started page against it.

**In the application**

- Add `src/scenes/widgets/TooltipExamplePage.{hpp,cpp}` (MIT header, Doxygen comments, declared in `src/scenes/widgets/WidgetExamples.hpp`): a `gallery::Page` whose `onEnter()` builds a plain and a rich tooltip anchored to a button, prints the same `[gallery]` lines, and ends with the back-to-Feedback row added by `00-index-and-template.md`.
- Register the scene in `src/Application.hpp` and add the `Tooltip page`
  button to `src/scenes/gallery/FeedbackPage.cpp` (include `scenes/widgets/WidgetExamples.hpp`; the
  handler calls `goToScene<widgets::TooltipExamplePage>()`), so the page is
  reachable by tap on desktop and on the headset.
- Add `scenes/widgets/TooltipExamplePage.cpp` to the `${APP_NAME}_core` sources in `src/CMakeLists.txt`; the Android build reuses the same list.
- Add the `GETTING_STARTED_WIDGET=tooltip` case to the selector in `src/scenes/widgets/WidgetExamples.cpp`.

**In the documentation**

Create `docs/getting-started/tooltip.md`, linked from `docs/getting-started/README.md` and `docs/README.md`, and follow the shared template. The page should cover:

- What a Tooltip is for: naming an icon-only control or explaining an action, never carrying information that is needed to use it.
- The two variants (`Plain`, `Rich`); `Rich` adds a title above the text.
- The anchor: `setAnchor()` takes the entity; the tooltip places itself and does not join the layout.
- The delays: `setEnterDelay()` (default 0.5 s) and `setLeaveDelay()` (default 1.5 s), and `withFixedWidth()`.
- Accessibility: a tooltip is not a substitute for an accessibility label, with a link to the button page.
- The in-app page as the example: the code block is the scene's `onEnter()`, and the page lists what to click and what each click prints.
- How to see it: `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=tooltip ./build/bin/getting_started`, or Home -> Widget gallery -> Feedback -> Tooltip page; every interaction prints a `[gallery]` line.

The scene reuses builder calls that already exist, so the change adds no library code and no Python binding. The scene and its getting-started page land in the same change.

---
Found while working on etib-corp/getting-started. Reported by an AI agent.
