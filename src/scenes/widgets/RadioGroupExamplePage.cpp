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
 * @brief The RadioGroup example page.
 */

#include "scenes/widgets/WidgetExamples.hpp"

#include <string>

#include <guillaume/entities/radio_group.hpp>

#include <utility/graphic/pose.hpp>

namespace app::scenes::widgets
{
	namespace entities = guillaume::entities;

	void RadioGroupExamplePage::onEnter(void)
	{
		using RadioGroup = entities::RadioGroup;
		auto &registry	 = getComponentRegistry();

		beginPage("RadioGroup");

		// One group for the three sizes: one value and one handler for the
		// set. Pressing the selected option again does nothing.
		{
			auto row = beginRow();
			RadioGroup::Builder builder(registry, *row);
			auto group =
				builder.makeRadioGroup(row, { "Small", "Medium", "Large" });
			group->setOnValueChange([](std::size_t index) {
				gallery::logger("Radio group: " + std::to_string(index))();
			});
			endRow(row, "Options", { group });
		}

		// setValue() selects from code. The dot moves, but the handler is
		// not called: only the button prints.
		{
			auto row = beginRow();
			RadioGroup::Builder builder(registry, *row);
			auto group =
				builder.makeRadioGroup(row, { "Low", "Medium", "High" });
			group->setOnValueChange([](std::size_t index) {
				gallery::logger("Level: " + std::to_string(index))();
			});

			entities::Button::Builder buttonBuilder(registry, *row);
			auto selectHigh = buttonBuilder.makeButton(
				row, "Select High",
				[group]() {
					gallery::logger("Button: setValue(2)")();
					group->setValue(2);
				},
				entities::Button::Color::Tonal, entities::Button::Shape::Round,
				entities::Button::Size::Small, false);
			endRow(row, "setValue", { group, selectHigh });
		}

		// The with... options: withValue() selects the option at
		// construction, withOnValueChange() sets the handler and withPose()
		// sets the pose of the column before makeRadioGroup() registers it.
		{
			auto row = beginRow();
			RadioGroup::Builder builder(registry, *row);
			auto period =
				builder.withPose(utility::graphic::PoseF())
					.withValue(1)
					.withOnValueChange([](std::size_t index) {
						gallery::logger("Period: " + std::to_string(index))();
					})
					.makeRadioGroup(row, { "Day", "Week", "Month" });
			endRow(row, "withValue", { period });
		}

		endPageWithBack("Selection page", [this]() {
			goToScene<gallery::SelectionPage>();
		});
	}

}	 // namespace app::scenes::widgets
