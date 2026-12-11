# FloatingActionButtonMenu

A speed dial: a floating action button (FAB) trigger that opens a column of
action buttons above it, each with an optional label.

## Minimal example

```cpp
// src/scenes/widgets/FloatingActionButtonMenuExamplePage.cpp (excerpt)
#include <guillaume/entities/floating_action_button_menu.hpp>

entities::FloatingActionButtonMenu::Builder builder(registry, *row);
auto menu = builder.addAction("mail", "Mail", gallery::logger("FAB menu: mail"))
                .addAction("chat", "Chat", gallery::logger("FAB menu: chat"))
                .addAction("call", "Call", gallery::logger("FAB menu: call"))
                .makeFloatingActionButtonMenu(row, "add");
```

The call order matters: `addAction()` appends one action to the builder, and
`makeFloatingActionButtonMenu(parent, triggerGlyph)` builds the menu from the
actions added so far. The first argument is the entity that owns the menu,
usually the row or view it sits in; the second is the glyph of the trigger
while the menu is closed.

`addAction(iconGlyph, label, handler)` adds an action with a label beside its
icon. `addAction(iconGlyph, handler)` adds an icon-only action. Both overloads
keep the actions in the order they were added; the menu stacks them above the
trigger, in that order.

The menu starts closed, showing only its trigger, a medium primary
`FloatingActionButton`. Clicking the trigger opens or closes it: while open,
the trigger shows the close glyph and the actions appear as small surface
`FloatingActionButton`s, or as `ExtendedFloatingActionButton`s when they have
a label. `setOnStateChange(handler)` receives the new open state after every
change, whether it comes from the trigger or from `open()`, `close()` or
`toggle()`. Choosing an action closes the menu first, then calls the action's
handler, so the handler can reopen the menu.

## Options

- `withIcon(glyph)` sets the trigger icon from the builder.
  `makeFloatingActionButtonMenu(parent, triggerGlyph)` sets the same value;
  use `withIcon()` with `registerEntity()` instead, because the argument of
  `makeFloatingActionButtonMenu()` wins over an earlier `withIcon()`.
- `withAccessibilityLabel(text)` sets the label read by assistive technology
  for the trigger. The open state is exposed as expanded.

## Not a Menu, not a row of FABs

A `Menu` is a pop-up list of items anchored to another widget, such as a
button, and positioned with `setAnchor()`. A `FloatingActionButtonMenu` is a
standalone speed dial: its trigger belongs to the menu, is part of the layout,
and is the only button visible until the user opens it.

A row of floating action buttons shows every button at once. A
`FloatingActionButtonMenu` hides its actions until they are needed and owns
their buttons, so the trigger and the actions move and lay out together.

## In-app example

- Scene: `FloatingActionButtonMenuExamplePage` in
  `src/scenes/widgets/FloatingActionButtonMenuExamplePage.cpp`.
- By tap: **Home** -> **Widget gallery** -> **Buttons** ->
  **FloatingActionButtonMenu page**.
- By name:
  `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=floating-action-button-menu ./build/bin/getting_started`.
- Interactions:
  - Click the `add` trigger: the three labelled actions appear and
    `[gallery] FAB menu opened` is printed. Click it again to hide them;
    `[gallery] FAB menu closed` is printed.
  - Click **Mail**, **Chat** or **Call**: the menu closes, then the action
    runs. The output is `[gallery] FAB menu closed` followed by
    `[gallery] FAB menu: mail`, `[gallery] FAB menu: chat` or
    `[gallery] FAB menu: call`.
  - The second row opens with the `more_vert` trigger. **Archive** prints
    `[gallery] FAB menu: archive`; the delete action has no label and shows
    only its icon, and prints `[gallery] FAB menu: delete`.
  - **Buttons page** returns to the family page.

```cpp
void FloatingActionButtonMenuExamplePage::onEnter(void)
	{
		using Menu	   = entities::FloatingActionButtonMenu;
		auto &registry = getComponentRegistry();

		beginPage("FloatingActionButtonMenu");

		// The smallest menu: three labelled actions above the trigger.
		{
			auto row = beginRow();
			Menu::Builder builder(registry, *row);
			auto menu = builder
							.addAction("mail", "Mail",
									   gallery::logger("FAB menu: mail"))
							.addAction("chat", "Chat",
									   gallery::logger("FAB menu: chat"))
							.addAction("call", "Call",
									   gallery::logger("FAB menu: call"))
							.makeFloatingActionButtonMenu(row, "add");
			menu->setOnStateChange([](bool open) {
				gallery::logger(open ? "FAB menu opened" : "FAB menu closed")();
			});
			endRow(row, "Actions", { menu });
		}

		// The options: the trigger icon when the builder registers the menu
		// itself, and the accessibility label of the trigger. The second
		// action has no label, so it is icon-only.
		{
			auto row = beginRow();
			Menu::Builder builder(registry, *row);
			auto menu =
				builder
					.addAction("archive", "Archive",
							   gallery::logger("FAB menu: archive"))
					.addAction("delete", gallery::logger("FAB menu: delete"))
					.withIcon("more_vert")
					.withAccessibilityLabel("More actions")
					.registerEntity(row);
			endRow(row, "withIcon / withAccessibilityLabel", { menu });
		}

		endPageWithBack("Buttons page", [this]() {
			goToScene<gallery::ButtonsPage>();
		});
	}
```

## See also

- [guillaume `floating_action_button_menu.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/floating_action_button_menu.hpp)
- Family page: [`ButtonsPage`](../../src/scenes/gallery/ButtonsPage.cpp)
- Gallery page: [widget gallery](../../README.md#guillaume-the-widget-gallery)
