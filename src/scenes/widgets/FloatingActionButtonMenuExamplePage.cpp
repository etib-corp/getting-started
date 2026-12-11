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
 * @brief The example page of the floating action button menu (speed dial).
 */

#include "scenes/widgets/WidgetExamples.hpp"

#include <guillaume/entities/floating_action_button_menu.hpp>

namespace app::scenes::widgets
{
	namespace entities = guillaume::entities;

	void FloatingActionButtonMenuExamplePage::onEnter(void)
	{
		using Menu	   = entities::FloatingActionButtonMenu;
		auto &registry = getComponentRegistry();

		beginPage("FloatingActionButtonMenu");

		// The smallest menu: three labelled actions above the trigger.
		{
			auto row = beginRow();
			Menu::Builder builder(registry, *row);
			auto menu = builder
							.addAction("mail", "Mail",
									   gallery::logger("FAB menu: mail"))
							.addAction("chat", "Chat",
									   gallery::logger("FAB menu: chat"))
							.addAction("call", "Call",
									   gallery::logger("FAB menu: call"))
							.makeFloatingActionButtonMenu(row, "add");
			menu->setOnStateChange([](bool open) {
				gallery::logger(open ? "FAB menu opened" : "FAB menu closed")();
			});
			endRow(row, "Actions", { menu });
		}

		// The options: the trigger icon when the builder registers the menu
		// itself, and the accessibility label of the trigger. The second
		// action has no label, so it is icon-only.
		{
			auto row = beginRow();
			Menu::Builder builder(registry, *row);
			auto menu =
				builder
					.addAction("archive", "Archive",
							   gallery::logger("FAB menu: archive"))
					.addAction("delete", gallery::logger("FAB menu: delete"))
					.withIcon("more_vert")
					.withAccessibilityLabel("More actions")
					.registerEntity(row);
			endRow(row, "withIcon / withAccessibilityLabel", { menu });
		}

		endPageWithBack("Buttons page", [this]() {
			goToScene<gallery::ButtonsPage>();
		});
	}

}	 // namespace app::scenes::widgets
