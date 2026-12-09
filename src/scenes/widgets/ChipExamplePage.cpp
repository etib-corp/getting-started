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
 * @brief The Chip example page.
 */

#include "scenes/widgets/WidgetExamples.hpp"

#include <string>

#include <guillaume/entities/chip.hpp>

namespace app::scenes::widgets
{
	namespace entities = guillaume::entities;

	void ChipExamplePage::onEnter(void)
	{
		using Chip	   = entities::Chip;
		auto &registry = getComponentRegistry();

		// A press on a Filter chip toggles its selection before the handler
		// runs; the other variants keep the selection they were built with.
		auto press = [](Chip *chip, const std::string &name) {
			return [chip, name]() {
				gallery::logger(
					name + " chip: "
					+ (chip->isSelected() ? "selected" : "unselected"))();
			};
		};

		beginPage("Chip");

		// The four variants, unselected. The Assist chip falls back to the
		// "event" glyph, the Filter chip shows its check when selected, the
		// Input chip has a leading "mail" icon and a trailing close icon, and
		// the Suggestion chip has a leading "search" icon.
		{
			auto row = beginRow();
			Chip::Builder builder(registry, *row);
			gallery::Entities widgets;

			auto assist = builder.makeChip(row, Chip::Variant::Assist, "Assist",
										   "event", false);
			assist->setOnPress(press(assist.get(), "Assist"));
			widgets.push_back(assist);

			auto filter = builder.makeChip(row, Chip::Variant::Filter, "Filter",
										   "", false);
			filter->setOnPress(press(filter.get(), "Filter"));
			widgets.push_back(filter);

			auto input = builder.makeChip(row, Chip::Variant::Input, "Input",
										  "mail", false);
			input->setOnPress(press(input.get(), "Input"));
			input->setOnClose(gallery::logger("Input chip closed"));
			widgets.push_back(input);

			auto suggestion = builder.makeChip(row, Chip::Variant::Suggestion,
											   "Suggestion", "search", false);
			suggestion->setOnPress(press(suggestion.get(), "Suggestion"));
			widgets.push_back(suggestion);

			endRow(row, "Variant", widgets);
		}

		// The same four variants, built selected: the "selected" argument of
		// makeChip().
		{
			auto row = beginRow();
			Chip::Builder builder(registry, *row);
			gallery::Entities widgets;

			auto assist = builder.makeChip(row, Chip::Variant::Assist, "Assist",
										   "event", true);
			assist->setOnPress(press(assist.get(), "Assist"));
			widgets.push_back(assist);

			auto filter = builder.makeChip(row, Chip::Variant::Filter, "Filter",
										   "", true);
			filter->setOnPress(press(filter.get(), "Filter"));
			widgets.push_back(filter);

			auto input = builder.makeChip(row, Chip::Variant::Input, "Input",
										  "mail", true);
			input->setOnPress(press(input.get(), "Input"));
			input->setOnClose(gallery::logger("Input chip closed"));
			widgets.push_back(input);

			auto suggestion = builder.makeChip(row, Chip::Variant::Suggestion,
											   "Suggestion", "search", true);
			suggestion->setOnPress(press(suggestion.get(), "Suggestion"));
			widgets.push_back(suggestion);

			endRow(row, "Selected", widgets);
		}

		// Flat (the default) and Outlined, the latter unselected and selected:
		// an unselected Outlined chip is transparent with an outline.
		{
			auto row = beginRow();
			Chip::Builder builder(registry, *row);
			gallery::Entities widgets;

			auto flat =
				builder.makeChip(row, Chip::Variant::Filter, "Flat", "", false);
			flat->setOnPress(press(flat.get(), "Flat"));
			widgets.push_back(flat);

			auto outlined = builder.makeChip(row, Chip::Variant::Filter,
											 "Outlined", "", false);
			outlined->setMode(Chip::Mode::Outlined);
			outlined->setOnPress(press(outlined.get(), "Outlined"));
			widgets.push_back(outlined);

			auto outlinedSelected = builder.makeChip(
				row, Chip::Variant::Filter, "Outlined selected", "", true);
			outlinedSelected->setMode(Chip::Mode::Outlined);
			outlinedSelected->setOnPress(
				press(outlinedSelected.get(), "Outlined selected"));
			widgets.push_back(outlinedSelected);

			endRow(row, "Mode", widgets);
		}

		// setSelected() selects from code without calling the press handler,
		// which is how a scene restores saved filters.
		{
			auto row = beginRow();
			Chip::Builder builder(registry, *row);
			gallery::Entities widgets;

			auto restored = builder.makeChip(row, Chip::Variant::Filter,
											 "Restored", "", false);
			restored->setSelected(true);
			restored->setOnPress(press(restored.get(), "Restored"));
			widgets.push_back(restored);

			endRow(row, "setSelected", widgets);
		}

		// The with... options set the same fields, then registerEntity()
		// attaches the chip to the row.
		{
			auto row = beginRow();
			Chip::Builder builder(registry, *row);
			auto widget = builder.withVariant(Chip::Variant::Filter)
							  .withLabel("With options")
							  .withIcon("favorite")
							  .withSelected(true)
							  .registerEntity(row);
			widget->setOnPress(press(widget.get(), "With options"));
			endRow(row, "withVariant", { widget });
		}

		endPageWithBack("Selection page", [this]() {
			goToScene<gallery::SelectionPage>();
		});
	}

}	 // namespace app::scenes::widgets
