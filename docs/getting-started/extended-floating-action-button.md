# ExtendedFloatingActionButton

An `ExtendedFloatingActionButton` (extended FAB) is a raised, wide button that
shows an icon and a text label, and whose label can collapse to leave the icon
alone. It is the labelled form of the `FloatingActionButton`: use it for the
one prominent action of a screen when the icon alone would not name the action,
such as compose or write.

## FAB, extended FAB, or FAB menu?

- [`FloatingActionButton`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/floating_action_button.hpp)
  is the square button with an icon only. Use it for an action the icon already
  names, such as edit. Its page is
  [`floating-action-button.md`](floating-action-button.md).
- [`ExtendedFloatingActionButton`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/extended_floating_action_button.hpp)
  adds a label, so the action can be read, and lets the label collapse when
  space is tight.
- [`FloatingActionButtonMenu`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/floating_action_button_menu.hpp)
  opens several actions from one FAB. Use it when the one button stands for a
  small set of related actions. Its page is
  [`floating-action-button-menu.md`](floating-action-button-menu.md).

## Minimal example

```cpp
// src/scenes/widgets/ExtendedFloatingActionButtonExamplePage.cpp (excerpt)
#include <guillaume/entities/extended_floating_action_button.hpp>

using ExtendedFab = entities::ExtendedFloatingActionButton;

ExtendedFab::Builder builder(registry, *row);
auto compose = builder.withIcon("edit")
	.withAccessibilityLabel("Compose a message")
	.makeExtendedFloatingActionButton(row, "Compose", {});
auto *composePointer = compose.get();
compose->setOnClick([composePointer]() {
	composePointer->setExtended(!composePointer->isExtended());
	logger(composePointer->isExtended() ? "Compose FAB extended"
									   : "Compose FAB collapsed")();
});
```

The builder writes the widget into the two registries it was constructed with,
and `makeExtendedFloatingActionButton()` registers the result under `parent`
and resets the builder, so the next widget starts from the defaults.
`logger()` is the gallery helper that returns a handler printing
`[gallery] <message>` (see [`Page.cpp`](../../src/scenes/gallery/Page.cpp));
any `std::function<void(void)>` goes there.

## Collapsed and extended

The extended FAB has two states:

- **extended**, the state of a new widget: the icon and the label sit in a wide
  container whose height is the size preset;
- **collapsed**: the label is painted transparent and the container shrinks to
  a square as wide as it is high, leaving the icon.

`setExtended(true)` and `setExtended(false)` switch between them and restyle at
once, and `isExtended()` returns the current state. The label child is not
removed when collapsed, so expanding again reuses it; a FAB whose label text is
empty is drawn collapsed even when it is extended.

The scene toggles a FAB from its own click handler: the handler calls
`setExtended(!isExtended())`, which is all a collapse button needs. It captures
a **raw pointer** to the FAB rather than a `std::shared_ptr`: the FAB owns the
handler, so a shared pointer captured by the handler would keep the FAB alive
from inside itself. The raw pointer is valid because the FAB owns its handler:
both live as long as the row that holds the FAB.

## Variants and sizes

Four color variants, in the order the scene builds them:

| Variant | Container | Icon and label |
| --- | --- | --- |
| `ExtendedFab::Variant::Surface` | the surface color, tinted for elevation level 3 (level 1 when lowered) | primary |
| `ExtendedFab::Variant::Primary` | the primary container color | on-primary-container |
| `ExtendedFab::Variant::Secondary` | the secondary container color | on-secondary-container |
| `ExtendedFab::Variant::Tertiary` | the tertiary container color | on-tertiary-container |

Three sizes set the container height and the icon together:
`ExtendedFab::Size::Small` (40 dp container, 24 dp icon), `Size::Medium` (the
default, 56 dp and 24 dp) and `Size::Large` (96 dp and 36 dp). The corner
radius follows the theme shape of the size. The container height, the corner
radius and the icon size are written each frame from the size component, so
setting the `Bound` by hand is overwritten. `setCustomSize()` replaces the
height, and the width of a collapsed FAB with it, while the icon keeps the size
preset; the corner radius becomes the custom size divided by 3.5.

## Options

Set an option with a `with...` method before
`makeExtendedFloatingActionButton()` or `registerEntity()`:

