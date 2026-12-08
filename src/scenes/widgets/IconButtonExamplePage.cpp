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
 * @brief Example page for IconButton: variants, sizes and options.
 */

#include "scenes/widgets/WidgetExamples.hpp"

#include <string>
#include <utility>
#include <vector>

#include <guillaume/components/glyph.hpp>

#include <guillaume/entities/icon_button.hpp>

namespace app::scenes::widgets
{
	namespace entities = guillaume::entities;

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

}	 // namespace app::scenes::widgets
