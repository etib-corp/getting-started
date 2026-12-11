# TextField

A `TextField` is a box the user types text into, with a label, optional icons,
a helper text and an error state. Use it for a name, an email, a search term or
a message; a `Search` is a text field shaped as a search bar, and a `Text` is
read-only.

## Minimal example

This is the `onEnter()` of `TextFieldExamplePage`, the scene this page
documents:

```cpp
// src/scenes/widgets/TextFieldExamplePage.cpp (excerpt)
#include <string>

#include <guillaume/theme.hpp>

#include <guillaume/entities/button.hpp>
#include <guillaume/entities/text_field.hpp>

namespace app::scenes::widgets
{
	namespace entities = guillaume::entities;

	using TextField = entities::TextField;

	void TextFieldExamplePage::onEnter(void)
	{
		auto &registry = getComponentRegistry();

		beginPage("TextField");

		// The smallest call: a variant, a label, a leading icon and a
		// supporting text. The callbacks print what the field does.
		{
			auto row = beginRow();
			TextField::Builder builder(registry, *row);
			auto filled =
				builder.makeTextField(row, TextField::Variant::Filled, "Name",
									  "person", "", "Click, then type", false);
			filled->setOnChange([](const std::string &text) {
				gallery::logger(std::string("Name: ") + text)();
			});
			filled->setOnFocus(gallery::logger("Name: focused"));
			filled->setOnBlur(gallery::logger("Name: blurred"));
			auto outlined = builder.makeTextField(
				row, TextField::Variant::Outlined, "Email", "", "mail", "",
				false, "someone@example.com");

			entities::Button::Builder buttonBuilder(registry, *row);
			gallery::Entities widgets { filled, outlined };
			widgets.push_back(buttonBuilder.makeButton(
				row, "Read text",
				[filled]() {
					gallery::logger(std::string("Name holds: ")
									+ filled->getText())();
				},
				entities::Button::Color::Tonal, entities::Button::Shape::Round,
				entities::Button::Size::Small, false));
			endRow(row, "TextField", widgets);
		}

		// with...() configures the same fields as makeTextField(), then
		// registerEntity() builds and registers the widget.
		{
			auto row = beginRow();
			TextField::Builder builder(registry, *row);
			auto field = builder.withVariant(TextField::Variant::Filled)
							 .withPlaceholder("Search")
							 .withLeadingIcon("search")
							 .withTrailingIcon("clear")
							 .withSupportingText("Type a name")
							 .withText("hello")
							 .registerEntity(row);
			endRow(row, "Builder options", { field });
		}

		// setErrorText() shows a message under the box in the error state;
		// setError() switches that state on and off.
		{
			auto row = beginRow();
			TextField::Builder builder(registry, *row);
			auto error =
				builder.makeTextField(row, TextField::Variant::Filled, "Age",
									  "", "error", "", true, "abc");
			error->setErrorText("Enter a number");
			auto code =
				builder.makeTextField(row, TextField::Variant::Outlined, "Code",
									  "", "", "We never share it", false);

			entities::Button::Builder buttonBuilder(registry, *row);
			gallery::Entities widgets { error, code };
			widgets.push_back(buttonBuilder.makeButton(
				row, "Toggle error",
				[code]() {
					code->setError(!code->isError());
					gallery::logger(std::string("Code: error=")
									+ (code->isError() ? "true" : "false"))();
				},
				entities::Button::Color::Tonal, entities::Button::Shape::Round,
				entities::Button::Size::Small, false));
			endRow(row, "Error", widgets);
		}

		// setText() replaces the typed text without calling the change
		// handler; setEditable(false) and setMultiline(true) change how the
		// field takes text.
		{
			auto row = beginRow();
			TextField::Builder builder(registry, *row);
			auto prefilled = builder.makeTextField(
				row, TextField::Variant::Filled, "Prefilled", "", "",
				"Replaced by setText()", false);
			prefilled->setText("already here");
			auto readOnly = builder.makeTextField(
				row, TextField::Variant::Filled, "Read only", "", "",
				"setEditable(false)", false, "fixed");
			readOnly->setEditable(false);
			auto multiline = builder.makeTextField(
				row, TextField::Variant::Outlined, "Message", "", "",
				"setMultiline(true)", false, "first line");
			multiline->setMultiline(true);
			endRow(row, "setText, setEditable, setMultiline",
				   { prefilled, readOnly, multiline });
		}

		endPageWithBack("Text page", [this]() {
			goToScene<gallery::TextPage>();
		});
	}

}	 // namespace app::scenes::widgets
```

## Filled and Outlined

`TextField::Variant` chooses one of two looks:

| Variant | Look | Use it |
| --- | --- | --- |
| `Filled` | A tinted box with a line at the bottom. | Inside a form, on a plain surface. |
| `Outlined` | A transparent box with a border all around. | On a busy background, or next to outlined buttons. |

The line or the border is 2 dp thick and in the primary color while the field
is focused, 1 dp otherwise, and in the error color in the error state. The box
is 56 dp high; 52 dp when dense with a label, 40 dp when dense without one. A
multiline field takes the height of its content.

The label is the placeholder: it sits in the place of the typed text while the
field is empty and unfocused, and floats above the text (`Filled`) or onto the
top border (`Outlined`) once the field is focused or holds text. The prefix and
suffix, such as a currency sign or a unit, only show while the label floats.

