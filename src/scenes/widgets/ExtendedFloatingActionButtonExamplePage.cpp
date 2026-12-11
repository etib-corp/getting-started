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
 * @brief Example page for ExtendedFloatingActionButton: the collapsed and
 * extended states, variants, sizes and options.
 */

#include "scenes/widgets/WidgetExamples.hpp"

#include <string>
#include <utility>
#include <vector>

#include <guillaume/components/glyph.hpp>

#include <guillaume/entities/extended_floating_action_button.hpp>

namespace app::scenes::widgets
{
	namespace entities = guillaume::entities;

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

}	 // namespace app::scenes::widgets
