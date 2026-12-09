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
 * @brief The RadioButton example page.
 */

#include "scenes/widgets/WidgetExamples.hpp"

#include <guillaume/entities/radio_button.hpp>

namespace app::scenes::widgets
{
	namespace entities = guillaume::entities;

	void RadioButtonExamplePage::onEnter(void)
	{
		using Radio	   = entities::RadioButton;
		auto &registry = getComponentRegistry();

		beginPage("RadioButton");

		// The three variants. Only the Enabled radio prints: Disabled ignores
		// the press, and the Error radio has no handler.
		{
			auto row = beginRow();
			Radio::Builder builder(registry, *row);
			gallery::Entities widgets;
			auto enabled = builder.makeRadioButton(row, Radio::Variant::Enabled,
												   "Enabled");
			enabled->setOnPress(gallery::logger("Radio pressed"));
			widgets.push_back(enabled);
			widgets.push_back(
				builder.makeRadioButton(row, Radio::Variant::Error, "Error"));
			widgets.push_back(builder.makeRadioButton(
				row, Radio::Variant::Disabled, "Disabled"));
			endRow(row, "Variant", widgets);
		}

		// Two radios that are not in a group: a press selects its radio and
		// leaves the other one selected.
		{
			auto row = beginRow();
			Radio::Builder builder(registry, *row);
			gallery::Entities widgets;
			auto first = builder.makeRadioButton(row, Radio::Variant::Enabled,
												 "Choice A");
			first->setOnPress(gallery::logger("Choice A pressed"));
			widgets.push_back(first);
			auto second = builder.makeRadioButton(row, Radio::Variant::Enabled,
												  "Choice B");
			second->setOnPress(gallery::logger("Choice B pressed"));
			widgets.push_back(second);
			endRow(row, "Selection", widgets);
		}

		// The with... options: variant and label, then registerEntity()
		// attaches the radio to the row.
		{
			auto row = beginRow();
			Radio::Builder builder(registry, *row);
			auto widget = builder.withVariant(Radio::Variant::Enabled)
							  .withLabel("Standard delivery")
							  .registerEntity(row);
			widget->setOnPress(gallery::logger("Standard delivery pressed"));
			endRow(row, "withLabel", { widget });
		}

		endPageWithBack("Selection page", [this]() {
			goToScene<gallery::SelectionPage>();
		});
	}

}	 // namespace app::scenes::widgets
