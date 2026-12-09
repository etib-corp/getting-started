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

#pragma once

#include <memory>
#include <string>

#include "scenes/gallery/GalleryPages.hpp"

/**
 * @file
 * @brief One example page per guillaume widget.
 *
 * A page is a gallery::Page with a Back button to the family page the widget
 * belongs to. Its slug is both the name of its documentation page under
 * docs/getting-started/ and the value of GETTING_STARTED_WIDGET:
 *
 * app-bar, badge, button, card, checkbox, chip, dialog, divider,
 * extended-floating-action-button, floating-action-button,
 * floating-action-button-menu, icon, icon-button, image, list,
 * loading-indicator, menu, mesh, navigation-bar, navigation-drawer,
 * progress-indicator, radio-button, radio-group, search, segmented-button,
 * snackbar, surface, switch, text, text-field, tooltip, view.
 *
 * Each widget adds its *ExamplePage class here, its case in
 * WidgetExamples.cpp and its class to app::Application in
 * src/Application.hpp, in the order of docs/getting-started/README.md.
 */

namespace app::scenes::widgets
{
	/**
	 * @brief The Text example page: the type roles, the colour roles, an
	 * explicit font size, the builder options and a text changed at run
	 * time.
	 */
	class TextExamplePage: public gallery::Page
	{
		public:
		using gallery::Page::Page;

		/**
		 * @brief Build the texts.
		 */
		void onEnter(void) override;

		/**
		 * @brief Release the text changed at run time.
		 */
		void onExit(void) override;

		private:
		/// The text the Update button rewrites.
		std::shared_ptr<guillaume::entities::Text> _runtime;
		/// Number of presses of the Update button.
		int _updates { 0 };
	};

	/**
	 * @brief Open the example page for a widget slug.
	 *
	 * An unknown slug does nothing, so a page can be added without changing
	 * the callers.
	 * @param home The home scene, used for the scene transition.
	 * @param slug The widget slug, as in GETTING_STARTED_WIDGET.
	 */
	void openWidgetExample(HomeScene &home, const std::string &slug);

}	 // namespace app::scenes::widgets
