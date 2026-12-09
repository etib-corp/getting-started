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
 * @brief The Switch example page.
 */

#include "scenes/widgets/WidgetExamples.hpp"

#include <string>

#include <guillaume/entities/switch.hpp>

namespace app::scenes::widgets
{
	namespace entities = guillaume::entities;

	void SwitchExamplePage::onEnter(void)
	{
		using Switch   = entities::Switch;
		auto &registry = getComponentRegistry();

		beginPage("Switch");

		// The four variants. Every switch that reacts to input prints the
		// state it switched to; the disabled one ignores the click.
		{
			auto row = beginRow();
			Switch::Builder builder(registry, *row);
			gallery::Entities widgets;
			auto onChange = [](bool on) {
				gallery::logger(std::string("Switch: ")
								+ (on ? "on" : "off"))();
			};

			auto off = builder.makeSwitch(row, Switch::Variant::Enabled, false,
										  "", "Off");
			off->setOnValueChange(onChange);
			widgets.push_back(off);

			auto on = builder.makeSwitch(row, Switch::Variant::Enabled, true,
										 "", "On");
			on->setOnValueChange(onChange);
			widgets.push_back(on);

			auto withIcon = builder.makeSwitch(row, Switch::Variant::WithIcon,
											   true, "check", "With icon");
			withIcon->setOnValueChange(onChange);
			widgets.push_back(withIcon);

			widgets.push_back(builder.makeSwitch(row, Switch::Variant::Disabled,
												 true, "", "Disabled"));
			endRow(row, "Switch", widgets);
		}

		endPageWithBack("Selection", [this]() {
			goToScene<gallery::SelectionPage>();
		});
	}

}	 // namespace app::scenes::widgets
