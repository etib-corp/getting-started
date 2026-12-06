---
title: "docs: add a getting-started page for the TextField, with a runnable example page"
labels: documentation, enhancement
blocked_by: 00-index-and-template.md
estimate: 1.5 d
---

## Context

`TextField` is an editable text box with a label, icons, supporting text and an error state. The sample creates one in `src/scenes/gallery/TextPage.cpp:102` (filled), `:108` (outlined) and `:112` (error), and that code is the only description of the API. `docs/` has one page per library and no per-widget page, so a reader who wants to add this widget to a scene has to read the gallery source and the guillaume header to find the builder call.

Today the widget is one row inside `src/scenes/gallery/TextPage.cpp`, among the other widgets of its family, so there is no way to run this example alone. This issue adds a dedicated scene, `src/scenes/widgets/TextFieldExamplePage.cpp`, that builds the examples this page documents; the page then quotes that scene, so the code on the page is the code the reader can run.

## Proofs

- `etib-corp/guillaume` at `15a2426` (pinned in `cmake/Dependencies.cmake:22`), `headers/guillaume/entities/text_field.hpp:116` — `TextField::Builder`; `makeTextField()` at line 252.
- `src/scenes/gallery/TextPage.cpp:98-119` — the sample's call:
  ```cpp
  using TextField = entities::TextField;
  TextField::Builder builder(registry, *row);
  auto filled = builder.makeTextField(
      row, TextField::Variant::Filled, "Name", "person", "",
      "Click, then type", false);
  filled->setOnChange([](const std::string &text) {
      logger("Text field: " + text)();
  });
  auto error = builder.makeTextField(
      row, TextField::Variant::Filled, "Age", "", "error", "", true,
      "abc");
  error->setErrorText("Enter a number");
  ```
- `src/Application.hpp:44-51` — the scene list; today it holds the eleven family pages only, and a scene that is not listed here exists on no host.
- `src/scenes/HomeScene.cpp:56-102` — `GETTING_STARTED_PAGE` selects a family page; nothing selects a single widget.
- `docs/` — `README.md`, `evan.md`, `guillaume.md`, `mais.md` and `mobile/`; none of them creates a widget.
- `README.md:124-142` — the gallery table names the widget, not the builder call.

## Ways to fix

Add the runnable page first, then write the getting-started page against it.

**In the application**

- Add `src/scenes/widgets/TextFieldExamplePage.{hpp,cpp}` (MIT header, Doxygen comments, declared in `src/scenes/widgets/WidgetExamples.hpp`): a `gallery::Page` whose `onEnter()` builds filled, outlined and error, with the change and focus callbacks, prints the same `[gallery]` lines, and ends with the back-to-Text row added by `00-index-and-template.md`.
- Register the scene in `src/Application.hpp` and add the `TextField page`
  button to `src/scenes/gallery/TextPage.cpp` (include `scenes/widgets/WidgetExamples.hpp`; the
  handler calls `goToScene<widgets::TextFieldExamplePage>()`), so the page is
  reachable by tap on desktop and on the headset.
- Add `scenes/widgets/TextFieldExamplePage.cpp` to the `${APP_NAME}_core` sources in `src/CMakeLists.txt`; the Android build reuses the same list.
- Add the `GETTING_STARTED_WIDGET=text-field` case to the selector in `src/scenes/widgets/WidgetExamples.cpp`.

**In the documentation**

Create `docs/getting-started/text-field.md`, linked from `docs/getting-started/README.md` and `docs/README.md`, and follow the shared template. The page should cover:

- What a text field is for and the difference between `Filled` and `Outlined`.
- The positional arguments of `makeTextField()`: variant, placeholder, leading icon, trailing icon, supporting text, error flag, initial text.
- `setOnChange()`, `setOnFocus()`, `setOnBlur()`, `setError()`, `setErrorText()`, `setText()`, `setEditable()`, `setMultiline()`.
- Where the editing itself happens: the `KeyboardControl` and `TextInput` systems handle arrows, Home/End, Delete, Backspace and typed characters for entities with `Text` and `Focus` components.
- The `with...` options: `withVariant()`, `withPlaceholder()`, `withText()`, `withLeadingIcon()`, `withTrailingIcon()`, `withSupportingText()`, `withError()`.
- The in-app page as the example: the code block is the scene's `onEnter()`, and the page lists what to click and what each click prints.
- How to see it: `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=text-field ./build/bin/getting_started`, or Home -> Widget gallery -> Text -> TextField page; every interaction prints a `[gallery]` line.

The scene reuses builder calls that already exist, so the change adds no library code and no Python binding. The scene and its getting-started page land in the same change.

---
Found while working on etib-corp/getting-started. Reported by an AI agent.
