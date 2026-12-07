---
title: "docs: add a getting-started page for the Menu, with a runnable example page"
labels: documentation, enhancement
blocked_by: 00-index-and-template.md
estimate: 1.5 d
---

## Context

`Menu` is a pop-up column of pressable items shown next to an anchor. The sample creates one in `src/scenes/gallery/FeedbackPage.cpp:119-138`, and that code is the only description of the API. `docs/` has one page per library and no per-widget page, so a reader who wants to add this widget to a scene has to read the gallery source and the guillaume header to find the builder call.

Today the widget is one row inside `src/scenes/gallery/FeedbackPage.cpp`, among the other widgets of its family, so there is no way to run this example alone. This issue adds a dedicated scene, `src/scenes/widgets/MenuExamplePage.cpp`, that builds the examples this page documents; the page then quotes that scene, so the code on the page is the code the reader can run.

## Proofs

- `etib-corp/guillaume` at `15a2426` (pinned in `cmake/Dependencies.cmake:22`), `headers/guillaume/entities/menu.hpp:103` — `Menu::Builder`; `makeMenu()` at line 212, `addItem()` and `setAnchor()`.
- `src/scenes/gallery/FeedbackPage.cpp:116-142` — the sample's call:
  ```cpp
  using Button = entities::Button;

  entities::Menu::Item cut;
  cut.label       = "Cut";
  cut.leadingIcon = "content_cut";
  cut.onPress     = logger("Menu: cut");
  entities::Menu::Item copy;
  copy.label    = "Copy (disabled)";
  copy.disabled = true;

  Button::Builder buttonBuilder(registry, *row);
  auto trigger = buttonBuilder.makeButton(
      row, "Menu", {}, Button::Color::Tonal, Button::Shape::Round,
      Button::Size::Small, false);

  entities::Menu::Builder builder(registry, *row);
  auto menu = builder.makeMenu(
      row, entities::Menu::Variant::Dropdown, { cut, copy });
  menu->setAnchor(trigger->getIdentifier());
  auto *menuPointer = menu.get();
  trigger->setOnClick([menuPointer]() {
      menuPointer->show();
  });
  ```
- `src/Application.hpp:44-51` — the scene list; today it holds the eleven family pages only, and a scene that is not listed here exists on no host.
- `src/scenes/HomeScene.cpp:56-102` — `GETTING_STARTED_PAGE` selects a family page; nothing selects a single widget.
- `docs/` — `README.md`, `evan.md`, `guillaume.md`, `mais.md` and `mobile/`; none of them creates a widget.
- `README.md:124-142` — the gallery table names the widget, not the builder call.

## Ways to fix

Add the runnable page first, then write the getting-started page against it.

**In the application**

- Add `src/scenes/widgets/MenuExamplePage.{hpp,cpp}` (MIT header, Doxygen comments, declared in `src/scenes/widgets/WidgetExamples.hpp`): a `gallery::Page` whose `onEnter()` builds a dropdown and a context menu anchored to a button, prints the same `[gallery]` lines, and ends with the back-to-Feedback row added by `00-index-and-template.md`.
- Register the scene in `src/Application.hpp` and add the `Menu page`
  button to `src/scenes/gallery/FeedbackPage.cpp` (include `scenes/widgets/WidgetExamples.hpp`; the
  handler calls `goToScene<widgets::MenuExamplePage>()`), so the page is
  reachable by tap on desktop and on the headset.
- Add `scenes/widgets/MenuExamplePage.cpp` to the `${APP_NAME}_core` sources in `src/CMakeLists.txt`; the Android build reuses the same list.
- Add the `GETTING_STARTED_WIDGET=menu` case to the selector in `src/scenes/widgets/WidgetExamples.cpp`.

**In the documentation**

Create `docs/getting-started/menu.md`, linked from `docs/getting-started/README.md` and `docs/README.md`, and follow the shared template. The page should cover:

- What a Menu is and the three variants (`Dropdown`, `Context`, `Cascading`), plus `Mode` (`Elevated`, `Flat`) and `AnchorPosition` (`Bottom`, `Top`).
- The `Menu::Item` fields: `label`, `leadingIcon`, `trailingIcon`, `onPress`, `disabled`, `dense`.
- The anchor: `setAnchor()` with an entity identifier, then `show()`; the sample wires the anchor's click handler.
- `addItem()`, `setItems()`, `setItemDisabled()`, `setOnDismiss()`, and the `with...` options `withVariant()`, `withPose()`.
- The difference from a `FloatingActionButtonMenu`, with a link to that page.
- The in-app page as the example: the code block is the scene's `onEnter()`, and the page lists what to click and what each click prints.
- How to see it: `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=menu ./build/bin/getting_started`, or Home -> Widget gallery -> Feedback -> Menu page; every interaction prints a `[gallery]` line.

The scene reuses builder calls that already exist, so the change adds no library code and no Python binding. The scene and its getting-started page land in the same change.

---
Found while working on etib-corp/getting-started. Reported by an AI agent.
