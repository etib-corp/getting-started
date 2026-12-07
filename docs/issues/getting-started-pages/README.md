# Getting-started pages for the widget gallery — issues

**Status: filed on 2026-12-06.** Milestone:
[`Widget getting-started pages and examples`](https://github.com/etib-corp/getting-started/milestone/1).
The drafts became issues [#6](https://github.com/etib-corp/getting-started/issues/6)
to [#38](https://github.com/etib-corp/getting-started/issues/38): file `NN-*.md`
is issue `6 + NN` (`00` is [#6](https://github.com/etib-corp/getting-started/issues/6),
`01` is [#7](https://github.com/etib-corp/getting-started/issues/7), `32` is
[#38](https://github.com/etib-corp/getting-started/issues/38)). Every widget
issue carries `> Blocked by #6`.

Each issue delivers two things: a **runnable scene** for one widget, and the
**getting-started page** that documents that scene. The page is written against
code the reader can open and click, not against a source file they have to
find.

Total: **33 issues, ≈ 38.5 person-days**.

## Shape of a widget issue

1. **The scene**: `src/scenes/widgets/<Name>ExamplePage.{hpp,cpp}`, a
   `gallery::Page` that builds the examples (smallest call, then one row per
   variant and option), prints a `[gallery]` line per interaction, and ends
   with a Back-to-family row and Home. Declared in
   `src/scenes/widgets/WidgetExamples.hpp`.
2. **The entry points**: the scene is registered in `src/Application.hpp`, a
   `<Name> page` button is added to the family page, and a
   `GETTING_STARTED_WIDGET=<slug>` case is added to
   `src/scenes/widgets/WidgetExamples.cpp`. The numeric
   `GETTING_STARTED_PAGE=1..11` keeps working unchanged.
3. **The page**: `docs/getting-started/<slug>.md`, which embeds the scene's
   `onEnter()` and says what to click and what each click prints.

So a reader does not need the repository to try an example:

```sh
GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=button ./build/bin/getting_started
```

or, in any build including the APK: Home -> Widget gallery -> Buttons ->
Button page.

`00-index-and-template.md` creates the shared pieces first (the page base, the
header, the selector function, the index and the template). Every widget issue
is `blocked_by` it. Each widget issue adds one class to `WidgetExamples.hpp`,
one case to `WidgetExamples.cpp` and one button to its family page, so the
parts land independently and the switch grows by one line each time.

## Scope: 32 pages for 44 entity headers

`headers/guillaume/entities/` at the pinned guillaume revision holds 44 headers.
Thirty-two are widgets with a `Builder` and a `make...()` call, so they get a
scene and a page. The other twelve are covered by the pages and scenes that use
them.

| Header | Why it has no page of its own | Covered by |
| --- | --- | --- |
| `builder_base` | Base class of every widget builder | `01-view` (a custom builder is out of scope for a getting-started page) |
| `button_base` | Shared state of the button family | `02-button`, `03-icon-button`, `04-floating-action-button` |
| `button_style`, `fab_style`, `style_helpers` | Style tables and colour helpers | `02-button`, `04-floating-action-button` |
| `content_helpers` | Creates an icon or a text inside another widget | `02-button`, `19-card` |
| `interaction_helpers` | Press and hover helpers | `02-button`, `06-floating-action-button-menu` |
| `overlay_helpers` | Shows and hides an overlay widget | `26-dialog`, `27-menu`, `25-snackbar` |
| `placement_helpers` | Places entities in front of the view | `01-view` |
| `backdrop` | Created by `Dialog` and by a modal `NavigationDrawer` | `26-dialog`, `31-navigation-drawer` |
| `navigation_bar_destination` | Created by `NavigationBar` | `30-navigation-bar` |
| `navigation_drawer_destination` | Created by `NavigationDrawer` | `31-navigation-drawer` |

The index issue states this split, so a reader of the published index is not
looking for pages that should not exist.

## Filing reference

Each file starts with YAML front matter (`title`, `labels`, `estimate`, and
`blocked_by` for the widget pages) followed by the issue body. File issue `00`
first: it creates the scaffolding the other files extend.

```sh
cd docs/issues/getting-started-pages
for f in 0[0-9]-*.md 1[0-9]-*.md 2[0-9]-*.md 3[0-9]-*.md; do
  title=$(sed -n 's/^title: "\(.*\)"$/\1/p' "$f")
  body=$(awk 'BEGIN { n = 0 } /^---$/ { n++; next } n >= 2 { print }' "$f")
  gh issue create --repo etib-corp/getting-started \
    --title "$title" --label documentation --label enhancement --body "$body"
done
```

The loop creates one issue per file. The widget pages are `blocked_by`
`00-index-and-template.md`: replace that value with the issue number of `00`
when filing, or file them after `00` lands.

## Drafts

| File | Widget | Gallery family | Estimate |
| --- | --- | --- | --- |
| `00-index-and-template.md` | scaffolding, selector and docs index | index | 2 d |
| `01-view.md` | View | containers | 1.5 d |
| `02-button.md` | Button | buttons | 1.5 d |
| `03-icon-button.md` | IconButton | buttons | 1 d |
| `04-floating-action-button.md` | FloatingActionButton | buttons | 1 d |
| `05-extended-floating-action-button.md` | ExtendedFloatingActionButton | buttons | 1 d |
| `06-floating-action-button-menu.md` | FloatingActionButtonMenu | buttons | 1 d |
| `07-segmented-button.md` | SegmentedButton | buttons | 1 d |
| `08-checkbox.md` | Checkbox | selection | 1 d |
| `09-radio-button.md` | RadioButton | selection | 1 d |
| `10-radio-group.md` | RadioGroup | selection | 1 d |
| `11-switch.md` | Switch | selection | 1 d |
| `12-chip.md` | Chip | selection | 1 d |
| `13-text.md` | Text | text | 1 d |
| `14-icon.md` | Icon | text | 1 d |
| `15-image.md` | Image | text | 1 d |
| `16-text-field.md` | TextField | text | 1.5 d |
| `17-search.md` | Search | text | 1 d |
| `18-surface.md` | Surface | containers | 1.5 d |
| `19-card.md` | Card | containers | 1 d |
| `20-divider.md` | Divider | lists | 1 d |
| `21-badge.md` | Badge | lists | 1 d |
| `22-list.md` | List | lists | 1.5 d |
| `23-progress-indicator.md` | ProgressIndicator | feedback | 1 d |
| `24-loading-indicator.md` | LoadingIndicator | feedback | 1 d |
| `25-snackbar.md` | Snackbar | feedback | 1 d |
| `26-dialog.md` | Dialog | feedback | 1.5 d |
| `27-menu.md` | Menu | feedback | 1.5 d |
| `28-tooltip.md` | Tooltip | feedback | 1 d |
| `29-app-bar.md` | AppBar | navigation | 1 d |
| `30-navigation-bar.md` | NavigationBar | navigation | 1.5 d |
| `31-navigation-drawer.md` | NavigationDrawer | drawer | 1.5 d |
| `32-mesh.md` | Mesh | mesh | 1 d |

Line numbers in the proofs refer to this repository and to guillaume
`15a2426` (`cmake/Dependencies.cmake:22`) when the drafts were written. They can
drift; recheck them before filing if either side has moved.
