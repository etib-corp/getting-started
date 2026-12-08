# IconButton

An `IconButton` is a Material 3 button that shows a single icon and no label,
for a compact action such as favorite, bookmark or delete.

## Icon button, icon button with label, or FAB?

- [`Button::Builder::makeIconButton()`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/button.hpp)
  builds a `Button` with an icon **and** a text label. Use it when the action
  names itself on screen, such as "Save".
- `IconButton` has no label child: the icon carries the whole meaning. Use it
  in a row of small actions, where a label would not fit.
- [`FloatingActionButton`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/floating_action_button.hpp)
  is the one prominent action of a screen, with `Primary`, `Secondary`,
  `Tertiary` and `Surface` variants, and `ExtendedFloatingActionButton` adds a
  label to it. It is not a toolbar-sized control.

## Minimal example

```cpp
// src/scenes/widgets/IconButtonExamplePage.cpp (excerpt)
#include <guillaume/entities/icon_button.hpp>

IconButton::Builder builder(registry, *row);
auto favorite = builder.withAccessibilityLabel("Favorite")
	.makeIconButton(row, "favorite", logger("Filled icon button clicked"),
					IconButton::Variant::Filled, IconButton::Size::Medium);
```

The builder writes the widget into the two registries it was constructed with,
and `makeIconButton()` registers the result under `parent` and resets the
builder, so the next widget starts from the defaults. `logger()` is the
gallery helper that returns a handler printing `[gallery] <message>` (see
[`Page.cpp`](../../src/scenes/gallery/Page.cpp)); any `std::function<void(void)>`
goes there.

## Variants and sizes

Four color variants, in the order the scene builds them:

| Variant | Look | Typical use |
| --- | --- | --- |
| `IconButton::Variant::Standard` | no container, the icon takes the content color | a toolbar action next to other controls |
| `IconButton::Variant::Filled` | filled with the primary color | the selected or main action of the row |
| `IconButton::Variant::Tonal` | filled with a container color | a secondary action |
| `IconButton::Variant::Outlined` | border, transparent background | an action next to content |

Three sizes, which set the container and the icon size together:
`IconButton::Size::Small` (32 dp container, 18 dp icon),
`Size::Medium` (the default, 40 dp and 24 dp) and `Size::Large` (48 dp and
30 dp). The size is computed each frame from the size component, so setting
the `Bound` by hand is overwritten.

## Options

Set an option with a `with...` method before `makeIconButton()` or
`registerEntity()`:

| Method | Effect |
| --- | --- |
| `withIcon()` | the glyph name of the icon (`makeIconButton()` sets it too) |
| `withIconStyle()` | `Glyph::Style::Outlined` (default), `Rounded` or `Sharp` |
| `withSelectedIcon()` | the glyph shown while a toggle is selected; empty keeps the regular icon |
| `withToggle()` | a click flips the selected state |
| `withOnClick()` | the handler called on a user click (`makeIconButton()` sets it too) |
| `withVariant()` | one of the four variants (`makeIconButton()` sets it too) |
| `withSize()` | `Small`, `Medium` or `Large` (`makeIconButton()` sets it too) |
| `withDisabled()` | the button ignores input |
| `withAccessibilityLabel()` | the label read by assistive technology |

The defaults are: no icon, `Glyph::Style::Outlined`, no selected icon, not a
toggle, `Variant::Standard`, `Size::Medium`, enabled, and an empty
accessibility label.

## Toggle icon buttons

A toggle keeps a selected state and shows a different icon while selected:

```cpp
auto bookmark = builder.withToggle(true)
	.withSelectedIcon("bookmark_added")
	.withAccessibilityLabel("Bookmark")
	.makeIconButton(row, "bookmark", logger("Toggle icon button"),
					IconButton::Variant::Filled, IconButton::Size::Medium);
```

- `withToggle(true)` at build time, or `setIsToggle(true)` on the widget.
- `withSelectedIcon("bookmark_added")` at build time, or
  `setSelectedIconGlyphName("bookmark_added")` on the widget.
- `isSelected()` reads the state and `setSelected(bool)` writes it, on a
  toggle only.
  `setSelected()` does not call the click handler; only a user click does, and
  the handler runs after the state has flipped, so `isSelected()` already
  returns the new value inside it.

## Accessibility

An icon button has no text child, so an assistive technology has nothing to
read unless a label is set. Always call `withAccessibilityLabel()` with the
action's name, for example `"Bookmark"`, not the glyph name. The default label
is empty, which is only acceptable for a decorative button that is never
reachable, and that is rare.

