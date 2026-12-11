# Search

A `Search` is a text field shaped for a query: a leading icon, an editable
query with a placeholder, and a clear button that appears while the query is
not empty. Use it for a search bar; use a `TextField` for a labelled field in a
form, with helper text and an error state.

## Minimal example

This is the `onEnter()` of `SearchExamplePage`, the scene this page documents:

```cpp
// src/scenes/widgets/SearchExamplePage.cpp (excerpt)
#include <string>

#include <guillaume/theme.hpp>

#include <guillaume/entities/button.hpp>
#include <guillaume/entities/search.hpp>

#include <utility/graphic/pose.hpp>

namespace app::scenes::widgets
{
	namespace entities = guillaume::entities;

	using Search = entities::Search;

	void SearchExamplePage::onEnter(void)
	{
		auto &registry = getComponentRegistry();

		beginPage("Search");

		// A SearchBar: a pill with the leading icon. It starts with a query,
		// so the clear button is visible; both icons print their press.
		{
			auto row = beginRow();
			Search::Builder builder(registry, *row);
			auto bar = builder.makeSearch(row, Search::Variant::SearchBar,
										  "Search the gallery", "gallery");
			bar->setOnIconPress(gallery::logger("Search icon pressed"));
			bar->setOnClearIconPress(gallery::logger("Search cleared"));
			endRow(row, "SearchBar", { bar });
		}

		// FullScreen: the same field, 72 dp high, with a divider under it.
		{
			auto row = beginRow();
			Search::Builder builder(registry, *row);
			auto view = builder.makeSearch(row, Search::Variant::FullScreen,
										   "Search messages");
			view->setOnIconPress(
				gallery::logger("Full screen search icon pressed"));
			view->setOnClearIconPress(
				gallery::logger("Full screen search cleared"));
			endRow(row, "FullScreen", { view });
		}

		// setPlaceholder() replaces the hint and setTrailingIcon() adds an
		// icon whose press is handled by the function given with it.
		{
			auto row = beginRow();
			Search::Builder builder(registry, *row);
			auto search = builder.makeSearch(row, Search::Variant::SearchBar,
											 "Search files");
			search->setPlaceholder("Search the application");
			search->setTrailingIcon("mic",
									gallery::logger("Microphone pressed"));
			endRow(row, "setPlaceholder, setTrailingIcon", { search });
		}

		// setText() replaces the query, clear() empties it and calls the
		// clear handler, and setLoading() puts the loading glyph in place of
		// the clear button. The buttons show each change.
		{
			auto row = beginRow();
			Search::Builder builder(registry, *row);
			auto search = builder.makeSearch(row, Search::Variant::SearchBar,
											 "Search", "typing");
			search->setOnClearIconPress(gallery::logger("Search cleared"));

			entities::Button::Builder buttonBuilder(registry, *row);
			gallery::Entities widgets { search };
			widgets.push_back(buttonBuilder.makeButton(
				row, "Set text",
				[search]() {
					search->setText("set by setText()");
					gallery::logger(std::string("Search text: ")
									+ search->getText())();
				},
				entities::Button::Color::Tonal, entities::Button::Shape::Round,
				entities::Button::Size::Small, false));
			widgets.push_back(buttonBuilder.makeButton(
				row, "Clear",
				[search]() {
					search->clear();
				},
				entities::Button::Color::Tonal, entities::Button::Shape::Round,
				entities::Button::Size::Small, false));
			widgets.push_back(buttonBuilder.makeButton(
				row, "Toggle loading",
				[search]() {
					search->setLoading(!search->isLoading());
					gallery::logger(
						std::string("Search loading=")
						+ (search->isLoading() ? "true" : "false"))();
				},
				entities::Button::Color::Tonal, entities::Button::Shape::Round,
				entities::Button::Size::Small, false));
			endRow(row, "setText, clear, setLoading", widgets);
		}

		// with...() configures the same field as makeSearch(), then
		// registerEntity() builds and registers it.
		{
			auto row = beginRow();
			Search::Builder builder(registry, *row);
			auto search = builder.withVariant(Search::Variant::SearchBar)
							  .withPlaceholder("Search everywhere")
							  .withText("demo")
							  .withPose(utility::graphic::PoseF())
							  .registerEntity(row);
			endRow(row, "Builder options", { search });
		}

		endPageWithBack("Text page", [this]() {
			goToScene<gallery::TextPage>();
		});
	}

}	 // namespace app::scenes::widgets
```

## The variants

`Search::Variant` chooses one of two looks:

| Variant | Look | Use it |
| --- | --- | --- |
| `SearchBar` | A pill, 56 dp high, with rounded corners. | In a top bar or above a list, next to other controls. |
| `FullScreen` | A square-cornered field, 72 dp high, with a divider line under it. | At the top of a search screen or an overlay. |
| `View` | Another name for `FullScreen`. | When the name of the surrounding design is "view". |

The height, the shape, the divider, the fill color, the padding and the
spacing are applied by `systems::Search` every frame, so a value written by
hand is replaced on the next pass; use `setVariant()` to change the look. The
width is the fixed width of the surface configuration, 360 dp by default.

## The builder

