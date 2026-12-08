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
 * @brief The SegmentedButton example page: single and multiple selection, a
 * disabled segment, and the builder options.
 */

#include "scenes/widgets/WidgetExamples.hpp"

#include <cstddef>
#include <string>
#include <vector>

#include <guillaume/entities/segmented_button.hpp>

namespace app::scenes::widgets
{
	namespace entities = guillaume::entities;

	using gallery::Entities;
	using gallery::logger;

	void SegmentedButtonExamplePage::onEnter(void)
	{
		using Segmented = entities::SegmentedButton;
		auto &registry	= getComponentRegistry();

		beginPage("SegmentedButton");

		// Single selection: a small set of periods, one at a time.
		{
			auto row = beginRow();
			Segmented::Builder builder(registry, *row);
			Entities widgets;
			widgets.push_back(builder.makeSegmentedButton(
				row, { "Day", "Week", "Month" },
				Segmented::SelectionMode::Single, [](std::size_t index) {
					logger("Segment selected: " + std::to_string(index))();
				}));
			endRow(row, "Single", widgets);
		}

		// Multi selection: each segment toggles on its own, and the third
		// one ignores input.
		{
			auto row = beginRow();
			Segmented::Builder builder(registry, *row);
			Entities widgets;
			auto multi = builder.makeSegmentedButton(
				row, { "Bold", "Italic", "Underline" },
				Segmented::SelectionMode::Multi, [](std::size_t index) {
					logger("Segment toggled: " + std::to_string(index))();
				});
			multi->setSegmentDisabled(2, true);
			widgets.push_back(multi);
			endRow(row, "Multi", widgets);
		}

		// The with... options: the labels, the mode and the handler are
		// given to the builder, then registerEntity() attaches the widget.
		{
			auto row = beginRow();
			Segmented::Builder builder(registry, *row);
			auto widget =
				builder.withLabels({ "Left", "Center", "Right" })
					.withSelectionMode(Segmented::SelectionMode::Single)
					.withOnChange([](std::size_t index) {
						logger("Alignment selected: "
							   + std::to_string(index))();
					})
					.registerEntity(row);
			endRow(row, "withLabels", { widget });
		}

		// One configuration per segment: an icon, a disabled segment and the
		// accessibility label.
		{
			auto row = beginRow();
			Segmented::Builder builder(registry, *row);
			const std::vector<Segmented::Segment> segments {
				{ "Grid", "grid_view", false, "Grid layout" },
				{ "List", "view_list", false, "List layout" },
				{ "Map", "map", true, "Map layout" },
			};
			auto widget =
				builder.withSegments(segments)
					.withSelectionMode(Segmented::SelectionMode::Single)
					.withOnChange([](std::size_t index) {
						logger("Layout selected: " + std::to_string(index))();
					})
					.registerEntity(row);
			endRow(row, "withSegments", { widget });
		}

		endPageWithBack("Buttons page", [this]() {
			goToScene<gallery::ButtonsPage>();
		});
	}

}	 // namespace app::scenes::widgets