## In-app example

- Scene: `IconButtonExamplePage` in
  [`src/scenes/widgets/IconButtonExamplePage.cpp`](../../src/scenes/widgets/IconButtonExamplePage.cpp).
- By tap: **Home** -> **Widget gallery** -> **Buttons** -> **IconButton
  page**.
- By name: `GETTING_STARTED_WIDGET=icon-button ./build/bin/getting_started`.
- Interactions:
  - the four variants print `[gallery] <Variant> icon button clicked`,
    for example `[gallery] Filled icon button clicked`;
  - the three sizes print `[gallery] <Size> icon button clicked`;
  - the toggle prints `[gallery] Toggle icon button` on each click and swaps
    its icon between `bookmark` and `bookmark_added`;
  - the rounded button prints `[gallery] Rounded icon button clicked`;
  - the disabled button prints nothing: if
    `[gallery] BUG: a disabled icon button was clicked` appears, input
    reached a disabled widget;
  - **Buttons** goes back to the family page and **Home** to the start-up
    scene; these two only navigate and print nothing.

The code on this page is the whole `onEnter()` of that scene:

```cpp
// src/scenes/widgets/IconButtonExamplePage.cpp
void IconButtonExamplePage::onEnter(void)
{
	using gallery::Entities;
	using gallery::logger;
	using IconButton = entities::IconButton;
	using Glyph		 = guillaume::components::Glyph;

	auto &registry = getComponentRegistry();

	beginPage("IconButton");

	// The four variants, at the default (Medium) size.
	{
		auto row = beginRow();
		IconButton::Builder builder(registry, *row);
		Entities widgets;
		const std::vector<std::pair<std::string, IconButton::Variant>>
			variants {
				{ "Standard", IconButton::Variant::Standard },
				{ "Filled", IconButton::Variant::Filled },
				{ "Tonal", IconButton::Variant::Tonal },
				{ "Outlined", IconButton::Variant::Outlined },
			};
		for (const auto &[label, variant]: variants) {
			widgets.push_back(
				builder.withAccessibilityLabel(label + " favorite")
					.makeIconButton(row, "favorite",
									logger(label + " icon button clicked"),
									variant, IconButton::Size::Medium));
		}
		endRow(row, "Variant", widgets);
	}

	// The three sizes, in the Filled variant.
	{
		auto row = beginRow();
		IconButton::Builder builder(registry, *row);
		Entities widgets;
		const std::vector<std::pair<std::string, IconButton::Size>> sizes {
			{ "Small", IconButton::Size::Small },
			{ "Medium", IconButton::Size::Medium },
			{ "Large", IconButton::Size::Large },
		};
		for (const auto &[label, size]: sizes) {
			widgets.push_back(
				builder.withAccessibilityLabel(label + " icon button")
					.makeIconButton(row, "add",
									logger(label + " icon button clicked"),
									IconButton::Variant::Filled, size));
		}
		endRow(row, "Size", widgets);
	}

	// Options: a toggle with a selected icon, a disabled button, and a
	// button configured entirely through the builder.
	{
		auto row = beginRow();
		IconButton::Builder builder(registry, *row);
		Entities widgets;
		widgets.push_back(builder.withToggle(true)
							  .withSelectedIcon("bookmark_added")
							  .withAccessibilityLabel("Bookmark")
							  .makeIconButton(row, "bookmark",
											  logger("Toggle icon button"),
											  IconButton::Variant::Filled,
											  IconButton::Size::Medium));
		widgets.push_back(
			builder.withDisabled(true)
				.withAccessibilityLabel("Disabled icon button")
				.makeIconButton(
					row, "delete",
					logger("BUG: a disabled icon button was clicked"),
					IconButton::Variant::Tonal, IconButton::Size::Medium));
		widgets.push_back(
			builder.withIcon("palette")
				.withIconStyle(Glyph::Style::Rounded)
				.withSize(IconButton::Size::Large)
				.withAccessibilityLabel("Palette")
				.withOnClick(logger("Rounded icon button clicked"))
				.registerEntity(row));
		endRow(row, "Option", widgets);
	}

	endPageWithBack("Buttons", [this]() {
		goToScene<gallery::ButtonsPage>();
	});
}
```

## See also

- [guillaume `icon_button.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/icon_button.hpp)
- Family page: [`ButtonsPage`](../../src/scenes/gallery/ButtonsPage.cpp)
- Gallery page: [widget gallery](../../README.md#guillaume-the-widget-gallery)