| Method | Effect |
| --- | --- |
| `withIcon()` | the glyph name of the icon shown before the label; empty for no icon |
| `withIconStyle()` | `Glyph::Style::Outlined` (default), `Rounded` or `Sharp` |
| `withLabel()` | the label text (`makeExtendedFloatingActionButton()` sets it too) |
| `withVariant()` | one of the four variants (`makeExtendedFloatingActionButton()` sets it too) |
| `withSize()` | `Small`, `Medium` or `Large` (`makeExtendedFloatingActionButton()` sets it too) |
| `withLowered()` | the button rests at elevation level 1 instead of 3, and `Variant::Surface` takes the matching surface tone |
| `withDisabled()` | the FAB ignores input and is drawn flat in the disabled colors |
| `withAccessibilityLabel()` | the name read by assistive technology; when empty, the label text is used |
| `withOnClick()` | the handler called on a user click (`makeExtendedFloatingActionButton()` sets it too) |

The defaults are: no icon, `Glyph::Style::Outlined`, no label, no click
handler, `Variant::Primary`, `Size::Medium`, elevated, not lowered, enabled,
extended, and an empty accessibility label.

After creation, the same options have a setter that restyles at once:
`setVariant()`, `setSize()`, `setCustomSize()`, `setExtended()`, `setLowered()`,
`setDisabled()` and `setMode()`. `setMode(ExtendedFab::Mode::Elevated)` is the
default and `setMode(ExtendedFab::Mode::Flat)` removes the shadow: a visible,
enabled FAB rests at level 3, and an elevated one rises one level while
hovered; a disabled or hidden FAB has no shadow.

## Accessibility

The label text is also the name read by assistive technology, so an extended
FAB is named without any extra call. Call `withAccessibilityLabel()` when the
name should differ from the visible label, for example a short label in a menu
with a longer spoken name. A collapsed FAB keeps the label child, so its name
survives the collapse.

## In-app example

- Scene: `ExtendedFloatingActionButtonExamplePage` in
  [`src/scenes/widgets/ExtendedFloatingActionButtonExamplePage.cpp`](../../src/scenes/widgets/ExtendedFloatingActionButtonExamplePage.cpp).
- By tap: **Home** -> **Widget gallery** -> **Buttons** -> **ExtendedFloatingActionButton
  page**.
- By name: `GETTING_STARTED_WIDGET=extended-floating-action-button ./build/bin/getting_started`.
- For a fixed number of frames, without closing the window:
  `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=extended-floating-action-button ./build/bin/getting_started`.
- Interactions:
  - clicking **Compose** toggles it and prints `[gallery] Compose FAB
    collapsed` or `[gallery] Compose FAB extended`, as the container shrinks to
    the icon or grows back around the icon and label;
  - the two states print `[gallery] Collapsed FAB clicked` and
    `[gallery] Extended FAB clicked`;
  - the four variants print `[gallery] <Variant> FAB clicked`, for example
    `[gallery] Primary FAB clicked`;
  - the three sizes print `[gallery] <Size> FAB clicked`, for example
    `[gallery] Large FAB clicked`;
  - the lowered FAB prints `[gallery] Lowered FAB clicked` and keeps the
    weaker shadow of elevation level 1;
  - the label-only FAB prints `[gallery] Label only FAB clicked` and shows no
    icon;
  - the rounded button prints `[gallery] Rounded FAB clicked`;
  - the disabled FAB prints nothing: if
    `[gallery] BUG: a disabled FAB was clicked` appears, input reached a
    disabled widget;
  - **Buttons** goes back to the family page and **Home** to the start-up
    scene; these two only navigate and print nothing.

The code on this page is the whole `onEnter()` of that scene:

