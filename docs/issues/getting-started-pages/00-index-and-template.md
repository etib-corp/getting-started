---
title: "docs: add the per-widget example pages, the selector and the getting-started index"
labels: documentation, enhancement
estimate: 2 d
---

## Context

`docs/` documents the three libraries at the level of "what each does and where
the application uses it", and the widget gallery shows each widget once inside
a family page, next to the other widgets of that family. A reader cannot run one
example alone, and nothing in `docs/` shows how to create a widget. The fix has
two halves that must share one structure:

- one dedicated in-app scene per widget, reachable by tap and by name, so the
  code in a getting-started page is code the reader can run and watch;
- one getting-started page per widget, quoting that scene.

This issue adds the shared scaffolding for both: the example-page base, the
slug selector, the documentation index and the page template. Each per-widget
issue then adds one scene, one selector entry, one family-page button and one
documentation page.

## Proofs

- `docs/README.md:9-17` — the doc set is one page per library;
  `docs/README.md:60-64` — the reading order stops at `mais.md`.
- `docs/guillaume.md:16-17` — "Builds and lays out widgets such as views, text,
  buttons, images and lists through the builders under `guillaume/entities/`",
  and `:40` — the "Widget" row of the key-concepts table; no builder call.
- `docs/guillaume.md:65` — "eleven scenes under `src/scenes/gallery/`", the count
  this work changes.
- `README.md:124-142` — the gallery table maps widget families to source files,
  not to pages, and `:127` says "eleven pages".
- `src/Application.hpp:44-51` — the scene list; a scene must be listed here to
  exist on desktop and on the headset.
- `src/scenes/HomeScene.cpp:56-102` — `GETTING_STARTED_PAGE` selects one of the
  eleven family pages; there is no way to select a single widget.
- `src/scenes/gallery/GalleryPages.hpp:133-170` — `Page::endPage()` adds
  Previous / Home / Next and is the only way a page closes itself today.
- `AGENTS.md:51-53` — "one scene and one file per family of widgets"; this work
  extends the rule with one scene per widget.
- guillaume `docs/GETTING_STARTED.md` at `15a2426` stops at a scene skeleton in
  step 2 ("Register components and add entities"), so it does not give the
  builder calls either.

## Ways to fix

**Shared scene scaffolding**

- Add `gallery::Page::endPageWithBack(const std::string &label,
  std::function<void(void)> back)` in `src/scenes/gallery/GalleryPages.hpp` and
  `Page.cpp`: a row with a Back button (the label names the family), Home, and
  the page's entities, reusing what `endPage()` already does. Keep `endPage()`
  for the family pages.
- Add `src/scenes/widgets/WidgetExamples.hpp`: one `*ExamplePage` class per
  widget, each a `gallery::Page` subclass, in the gallery order. The issue for
  each widget adds its class; the header starts with the base include and the
  comment that names the 32 slugs. Each class declares `using Page::Page;`
  and `void onEnter(void) override;`.
- Declare `void openWidgetExample(HomeScene &home, const std::string &slug)` in
  that header and define it in `src/scenes/widgets/WidgetExamples.cpp`, with one
  case per slug (`button`, `icon-button`, ... matching the documentation file
  names), each calling `home.goToScene<ButtonExamplePage>()`. Each widget issue
  adds its own case; the default does nothing, so the switch grows by one line
  per page and the parts merge independently.
- Add `scenes/widgets/WidgetExamples.cpp` to the `${APP_NAME}_core` sources in
  `src/CMakeLists.txt`; each widget issue adds its own page file there too.
- Read the new variable in `HomeScene.cpp` after the numeric switch:
  `GETTING_STARTED_WIDGET=<slug>` opens the example page on the first entry of
  the home scene, exactly like `GETTING_STARTED_PAGE`. Keep the numeric variable
  unchanged, so every documented command and CI check still works.

**Documentation**

- Add `docs/getting-started/README.md` and link it from `docs/README.md` (after
  the library pages) and from the documentation list in `README.md`.
- The index contains: why the section exists; the shared prerequisites (build,
  run, `GETTING_STARTED_MAX_FRAMES=120`, the `[gallery]` output); the slug table
  (one row per widget with the scene, the family page and the
  `GETTING_STARTED_WIDGET` command); the page template; and the conventions
  (snippets are copied from the scene, API names link to the guillaume header at
  the pinned revision, no library documentation is duplicated).
- The page template gains an "In-app example" section: which scene runs the
  code, how to reach it by tap (Home -> Widget gallery -> family -> widget page)
  and by name (`GETTING_STARTED_WIDGET=<slug>`), and what each interaction
  prints.

**Repository documents**

- Update `README.md:124-142` (the "eleven pages" sentence and the table: the
  family pages stay, the example pages are listed below them),
  `docs/guillaume.md:65` (the page count and the new folder) and
  `AGENTS.md:51-53` (the gallery rule now covers `src/scenes/widgets/` and the
  one-scene-per-widget rule).

Scope: 32 example pages for the 32 widgets that have a builder. The other 12
headers under `headers/guillaume/entities/` are 9 builder, style and helper
headers (`builder_base`, `button_base`, `button_style`, `fab_style`,
`content_helpers`, `interaction_helpers`, `overlay_helpers`,
`placement_helpers`, `style_helpers`) and 3 sub-entities (`backdrop`,
`navigation_bar_destination`, `navigation_drawer_destination`) that their
parent widget creates; they get no scene and no page of their own, and the
index says where each is documented.

Build check: `GETTING_STARTED_MAX_FRAMES=120 ./build/bin/getting_started` must
exit cleanly, on desktop and in the Android APK; each widget issue checks its
own `GETTING_STARTED_WIDGET=<slug>` command once its case exists.

---
Found while working on etib-corp/getting-started. Reported by an AI agent.
