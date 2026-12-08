/*
 Copyright (c) 2026 ETIB Corporation

 Permission is hereby granted, free of charge, to any person obtaining a copy of
 this software and associated documentation files (the "Software"), to deal in
 the Software without restriction, including without limitation the rights to
 use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies
 of the Software, and to permit persons to whom the Software is furnished to do
 so, subject to the following conditions:

 The above copyright notice and this permission notice shall be included in all
 copies or substantial portions of the Software.

 THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 SOFTWARE.
 */

/**
 * @file
 * @brief The Button example page: color styles, disabled, icon and toggle.
 */

#include "scenes/widgets/WidgetExamples.hpp"

#include <string>
#include <utility>
#include <vector>

#include <guillaume/entities/button.hpp>

namespace app::scenes::widgets
{
	namespace entities = guillaume::entities;

	using gallery::Entities;
	using gallery::logger;

	void ButtonExamplePage::onEnter(void)
	{
		using Button   = entities::Button;
		auto &registry = getComponentRegistry();

		beginPage("Button");

		// The smallest button: a label, a color, a shape, a size and the
		// handler called on a user click.
		{
			auto row = beginRow();
			Button::Builder builder(registry, *row);
			Entities widgets;
			widgets.push_back(builder.makeButton(
				row, "Smallest", logger("Smallest button clicked"),
				Button::Color::Text, Button::Shape::Round,
				Button::Size::ExtraSmall, false));
			endRow(row, "Smallest", widgets);
		}

		// One button per color style: only the container, the content and
		// the outline change.
		{
			auto row = beginRow();
			Button::Builder builder(registry, *row);
			Entities widgets;
			const std::vector<std::pair<std::string, Button::Color>> styles {
				{ "Elevated", Button::Color::Elevated },
				{ "Filled", Button::Color::Filled },
				{ "Tonal", Button::Color::Tonal },
				{ "Outlined", Button::Color::Outlined },
				{ "Text", Button::Color::Text },
				{ "Segmented", Button::Color::Segmented },
			};
			for (const auto &[label, style]: styles) {
				widgets.push_back(builder.makeButton(
					row, label, logger(label + " button clicked"), style,
					Button::Shape::Round, Button::Size::Small, false));
			}
			endRow(row, "Color", widgets);
		}

		// A disabled button ignores input: its handler prints a bug line, so
		// a click that prints it would be a bug.
		{
			auto row = beginRow();
			Button::Builder builder(registry, *row);
			Entities widgets;
			widgets.push_back(builder.withDisabled(true).makeButton(
				row, "Disabled", logger("BUG: a disabled button was clicked"),
				Button::Color::Filled, Button::Shape::Round,
				Button::Size::Small, false));
			endRow(row, "Disabled", widgets);
		}

		// An icon and a label: the icon leads the label, and
		// withTrailingIcon() places it after.
		{
			auto row = beginRow();
			Button::Builder builder(registry, *row);
			Entities widgets;
			widgets.push_back(builder.makeIconButton(
				row, "Leading", "add",
				guillaume::components::Glyph::Style::Outlined,
				logger("Icon + label button clicked"), Button::Color::Filled,
				Button::Shape::Square, Button::Size::Small, false));
			widgets.push_back(builder.withTrailingIcon(true).makeIconButton(
				row, "Trailing", "add",
				guillaume::components::Glyph::Style::Outlined,
				logger("Label + icon button clicked"), Button::Color::Tonal,
				Button::Shape::Round, Button::Size::Small, false));
			endRow(row, "Icon and label", widgets);
		}

		// A toggle: each user click flips the selection, morphs the shape and
		// calls the handler, which reads the new state.
		{
			auto row = beginRow();
			Button::Builder builder(registry, *row);
			Entities widgets;
			_toggle = builder.withToggle(true).withMorph(true).makeButton(
				row, "Toggle",
				[this]() {
					logger(_toggle->isSelected() ? "toggle: selected"
												 : "toggle: unselected")();
				},
				Button::Color::Tonal, Button::Shape::Round, Button::Size::Small,
				false);
			widgets.push_back(_toggle);
			endRow(row, "Toggle", widgets);
		}

		endPageWithBack("Buttons", [this]() {
			goToScene<gallery::ButtonsPage>();
		});
	}

	void ButtonExamplePage::onExit(void)
	{
		gallery::Page::onExit();
		_toggle.reset();
	}

}	 // namespace app::scenes::widgets
