# FloatingActionButton

A `FloatingActionButton` (FAB) is a raised, square button that carries the one
prominent action of a screen, such as compose or edit. It is not a general
button: a screen has at most one, and the other actions belong in a `Button`,
an `IconButton` or a `FloatingActionButtonMenu`.

## FAB, extended FAB, or FAB menu?

- `FloatingActionButton` is the square button with an icon only. Use it for
  a single action that the icon already names.
- [`ExtendedFloatingActionButton`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/extended_floating_action_button.hpp)
  shows an icon and a label, and the label can collapse. Use it when the
  action needs to be read, such as "Compose". Its page is
  [`extended-floating-action-button.md`](extended-floating-action-button.md).
- [`FloatingActionButtonMenu`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/floating_action_button_menu.hpp)
  opens several actions from one FAB. Use it when the one button stands for
  a small set of related actions. Its page is
  [`floating-action-button-menu.md`](floating-action-button-menu.md).

## Minimal example

```cpp
// src/scenes/widgets/FloatingActionButtonExamplePage.cpp (excerpt)
#include <guillaume/entities/floating_action_button.hpp>

using Fab = entities::FloatingActionButton;

Fab::Builder builder(registry, *row);
widgets.push_back(
	builder.withAccessibilityLabel("Primary floating action button")
		.makeFloatingActionButton(row, "edit", logger("Primary FAB clicked"),
								  Fab::Variant::Primary, Fab::Size::Medium));
```

The builder writes the widget into the two registries it was constructed with,
and `makeFloatingActionButton()` registers the result under `parent` and resets
the builder, so the next widget starts from the defaults. `logger()` is the
gallery helper that returns a handler printing `[gallery] <message>` (see
[`Page.cpp`](../../src/scenes/gallery/Page.cpp)); any `std::function<void(void)>`
goes there.

## Variants and sizes

Four color variants, in the order the scene builds them:

| Variant | Container | Icon |
| --- | --- | --- |
| `Fab::Variant::Surface` | the surface color, tinted for elevation level 3 (level 1 when lowered) | primary |
| `Fab::Variant::Primary` | the primary container color | on-primary-container |
| `Fab::Variant::Secondary` | the secondary container color | on-secondary-container |
| `Fab::Variant::Tertiary` | the tertiary container color | on-tertiary-container |

Three sizes, which set the square container and the icon together:
`Fab::Size::Small` (40 dp container, 24 dp icon), `Size::Medium` (the
default, 56 dp and 24 dp) and `Size::Large` (96 dp and 36 dp). The container
size, the corner radius and the icon size are written each frame from the
size component, so setting the `Bound` by hand is overwritten.
`setCustomSize()` replaces the side of the square while the icon keeps the
size preset, and the corner radius follows the custom side.

## Options

Set an option with a `with...` method before `makeFloatingActionButton()` or
`registerEntity()`:

| Method | Effect |
| --- | --- |
| `withIcon()` | the glyph name of the icon (`makeFloatingActionButton()` sets it too) |
| `withIconStyle()` | `Glyph::Style::Outlined` (default), `Rounded` or `Sharp` |
| `withLabel()` | text drawn after the icon; the container keeps the corner radius and the size preset, so use `ExtendedFloatingActionButton` when a label is needed |
| `withLowered()` | the button rests at elevation level 1 instead of 3, and `Variant::Surface` takes the matching surface tone |
| `withDisabled()` | the FAB ignores input and is drawn flat in the disabled colors |
| `withAccessibilityLabel()` | the name read by assistive technology; when empty, the label text is used |
| `withVariant()` | one of the four variants (`makeFloatingActionButton()` sets it too) |
| `withSize()` | `Small`, `Medium` or `Large` (`makeFloatingActionButton()` sets it too) |
| `withOnClick()` | the handler called on a user click (`makeFloatingActionButton()` sets it too) |

The defaults are: no icon, `Glyph::Style::Outlined`, no label, no click
handler, `Variant::Primary`, `Size::Medium`, elevated, not lowered, enabled,
and an empty accessibility label.

The shadow has a mode of its own: `setMode(Fab::Mode::Elevated)` is the
default and `setMode(Fab::Mode::Flat)` removes it. A visible, enabled FAB
rests at level 3, and an elevated one rises one level while hovered; a
disabled or hidden FAB has no shadow.

## Accessibility

An icon-only FAB has no text child, so an assistive technology has nothing to
read unless a label is set. Call `withAccessibilityLabel()` with the name of
the action, for example `"Compose"`, not the glyph name. A FAB is the main
action of the screen, so its label is what makes that action discoverable.

## In-app example

- Scene: `FloatingActionButtonExamplePage` in
  [`src/scenes/widgets/FloatingActionButtonExamplePage.cpp`](../../src/scenes/widgets/FloatingActionButtonExamplePage.cpp).
