---
title: "docs: add a getting-started page for the List, with a runnable example page"
labels: documentation, enhancement
blocked_by: 00-index-and-template.md
estimate: 1.5 d
---

## Context

`List` is a vertical list of pressable rows with subheaders, dividers and accordions. The sample creates one in `src/scenes/gallery/ListsPage.cpp:98`, and that code is the only description of the API. `docs/` has one page per library and no per-widget page, so a reader who wants to add this widget to a scene has to read the gallery source and the guillaume header to find the builder call.

Today the widget is one row inside `src/scenes/gallery/ListsPage.cpp`, among the other widgets of its family, so there is no way to run this example alone. This issue adds a dedicated scene, `src/scenes/widgets/ListExamplePage.cpp`, that builds the examples this page documents; the page then quotes that scene, so the code on the page is the code the reader can run.

## Proofs

- `etib-corp/guillaume` at `15a2426` (pinned in `cmake/Dependencies.cmake:22`), `headers/guillaume/entities/list.hpp:101` — `List::Builder`; `makeList()` at line 185 and `setItems()`.
- `src/scenes/gallery/ListsPage.cpp:72-101` — the sample's call:
  ```cpp
  using List = entities::List;
  List::Item inbox;
  inbox.headline    = "Inbox";
  inbox.supporting  = "3 unread";
  inbox.leadingIcon = "inbox";
  inbox.onPress     = logger("List: inbox");
  List::Item work;
  work.headline = "Work";
  work.onPress  = logger("List: work");

  List::Item travel = work;
  travel.headline   = "Travel (disabled)";
  travel.disabled   = true;

  List::Item folders;
  folders.headline    = "Folders (click to expand)";
  folders.leadingIcon = "folder";
  folders.children    = { work, travel };

  List::Builder builder(registry, *row);
  auto list = builder.makeList(
      row, List::Variant::TwoLine,
      { List::subheader("Mail"), inbox, folders });
  ```
- `src/Application.hpp:44-51` — the scene list; today it holds the eleven family pages only, and a scene that is not listed here exists on no host.
- `src/scenes/HomeScene.cpp:56-102` — `GETTING_STARTED_PAGE` selects a family page; nothing selects a single widget.
- `docs/` — `README.md`, `evan.md`, `guillaume.md`, `mais.md` and `mobile/`; none of them creates a widget.
- `README.md:124-142` — the gallery table names the widget, not the builder call.

## Ways to fix

Add the runnable page first, then write the getting-started page against it.

**In the application**

- Add `src/scenes/widgets/ListExamplePage.{hpp,cpp}` (MIT header, Doxygen comments, declared in `src/scenes/widgets/WidgetExamples.hpp`): a `gallery::Page` whose `onEnter()` builds single, two and three line rows, a subheader, a divider and an accordion, prints the same `[gallery]` lines, and ends with the back-to-Lists row added by `00-index-and-template.md`.
- Register the scene in `src/Application.hpp` and add the `List page`
  button to `src/scenes/gallery/ListsPage.cpp` (include `scenes/widgets/WidgetExamples.hpp`; the
  handler calls `goToScene<widgets::ListExamplePage>()`), so the page is
  reachable by tap on desktop and on the headset.
- Add `scenes/widgets/ListExamplePage.cpp` to the `${APP_NAME}_core` sources in `src/CMakeLists.txt`; the Android build reuses the same list.
- Add the `GETTING_STARTED_WIDGET=list` case to the selector in `src/scenes/widgets/WidgetExamples.cpp`.

**In the documentation**

Create `docs/getting-started/list.md`, linked from `docs/getting-started/README.md` and `docs/README.md`, and follow the shared template. The page should cover:

- What a List is and the `List::Item` fields: `headline`, `supporting`, `leadingIcon`, `trailingIcon`, `onPress`, `disabled`, `kind`, `children`.
- The three variants (`SingleLine`, `TwoLine`, `ThreeLine`) and which text each one shows.
- The `List::subheader()` and `List::divider()` helpers, and a top-level item with `children` being an accordion.
- `setItems()` to replace the rows later, `setVariant()`, `setItemDisabled()`, `setExpanded()`, `withFixedWidth()`.
- The in-app page as the example: the code block is the scene's `onEnter()`, and the page lists what to click and what each click prints.
- How to see it: `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=list ./build/bin/getting_started`, or Home -> Widget gallery -> Lists -> List page; every interaction prints a `[gallery]` line.

The scene reuses builder calls that already exist, so the change adds no library code and no Python binding. The scene and its getting-started page land in the same change.

---
Found while working on etib-corp/getting-started. Reported by an AI agent.