```cpp
// src/scenes/widgets/ExtendedFloatingActionButtonExamplePage.cpp
void ExtendedFloatingActionButtonExamplePage::onEnter(void)
{
	using gallery::Entities;
	using gallery::logger;
	using ExtendedFab = entities::ExtendedFloatingActionButton;
	using Glyph		  = guillaume::components::Glyph;

	auto &registry = getComponentRegistry();

	beginPage("ExtendedFloatingActionButton");

	// One FAB, collapsed and extended by its own click handler. The
	// handler captures the raw pointer: a shared_ptr would make the FAB
	// own a callback that owns the FAB.
	{
		auto row = beginRow();
		ExtendedFab::Builder builder(registry, *row);
		auto compose =
			builder.withIcon("edit")
				.withAccessibilityLabel("Compose a message")
				.makeExtendedFloatingActionButton(row, "Compose", {});
		auto *composePointer = compose.get();
		compose->setOnClick([composePointer]() {
			composePointer->setExtended(!composePointer->isExtended());
			logger(composePointer->isExtended()
					   ? "Compose FAB extended"
					   : "Compose FAB collapsed")();
		});
		endRow(row, "Toggle", { compose });
	}

	// The two states side by side: collapsed paints the label transparent
	// and shrinks the container to a square, extended shows both.
	{
		auto row = beginRow();
		ExtendedFab::Builder builder(registry, *row);
		auto collapsed =
			builder.withIcon("edit").makeExtendedFloatingActionButton(
				row, "Edit", logger("Collapsed FAB clicked"));
		collapsed->setExtended(false);
		Entities widgets {
			collapsed,
			builder.withIcon("edit").makeExtendedFloatingActionButton(
				row, "Edit", logger("Extended FAB clicked")),
		};
		endRow(row, "State", widgets);
	}

	// The four color variants, extended.
	{
		auto row = beginRow();
		ExtendedFab::Builder builder(registry, *row);
		Entities widgets;
		const std::vector<std::pair<std::string, ExtendedFab::Variant>>
			variants {
				{ "Surface", ExtendedFab::Variant::Surface },
				{ "Primary", ExtendedFab::Variant::Primary },
				{ "Secondary", ExtendedFab::Variant::Secondary },
				{ "Tertiary", ExtendedFab::Variant::Tertiary },
			};
		for (const auto &[label, variant]: variants) {
			widgets.push_back(
				builder.withIcon("edit")
					.withVariant(variant)
					.makeExtendedFloatingActionButton(
						row, label, logger(label + " FAB clicked")));
		}
		endRow(row, "Variant", widgets);
	}

	// The three sizes, in the Primary variant.
	{
		auto row = beginRow();
		ExtendedFab::Builder builder(registry, *row);
		Entities widgets;
		const std::vector<std::pair<std::string, ExtendedFab::Size>> sizes {
			{ "Small", ExtendedFab::Size::Small },
			{ "Medium", ExtendedFab::Size::Medium },
			{ "Large", ExtendedFab::Size::Large },
		};
		for (const auto &[label, size]: sizes) {
			widgets.push_back(
				builder.withIcon("edit")
					.withSize(size)
					.makeExtendedFloatingActionButton(
						row, label, logger(label + " FAB clicked")));
		}
		endRow(row, "Size", widgets);
	}

	// Options: a lowered FAB, a disabled FAB, a FAB without an icon, and
	// one configured entirely through the builder.
	{
		auto row = beginRow();
		ExtendedFab::Builder builder(registry, *row);
		Entities widgets;
		widgets.push_back(
			builder.withIcon("arrow_upward")
				.withLowered(true)
				.makeExtendedFloatingActionButton(
					row, "Lowered", logger("Lowered FAB clicked")));
		widgets.push_back(
			builder.withIcon("delete")
				.withDisabled(true)
				.makeExtendedFloatingActionButton(
					row, "Disabled",
					logger("BUG: a disabled FAB was clicked")));
		widgets.push_back(builder.makeExtendedFloatingActionButton(
			row, "Label only", logger("Label only FAB clicked")));
		widgets.push_back(builder.withIcon("palette")
							  .withIconStyle(Glyph::Style::Rounded)
							  .withLabel("Palette")
							  .withVariant(ExtendedFab::Variant::Tertiary)
							  .withSize(ExtendedFab::Size::Large)
							  .withAccessibilityLabel("Open the palette")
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

- [guillaume `extended_floating_action_button.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/extended_floating_action_button.hpp)
- [guillaume `components/extended_floating_action_button.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/extended_floating_action_button.hpp)
- [guillaume `fab_style.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/systems/fab_style.hpp)
- Per-widget page: [`floating-action-button.md`](floating-action-button.md)
- Per-widget page: [`floating-action-button-menu.md`](floating-action-button-menu.md)
- Family page: [`ButtonsPage`](../../src/scenes/gallery/ButtonsPage.cpp)
- Gallery page: [widget gallery](../../README.md#guillaume-the-widget-gallery)