- By tap: **Home** -> **Widget gallery** -> **Buttons** -> **FloatingActionButton
  page**.
- By name: `GETTING_STARTED_WIDGET=floating-action-button ./build/bin/getting_started`.
- For a fixed number of frames, without closing the window:
  `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=floating-action-button ./build/bin/getting_started`.
- Interactions:
  - the four variants print `[gallery] <Variant> FAB clicked`, for example
    `[gallery] Primary FAB clicked`;
  - the three sizes print `[gallery] <Size> FAB clicked`, for example
    `[gallery] Large FAB clicked`;
  - the lowered FAB prints `[gallery] Lowered FAB clicked` and keeps the
    weaker shadow of elevation level 1;
  - the rounded button prints `[gallery] Rounded FAB clicked`;
  - the disabled FAB prints nothing: if
    `[gallery] BUG: a disabled FAB was clicked` appears, input reached a
    disabled widget;
  - **Buttons** goes back to the family page and **Home** to the start-up
    scene; these two only navigate and print nothing.

The code on this page is the whole `onEnter()` of that scene:

```cpp
// src/scenes/widgets/FloatingActionButtonExamplePage.cpp
void FloatingActionButtonExamplePage::onEnter(void)
{
	using gallery::Entities;
	using gallery::logger;
	using Fab	= entities::FloatingActionButton;
	using Glyph = guillaume::components::Glyph;

	auto &registry = getComponentRegistry();

	beginPage("FloatingActionButton");

	// The four variants, at the default (Medium) size.
	{
		auto row = beginRow();
		Fab::Builder builder(registry, *row);
		Entities widgets;
		const std::vector<std::pair<std::string, Fab::Variant>> variants {
			{ "Surface", Fab::Variant::Surface },
			{ "Primary", Fab::Variant::Primary },
			{ "Secondary", Fab::Variant::Secondary },
			{ "Tertiary", Fab::Variant::Tertiary },
		};
		for (const auto &[label, variant]: variants) {
			const std::string name = label + " floating action button";
			widgets.push_back(builder.withAccessibilityLabel(name)
								  .makeFloatingActionButton(
									  row, "edit",
									  logger(label + " FAB clicked"),
									  variant, Fab::Size::Medium));
		}
		endRow(row, "Variant", widgets);
	}

	// The three sizes, in the Primary variant.
	{
		auto row = beginRow();
		Fab::Builder builder(registry, *row);
		Entities widgets;
		const std::vector<std::pair<std::string, Fab::Size>> sizes {
			{ "Small", Fab::Size::Small },
			{ "Medium", Fab::Size::Medium },
			{ "Large", Fab::Size::Large },
		};
		for (const auto &[label, size]: sizes) {
			const std::string name = label + " floating action button";
			widgets.push_back(builder.withAccessibilityLabel(name)
								  .makeFloatingActionButton(
									  row, "add",
									  logger(label + " FAB clicked"),
									  Fab::Variant::Primary, size));
		}
		endRow(row, "Size", widgets);
	}

	// Options: a lowered FAB, a disabled FAB, and one configured entirely
	// through the builder.
	{
		auto row = beginRow();
		Fab::Builder builder(registry, *row);
		Entities widgets;
		widgets.push_back(
			builder.withLowered(true)
				.withAccessibilityLabel("Lowered floating action button")
				.makeFloatingActionButton(
					row, "arrow_upward", logger("Lowered FAB clicked"),
					Fab::Variant::Surface, Fab::Size::Medium));
		widgets.push_back(
			builder.withDisabled(true)
				.withAccessibilityLabel("Disabled floating action button")
				.makeFloatingActionButton(
					row, "delete",
					logger("BUG: a disabled FAB was clicked"),
					Fab::Variant::Secondary, Fab::Size::Medium));
		widgets.push_back(builder.withIcon("palette")
							  .withIconStyle(Glyph::Style::Rounded)
							  .withVariant(Fab::Variant::Tertiary)
							  .withSize(Fab::Size::Large)
							  .withAccessibilityLabel("Palette")
							  .withOnClick(logger("Rounded FAB clicked"))
							  .registerEntity(row));
		endRow(row, "Option", widgets);
	}

	endPageWithBack("Buttons", [this]() {
		goToScene<gallery::ButtonsPage>();
	});
}
```

## See also

- [guillaume `floating_action_button.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/floating_action_button.hpp)
- [guillaume `fab_style.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/systems/fab_style.hpp)
- Per-widget page: [`extended-floating-action-button.md`](extended-floating-action-button.md)
- Per-widget page: [`floating-action-button-menu.md`](floating-action-button-menu.md)
- Family page: [`ButtonsPage`](../../src/scenes/gallery/ButtonsPage.cpp)
- Gallery page: [widget gallery](../../README.md#guillaume-the-widget-gallery)
