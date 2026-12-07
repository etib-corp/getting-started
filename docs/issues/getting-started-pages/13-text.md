---
title: "docs: add a getting-started page for the Text, with a runnable example page"
labels: documentation, enhancement
blocked_by: 00-index-and-template.md
estimate: 1 d
---

## Context

`Text` is a single run of text drawn with a theme type role, a colour and an alignment. The sample creates one in `src/scenes/gallery/Page.cpp:77` (the page title) and `src/scenes/gallery/TextPage.cpp:73` (one per type role), and that code is the only description of the API. `docs/` has one page per library and no per-widget page, so a reader who wants to add this widget to a scene has to read the gallery source and the guillaume header to find the builder call.

Today the widget is one row inside `src/scenes/gallery/TextPage.cpp`, among the other widgets of its family, so there is no way to run this example alone. This issue adds a dedicated scene, `src/scenes/widgets/TextExamplePage.cpp`, that builds the examples this page documents; the page then quotes that scene, so the code on the page is the code the reader can run.

## Proofs

- `etib-corp/guillaume` at `15a2426` (pinned in `cmake/Dependencies.cmake:22`), `headers/guillaume/entities/text.hpp:81` — `Text::Builder`; `makeText()` for an explicit font size at line 183 and for a type role at line 199.
- `src/scenes/gallery/TextPage.cpp:56-76` — the sample's call:
  ```cpp
  entities::Text::Builder builder(registry, *row);
  widgets.push_back(builder.makeText(
      row, "Headline", theme::TypeRole::HeadlineSmall,
      color(SchemeColorRole::OnSurface)));
  ```
- `src/scenes/HomeScene.cpp:126-135` — the title, subtitle and status line use the type-role overload.
- `src/Application.hpp:44-51` — the scene list; today it holds the eleven family pages only, and a scene that is not listed here exists on no host.
- `src/scenes/HomeScene.cpp:56-102` — `GETTING_STARTED_PAGE` selects a family page; nothing selects a single widget.
- `docs/` — `README.md`, `evan.md`, `guillaume.md`, `mais.md` and `mobile/`; none of them creates a widget.
- `README.md:124-142` — the gallery table names the widget, not the builder call.

## Ways to fix

Add the runnable page first, then write the getting-started page against it.

**In the application**

- Add `src/scenes/widgets/TextExamplePage.{hpp,cpp}` (MIT header, Doxygen comments, declared in `src/scenes/widgets/WidgetExamples.hpp`): a `gallery::Page` whose `onEnter()` builds one example per type role, plus the colour roles and a text updated at run time, prints the same `[gallery]` lines, and ends with the back-to-Text row added by `00-index-and-template.md`.
- Register the scene in `src/Application.hpp` and add the `Text page`
  button to `src/scenes/gallery/TextPage.cpp` (include `scenes/widgets/WidgetExamples.hpp`; the
  handler calls `goToScene<widgets::TextExamplePage>()`), so the page is
  reachable by tap on desktop and on the headset.
- Add `scenes/widgets/TextExamplePage.cpp` to the `${APP_NAME}_core` sources in `src/CMakeLists.txt`; the Android build reuses the same list.
- Add the `GETTING_STARTED_WIDGET=text` case to the selector in `src/scenes/widgets/WidgetExamples.cpp`.

**In the documentation**

Create `docs/getting-started/text.md`, linked from `docs/getting-started/README.md` and `docs/README.md`, and follow the shared template. The page should cover:

- The two overloads: an explicit font size and a `theme::TypeRole`; prefer the role so the type scale follows the active theme.
- The roles the sample uses (`DisplaySmall`, `HeadlineSmall`, `TitleMedium`, `BodyMedium`, `LabelSmall`) and where the full list lives.
- The colour argument: a `SchemeColorRole` resolved with `getActiveColor()` / the gallery's `color()` helper.
- `setContent()`, `setTypeRole()`, `setFontSize()`, `setColor()` and the `with...` options.
- That `Text::Type` (Normal, Condensed, Monospace, Serif, Slab) is not read by the library, so do not present it as a working option.
- How to update a text after creation, as `HomeScene` does with its status line.
- The in-app page as the example: the code block is the scene's `onEnter()`, and the page lists what to click and what each click prints.
- How to see it: `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=text ./build/bin/getting_started`, or Home -> Widget gallery -> Text -> Text page; every interaction prints a `[gallery]` line.

The scene reuses builder calls that already exist, so the change adds no library code and no Python binding. The scene and its getting-started page land in the same change.

---
Found while working on etib-corp/getting-started. Reported by an AI agent.
