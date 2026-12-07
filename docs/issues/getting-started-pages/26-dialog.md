---
title: "docs: add a getting-started page for the Dialog, with a runnable example page"
labels: documentation, enhancement
blocked_by: 00-index-and-template.md
estimate: 1.5 d
---

## Context

`Dialog` is a modal panel shown above the rest of the interface, with a title, a message and actions. The sample creates one in `src/scenes/gallery/FeedbackPage.cpp:103-105`, opened by the `Dialog` button, and that code is the only description of the API. `docs/` has one page per library and no per-widget page, so a reader who wants to add this widget to a scene has to read the gallery source and the guillaume header to find the builder call.

Today the widget is one row inside `src/scenes/gallery/FeedbackPage.cpp`, among the other widgets of its family, so there is no way to run this example alone. This issue adds a dedicated scene, `src/scenes/widgets/DialogExamplePage.cpp`, that builds the examples this page documents; the page then quotes that scene, so the code on the page is the code the reader can run.

## Proofs

- `etib-corp/guillaume` at `15a2426` (pinned in `cmake/Dependencies.cmake:22`), `headers/guillaume/entities/dialog.hpp:109` — `Dialog::Builder`; `makeDialog()` at line 238 and `addAction()`.
- `src/scenes/gallery/FeedbackPage.cpp:101-116` — the sample's call:
  ```cpp
  entities::Dialog::Builder builder(registry, *row);
  auto dialog = builder.makeDialog(
      row, entities::Dialog::Variant::Alert, "Discard draft?",
      "This cannot be undone.", { "Cancel", "Discard" });
  dialog->setOnDismiss(logger("Dialog dismissed"));
  ```
- `src/Application.hpp:44-51` — the scene list; today it holds the eleven family pages only, and a scene that is not listed here exists on no host.
- `src/scenes/HomeScene.cpp:56-102` — `GETTING_STARTED_PAGE` selects a family page; nothing selects a single widget.
- `docs/` — `README.md`, `evan.md`, `guillaume.md`, `mais.md` and `mobile/`; none of them creates a widget.
- `README.md:124-142` — the gallery table names the widget, not the builder call.

## Ways to fix

Add the runnable page first, then write the getting-started page against it.

**In the application**

- Add `src/scenes/widgets/DialogExamplePage.{hpp,cpp}` (MIT header, Doxygen comments, declared in `src/scenes/widgets/WidgetExamples.hpp`): a `gallery::Page` whose `onEnter()` builds the four variants, each opened from a button, prints the same `[gallery]` lines, and ends with the back-to-Feedback row added by `00-index-and-template.md`.
- Register the scene in `src/Application.hpp` and add the `Dialog page`
  button to `src/scenes/gallery/FeedbackPage.cpp` (include `scenes/widgets/WidgetExamples.hpp`; the
  handler calls `goToScene<widgets::DialogExamplePage>()`), so the page is
  reachable by tap on desktop and on the headset.
- Add `scenes/widgets/DialogExamplePage.cpp` to the `${APP_NAME}_core` sources in `src/CMakeLists.txt`; the Android build reuses the same list.
- Add the `GETTING_STARTED_WIDGET=dialog` case to the selector in `src/scenes/widgets/WidgetExamples.cpp`.

**In the documentation**

Create `docs/getting-started/dialog.md`, linked from `docs/getting-started/README.md` and `docs/README.md`, and follow the shared template. The page should cover:

- What a Dialog is and the four variants (`Alert`, `Simple`, `Confirmation`, `FullScreen`).
- The arguments of `makeDialog()`: variant, title, message, action labels; `addAction()` to append an action with a handler.
- Its lifecycle: it is created hidden, `show()` opens it, `setOnDismiss()` runs when it closes; the sample opens it from a button.
- That the Dialog builds its own backdrop, so the page must not tell the reader to create one.
- The `with...` options: `withVariant()`, `withTitle()`, `withMessage()`, `withIcon()`, `withOnDismiss()`, `withPose()`.
- The in-app page as the example: the code block is the scene's `onEnter()`, and the page lists what to click and what each click prints.
- How to see it: `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=dialog ./build/bin/getting_started`, or Home -> Widget gallery -> Feedback -> Dialog page; every interaction prints a `[gallery]` line.

The scene reuses builder calls that already exist, so the change adds no library code and no Python binding. The scene and its getting-started page land in the same change.

---
Found while working on etib-corp/getting-started. Reported by an AI agent.
