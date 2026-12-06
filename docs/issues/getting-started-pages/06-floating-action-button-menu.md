---
title: "docs: add a getting-started page for the FloatingActionButtonMenu, with a runnable example page"
labels: documentation, enhancement
blocked_by: 00-index-and-template.md
estimate: 1 d
---

## Context

`FloatingActionButtonMenu` is a speed dial: a trigger FAB that reveals a column of labelled actions. The sample creates one in `src/scenes/gallery/ButtonsPage.cpp:150-156`, and that code is the only description of the API. `docs/` has one page per library and no per-widget page, so a reader who wants to add this widget to a scene has to read the gallery source and the guillaume header to find the builder call.

Today the widget is one row inside `src/scenes/gallery/ButtonsPage.cpp`, among the other widgets of its family, so there is no way to run this example alone. This issue adds a dedicated scene, `src/scenes/widgets/FloatingActionButtonMenuExamplePage.cpp`, that builds the examples this page documents; the page then quotes that scene, so the code on the page is the code the reader can run.

## Proofs

- `etib-corp/guillaume` at `15a2426` (pinned in `cmake/Dependencies.cmake:22`), `headers/guillaume/entities/floating_action_button_menu.hpp:87` — `FloatingActionButtonMenu::Builder`; `makeFloatingActionButtonMenu()` at line 197 and `addAction()` before it.
- `src/scenes/gallery/ButtonsPage.cpp:150-157` — the sample's call:
  ```cpp
  entities::FloatingActionButtonMenu::Builder menuBuilder(registry, *row);
  widgets.push_back(
      menuBuilder.addAction("mail", "Mail", logger("FAB menu: mail"))
          .addAction("chat", "Chat", logger("FAB menu: chat"))
          .addAction("call", "Call", logger("FAB menu: call"))
          .makeFloatingActionButtonMenu(row, "add"));
  ```
- `src/Application.hpp:44-51` — the scene list; today it holds the eleven family pages only, and a scene that is not listed here exists on no host.
- `src/scenes/HomeScene.cpp:56-102` — `GETTING_STARTED_PAGE` selects a family page; nothing selects a single widget.
- `docs/` — `README.md`, `evan.md`, `guillaume.md`, `mais.md` and `mobile/`; none of them creates a widget.
- `README.md:124-142` — the gallery table names the widget, not the builder call.

## Ways to fix

Add the runnable page first, then write the getting-started page against it.

**In the application**

- Add `src/scenes/widgets/FloatingActionButtonMenuExamplePage.{hpp,cpp}` (MIT header, Doxygen comments, declared in `src/scenes/widgets/WidgetExamples.hpp`): a `gallery::Page` whose `onEnter()` builds the trigger and three actions, each printing its own line, prints the same `[gallery]` lines, and ends with the back-to-Buttons row added by `00-index-and-template.md`.
- Register the scene in `src/Application.hpp` and add the `FloatingActionButtonMenu page`
  button to `src/scenes/gallery/ButtonsPage.cpp` (include `scenes/widgets/WidgetExamples.hpp`; the
  handler calls `goToScene<widgets::FloatingActionButtonMenuExamplePage>()`), so the page is
  reachable by tap on desktop and on the headset.
- Add `scenes/widgets/FloatingActionButtonMenuExamplePage.cpp` to the `${APP_NAME}_core` sources in `src/CMakeLists.txt`; the Android build reuses the same list.
- Add the `GETTING_STARTED_WIDGET=floating-action-button-menu` case to the selector in `src/scenes/widgets/WidgetExamples.cpp`.

**In the documentation**

Create `docs/getting-started/floating-action-button-menu.md`, linked from `docs/getting-started/README.md` and `docs/README.md`, and follow the shared template. The page should cover:

- What the widget is: a trigger FAB, a label per action and the open/closed state.
- The call order: `addAction()` first, then `makeFloatingActionButtonMenu(parent, triggerGlyph)`; the builder keeps the actions it was given.
- The `with...` options: `withIcon()`, `withAccessibilityLabel()`.
- The difference from a `Menu` (a pop-up list anchored to another widget) and from a row of FABs.
- The in-app page as the example: the code block is the scene's `onEnter()`, and the page lists what to click and what each click prints.
- How to see it: `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=floating-action-button-menu ./build/bin/getting_started`, or Home -> Widget gallery -> Buttons -> FloatingActionButtonMenu page; every interaction prints a `[gallery]` line.

The scene reuses builder calls that already exist, so the change adds no library code and no Python binding. The scene and its getting-started page land in the same change.

---
Found while working on etib-corp/getting-started. Reported by an AI agent.
