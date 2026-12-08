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
 * @brief Example page for FloatingActionButton: variants, sizes and options.
 */

#include "scenes/widgets/WidgetExamples.hpp"

#include <string>
#include <utility>
#include <vector>

#include <guillaume/components/glyph.hpp>

#include <guillaume/entities/floating_action_button.hpp>

namespace app::scenes::widgets
{
	namespace entities = guillaume::entities;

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

}	 // namespace app::scenes::widgets
