# Switch

A `Switch` sets an option that takes effect immediately: one click flips it
and the change is applied at once. Use it for a setting such as Wi-Fi or
notifications. Use a `Checkbox` instead when the value belongs to a form that
is submitted later.

## Minimal example

```cpp
// src/scenes/widgets/SwitchExamplePage.cpp (excerpt)
#include <guillaume/entities/switch.hpp>

// ...
auto onChange = [](bool on) {
	gallery::logger(std::string("Switch: ")
					+ (on ? "on" : "off"))();
};

auto off = builder.makeSwitch(row, Switch::Variant::Enabled, false,
							  "", "Off");
off->setOnValueChange(onChange);
```

[`makeSwitch()`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/switch.hpp#L201)
takes the entity that owns the switch, then four positional arguments:

| Argument | Meaning |
| --- | --- |
| `variant` | `Switch::Variant::Enabled`, `Disabled` or `WithIcon` |
| `checked` | `true` to start on, `false` to start off |
| `iconGlyph` | Material Symbols name of the thumb icon, or `""` for none |
| `label` | text drawn to the right of the track, or `""` for none |

The label is also the accessibility label and is drawn outside the track's
bound, so a parent layout does not reserve room for it.

### Variants

| Variant | Draws | Reacts to input |
| --- | --- | --- |
| `Enabled` | the track and thumb, without a thumb icon | yes |
| `WithIcon` | the same, with `iconGlyph` drawn on the thumb | yes |
| `Disabled` | a dimmed track, without a thumb icon | no |

`WithIcon` is meant to carry a glyph: with an empty `iconGlyph` the switch
still toggles, but its thumb has no icon. `Enabled` and `Disabled` ignore the
glyph and colour the icon child transparent.

### Builder options

`makeSwitch()` writes its four arguments on the builder and then registers the
result, which resets the builder. The same fields are available one at a time
for a switch configured over several statements:

| Call | Sets |
| --- | --- |
| `withVariant(variant)` | `Enabled`, `Disabled` or `WithIcon` |
| `withChecked(checked)` | whether the switch starts on |
| `withIcon(iconGlyph)` | the Material Symbols name of the thumb icon |
| `withLabel(label)` | the label text and accessibility label |
| `withPose(pose)` | the pose of the track's top-left corner |

[`setOnValueChange(bool)`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/switch.hpp#L285)
records the handler called after the user flips the switch. `setChecked()`
changes the state without calling it; `toggle()` changes the state and calls
it, as a user click would.

## In-app example

`SwitchExamplePage` in
[`src/scenes/widgets/SwitchExamplePage.cpp`](../../src/scenes/widgets/SwitchExamplePage.cpp)
is the code this page documents. Its whole `onEnter()`:

```cpp
// src/scenes/widgets/SwitchExamplePage.cpp
void SwitchExamplePage::onEnter(void)
{
	using Switch   = entities::Switch;
	auto &registry = getComponentRegistry();

	beginPage("Switch");

	// The four variants. Every switch that reacts to input prints the
	// state it switched to; the disabled one ignores the click.
	{
		auto row = beginRow();
		Switch::Builder builder(registry, *row);
		gallery::Entities widgets;
		auto onChange = [](bool on) {
			gallery::logger(std::string("Switch: ")
							+ (on ? "on" : "off"))();
		};

		auto off = builder.makeSwitch(row, Switch::Variant::Enabled, false,
									  "", "Off");
		off->setOnValueChange(onChange);
		widgets.push_back(off);

		auto on = builder.makeSwitch(row, Switch::Variant::Enabled, true,
									 "", "On");
		on->setOnValueChange(onChange);
		widgets.push_back(on);

		auto withIcon = builder.makeSwitch(row, Switch::Variant::WithIcon,
										   true, "check", "With icon");
		withIcon->setOnValueChange(onChange);
		widgets.push_back(withIcon);

		widgets.push_back(builder.makeSwitch(row, Switch::Variant::Disabled,
											 true, "", "Disabled"));
		endRow(row, "Switch", widgets);
	}

	endPageWithBack("Selection", [this]() {
		goToScene<gallery::SelectionPage>();
	});
}
```

- **By tap**: **Home** -> **Widget gallery** -> **Selection** -> **Switch
  page**. The family page shows the same four switches plus the **Switch
  page** button under them.
- **By name**: `GETTING_STARTED_WIDGET=switch ./build/bin/getting_started`.
  To check the page without closing the window:
  `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=switch ./build/bin/getting_started`.
- **Interactions**:
  - **Off** starts off. A click turns it on and prints
    `[gallery] Switch: on`.
  - **On** starts on. A click turns it off and prints
    `[gallery] Switch: off`.
  - **With icon** starts on and draws the `check` glyph on its thumb. A click
    behaves like **On** and prints the same line.
  - **Disabled** is dimmed, does not move and prints nothing.
  - **Selection** returns to the family page and **Home** to the start scene;
    neither prints a `[gallery]` line.

## See also

- [guillaume `switch.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/switch.hpp)
- Family page:
  [`SelectionPage.cpp`](../../src/scenes/gallery/SelectionPage.cpp)
- Gallery page: [widget gallery](../../README.md#guillaume-the-widget-gallery)
- Index: [getting-started index](README.md)