## The builder

`TextField::Builder` is constructed with the component registry and the entity
registry (the row that owns the field) and builds the widget with
`makeTextField()`:

| `makeTextField()` argument | Meaning |
| --- | --- |
| `parent` | The entity the field is attached to, usually the row. |
| `variant` | `Variant::Filled` or `Variant::Outlined`. |
| `placeholder` | The label text; empty builds no label. |
| `leadingIcon` | The glyph name of the icon before the input; empty adds none. |
| `trailingIcon` | The glyph name of the icon after the input; empty adds none. |
| `supportingText` | The helper text drawn under the box; empty adds none. |
| `error` | True to start in the error state. |
| `text` | The initial typed text; empty by default. |

The same fields can be set one at a time, then built with
`registerEntity(parent)`; see the "Builder options" row of the scene:

| Option | Meaning |
| --- | --- |
| `withVariant(variant)` | `Filled` or `Outlined`. |
| `withPlaceholder(text)` | The label text. |
| `withText(text)` | The text the field holds when created. |
| `withLeadingIcon(glyph)` | The icon before the input. |
| `withTrailingIcon(glyph)` | The icon after the input; the `"error"` icon replaces it in the error state. |
| `withSupportingText(text)` | The helper text under the box. |
| `withError(error)` | Whether the field starts in the error state. |
| `withPose(pose)` | The position and orientation of the box. |

The builder returns to its defaults after each widget, so one builder can build
a row of fields. The leading and trailing icons are fixed at creation: the
setters change the label, the text and the messages, not the icons.

## Callbacks and state

| Member | Effect |
| --- | --- |
| `setOnChange(handler)` | Called with the new text when the user edits it. `setText()` does not call it. |
| `setOnFocus(handler)` | Called when the field gains the focus. |
| `setOnBlur(handler)` | Called when the field loses the focus. |
| `setError(error)` / `isError()` | Put the field in or out of the error state, or read it. |
| `setErrorText(text)` | The message drawn under the box in the error state. Empty leaves the supporting text shown. |
| `setText(text)` / `getText()` | Replace the typed text, or read it. |
| `setEditable(editable)` / `isEditable()` | Allow or forbid typing. A field that is not editable keeps its normal look and can still take the focus. |
| `setMultiline(multiline)` / `isMultiline()` | Let the height of the box follow its content instead of staying fixed. |

The scene also uses `setPlaceholder()`. The same family has `setVariant()`,
`setSupportingText()`, `setPrefix()`, `setSuffix()`, `setDisabled()`,
`setDense()` and `setWidth()`, and the read-only checks `isFocused()`,
`isDisabled()` and `isLabelFloating()`.

The typed text lives in a child entity, the input. `getInputIdentifier()`
returns it, and `getText()` is the usual way to read it. In the error state the
line or border and the text under the box take the error color, the `"error"`
icon replaces the trailing icon, and the error text, when there is one,
replaces the supporting text.

## Where editing happens

The `TextField` itself does not read the keyboard. Two systems under
`headers/guillaume/systems/` edit any entity that has a `Text` and a `Focus`
component, and `systems::TextField` hands them the focused input:

- `KeyboardControl`, in the Event phase, applies the editing keys: Left and
  Right move the cursor by one character, Home and End move it to the start or
  the end, and Delete and Backspace remove the character after or before the
  cursor.
- `TextInput`, also in the Event phase, inserts the characters committed by the
  keyboard or the input method at the cursor.

`systems::TextField` gives the input child a `Focus` component while the field
is focused, editable and enabled, and calls `setOnChange()` when it sees that
the typed text differs from the one it knew. That is why `setText()` does not
trigger the handler: only an edit by the user does.

## In-app example

- Scene: `TextFieldExamplePage` in
  `src/scenes/widgets/TextFieldExamplePage.cpp`.
- By tap: **Home** -> **Widget gallery** -> **Text** -> **TextField page**.
- By name: `GETTING_STARTED_WIDGET=text-field ./build/bin/getting_started`.
- Interactions:
  - Typing in the **Name** field prints `[gallery] Name: <text>` on every
    edit; focusing it prints `[gallery] Name: focused`, leaving it prints
    `[gallery] Name: blurred`.
  - **Read text** prints `[gallery] Name holds: <text>` with the current
    content of the field.
  - **Toggle error** switches the **Code** field in and out of the error state
    and prints `[gallery] Code: error=<true|false>`; its trailing icon becomes
    the error icon and the supporting text turns to the error color.
  - The rows show a filled and an outlined field, the builder options, an
    error with a message and a toggle, and a prefilled, a read-only and a
    multiline field.
  - **Text page** returns to the family page, and **Home** to the start-up
    scene.

To see it without a person closing the window:

```sh
GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=text-field ./build/bin/getting_started
```

## See also

- [guillaume `text_field.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/text_field.hpp)
- [guillaume `components/text_field.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/text_field.hpp)
- [guillaume `systems/keyboard_control.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/systems/keyboard_control.hpp)
- [guillaume `systems/text_input.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/systems/text_input.hpp)
- Family page: [`TextPage`](../../src/scenes/gallery/TextPage.cpp)
- Gallery page: [widget gallery](../../README.md#guillaume-the-widget-gallery)