`Search::Builder` is constructed with the component registry and the entity
registry (the row that owns the field) and builds the widget with
`makeSearch()`:

| `makeSearch()` argument | Meaning |
| --- | --- |
| `parent` | The entity the field is attached to, usually the row. |
| `variant` | `Variant::SearchBar` or `Variant::FullScreen`. |
| `placeholder` | The hint shown while the query is empty; also the accessible name of the field. |
| `text` | The query the field starts with; empty by default. |

The same fields can be set one at a time, then built with
`registerEntity(parent)`; see the "Builder options" row of the scene:

| Option | Meaning |
| --- | --- |
| `withVariant(variant)` | `SearchBar` or `FullScreen`. |
| `withPlaceholder(text)` | The hint shown while the query is empty. |
| `withText(text)` | The query the field starts with. |
| `withPose(pose)` | The position and orientation of the box. |

The builder returns to its defaults after each widget: `SearchBar`, an empty
placeholder, an empty query, a default pose, 360 dp wide and 56 dp high.

## Callbacks and state

| Member | Effect |
| --- | --- |
| `setOnIconPress(handler)` | Called when the user presses the leading icon. |
| `setOnClearIconPress(handler)` | Called after the clear button, or `clear()`, emptied the query. |
| `setTrailingIcon(glyph, onPress)` | Add, bring back or hide a trailing icon. An empty glyph hides it: it leaves the layout and stops accepting input. `onPress` is called when the icon is pressed. |
| `setPlaceholder(text)` | Replace the hint shown while the query is empty. |
| `setText(text)` / `getText()` | Replace or read the query. `setText()` calls no handler. |
| `clear()` | Empty the query, then call the clear handler. |
| `setLoading(loading)` / `isLoading()` | Show the loading glyph in place of the clear button, or read the flag. |
| `setIcon(glyph)` | Change the leading icon; `"search"` by default. |
| `setElevation(level)` | Set the elevation of the box. The field starts at level 0 and the builder does not expose elevation. |
| `show()` / `hide()`, `open()` / `close()` | Change the overlay state of the field; both variants are inline and are laid out by their parent. |

The user edits the query child of the field directly, and the widget has no
handler called when the query changes: read the query with `getText()`, or
watch it from the button that reads it, as the scene does. Only an edit by the
user changes the query; `setText()` writes it without calling a handler.

The clear button shows while the query is not empty and the field is not
loading. While loading, the `"progress_activity"` glyph takes the place of the
clear button. The trailing icon shows only while it has a glyph.

## Search or TextField?

Both enter text and share the editing systems, but they are drawn for
different jobs:

| | `Search` | `TextField` |
| --- | --- | --- |
| Shape | Search bar, 56 dp, or full-screen view, 72 dp. | Filled or outlined box, 56 dp; 52 or 40 dp when dense. |
| Leading icon | `"search"` by default, press handler. | Optional, fixed at creation. |
| Clear button | Built in, shown while there is a query. | None; add a trailing icon yourself. |
| Loading | Built in, replaces the clear button. | None. |
| Label, helper and error | No label or helper text; the placeholder is the label. | Label, supporting text, error text and error state. |
| Focus and change handlers | No change handler. | `setOnChange()`, `setOnFocus()` and `setOnBlur()`. |

Choose `Search` when the field is the entry point of a search, with the Paper
search bar or full-screen look. Choose `TextField` when the value is part of a
form and needs a label, a helper text or validation.

## In-app example

- Scene: `SearchExamplePage` in
  `src/scenes/widgets/SearchExamplePage.cpp`.
- By tap: **Home** -> **Widget gallery** -> **Text** -> **Search page**.
- By name: `GETTING_STARTED_WIDGET=search ./build/bin/getting_started`.
- Interactions:
  - Pressing the leading icon of the **SearchBar** prints
    `[gallery] Search icon pressed`; pressing its clear button empties the
    query and prints `[gallery] Search cleared`.
  - Pressing the leading icon of the **FullScreen** field prints
    `[gallery] Full screen search icon pressed`; its clear button prints
    `[gallery] Full screen search cleared`.
  - Pressing the microphone on the third field prints
    `[gallery] Microphone pressed`.
  - **Set text** replaces the query with `set by setText()` and prints
    `[gallery] Search text: set by setText()`.
  - **Clear** empties the query and prints `[gallery] Search cleared`.
  - **Toggle loading** swaps the clear button for the loading glyph and prints
    `[gallery] Search loading=true` or `[gallery] Search loading=false`.
  - Typing in a field changes the query but prints nothing: a `Search` has no
    change handler.
  - The rows show both variants, a placeholder and a trailing icon set after
    creation, the setters driven by buttons, and the `with...()` options.
  - **Text page** returns to the family page, and **Home** to the start-up
    scene.

To see it without a person closing the window:

```sh
GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=search ./build/bin/getting_started
```

## See also

- [guillaume `search.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/search.hpp)
- [guillaume `components/search.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/search.hpp)
- [guillaume `systems/search.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/systems/search.hpp)
- [guillaume `text_field.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/text_field.hpp)
- Family page: [`TextPage`](../../src/scenes/gallery/TextPage.cpp)
- Gallery page: [widget gallery](../../README.md#guillaume-the-widget-gallery)
