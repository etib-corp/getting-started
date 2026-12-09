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
 * @brief The Checkbox example page.
 */

#include "scenes/widgets/WidgetExamples.hpp"

#include <string>

#include <guillaume/entities/checkbox.hpp>

namespace app::scenes::widgets
{
	namespace entities = guillaume::entities;

	void CheckboxExamplePage::onEnter(void)
	{
		using Checkbox = entities::Checkbox;
		auto &registry = getComponentRegistry();

		beginPage("Checkbox");

		// The three states. Each box prints the state it is toggled to.
		{
			auto row = beginRow();
			Checkbox::Builder builder(registry, *row);
			gallery::Entities widgets;
			auto onChange = [](Checkbox::State state) {
				gallery::logger("Checkbox state: "
								+ std::to_string(static_cast<int>(state)))();
			};
			auto unchecked =
				builder.makeCheckbox(row, Checkbox::State::Unchecked,
									 Checkbox::Variant::Enabled, "Unchecked");
			unchecked->setOnValueChange(onChange);
			auto checked =
				builder.makeCheckbox(row, Checkbox::State::Checked,
									 Checkbox::Variant::Enabled, "Checked");
			checked->setOnValueChange(onChange);
			auto mixed = builder.makeCheckbox(
				row, Checkbox::State::Indeterminate, Checkbox::Variant::Enabled,
				"Indeterminate");
			mixed->setOnValueChange(onChange);
			widgets.push_back(unchecked);
			widgets.push_back(checked);
			widgets.push_back(mixed);
			endRow(row, "State", widgets);
		}

		// The Error and Disabled variants. Error still toggles and prints
		// nothing; Disabled ignores the press.
		{
			auto row = beginRow();
			Checkbox::Builder builder(registry, *row);
			gallery::Entities widgets;
			widgets.push_back(
				builder.makeCheckbox(row, Checkbox::State::Checked,
									 Checkbox::Variant::Error, "Error"));
			widgets.push_back(
				builder.makeCheckbox(row, Checkbox::State::Checked,
									 Checkbox::Variant::Disabled, "Disabled"));
			endRow(row, "Variant", widgets);
		}

		// The with... options: state, variant and label, then
		// registerEntity() attaches the box to the row.
		{
			auto row = beginRow();
			Checkbox::Builder builder(registry, *row);
			auto widget = builder.withState(Checkbox::State::Checked)
							  .withVariant(Checkbox::Variant::Enabled)
							  .withLabel("Accept the terms")
							  .registerEntity(row);
			widget->setOnValueChange([](Checkbox::State state) {
				gallery::logger("Terms: "
								+ std::to_string(static_cast<int>(state)))();
			});
			endRow(row, "withState", { widget });
		}

		endPageWithBack("Selection page", [this]() {
			goToScene<gallery::SelectionPage>();
		});
	}

}	 // namespace app::scenes::widgets
