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
 * @brief The Search example page: both variants, the press handlers and the
 * setters that change the field after it was built.
 */

#include "scenes/widgets/WidgetExamples.hpp"

#include <string>

#include <guillaume/theme.hpp>

#include <guillaume/entities/button.hpp>
#include <guillaume/entities/search.hpp>

#include <utility/graphic/pose.hpp>

namespace app::scenes::widgets
{
	namespace entities = guillaume::entities;

	using Search = entities::Search;

	void SearchExamplePage::onEnter(void)
	{
		auto &registry = getComponentRegistry();

		beginPage("Search");

		// A SearchBar: a pill with the leading icon. It starts with a query,
		// so the clear button is visible; both icons print their press.
		{
			auto row = beginRow();
			Search::Builder builder(registry, *row);
			auto bar = builder.makeSearch(row, Search::Variant::SearchBar,
										  "Search the gallery", "gallery");
			bar->setOnIconPress(gallery::logger("Search icon pressed"));
			bar->setOnClearIconPress(gallery::logger("Search cleared"));
			endRow(row, "SearchBar", { bar });
		}

		// FullScreen: the same field, 72 dp high, with a divider under it.
		{
			auto row = beginRow();
			Search::Builder builder(registry, *row);
			auto view = builder.makeSearch(row, Search::Variant::FullScreen,
										   "Search messages");
			view->setOnIconPress(
				gallery::logger("Full screen search icon pressed"));
			view->setOnClearIconPress(
				gallery::logger("Full screen search cleared"));
			endRow(row, "FullScreen", { view });
		}

		// setPlaceholder() replaces the hint and setTrailingIcon() adds an
		// icon whose press is handled by the function given with it.
		{
			auto row = beginRow();
			Search::Builder builder(registry, *row);
			auto search = builder.makeSearch(row, Search::Variant::SearchBar,
											 "Search files");
			search->setPlaceholder("Search the application");
			search->setTrailingIcon("mic",
									gallery::logger("Microphone pressed"));
			endRow(row, "setPlaceholder, setTrailingIcon", { search });
		}

		// setText() replaces the query, clear() empties it and calls the
		// clear handler, and setLoading() puts the loading glyph in place of
		// the clear button. The buttons show each change.
		{
			auto row = beginRow();
			Search::Builder builder(registry, *row);
			auto search = builder.makeSearch(row, Search::Variant::SearchBar,
											 "Search", "typing");
			search->setOnClearIconPress(gallery::logger("Search cleared"));

			entities::Button::Builder buttonBuilder(registry, *row);
			gallery::Entities widgets { search };
			widgets.push_back(buttonBuilder.makeButton(
				row, "Set text",
				[search]() {
					search->setText("set by setText()");
					gallery::logger(std::string("Search text: ")
									+ search->getText())();
				},
				entities::Button::Color::Tonal, entities::Button::Shape::Round,
				entities::Button::Size::Small, false));
			widgets.push_back(buttonBuilder.makeButton(
				row, "Clear",
				[search]() {
					search->clear();
				},
				entities::Button::Color::Tonal, entities::Button::Shape::Round,
				entities::Button::Size::Small, false));
			widgets.push_back(buttonBuilder.makeButton(
				row, "Toggle loading",
				[search]() {
					search->setLoading(!search->isLoading());
					gallery::logger(
						std::string("Search loading=")
						+ (search->isLoading() ? "true" : "false"))();
				},
				entities::Button::Color::Tonal, entities::Button::Shape::Round,
				entities::Button::Size::Small, false));
			endRow(row, "setText, clear, setLoading", widgets);
		}

		// with...() configures the same field as makeSearch(), then
		// registerEntity() builds and registers it.
		{
			auto row = beginRow();
			Search::Builder builder(registry, *row);
			auto search = builder.withVariant(Search::Variant::SearchBar)
							  .withPlaceholder("Search everywhere")
							  .withText("demo")
							  .withPose(utility::graphic::PoseF())
							  .registerEntity(row);
			endRow(row, "Builder options", { search });
		}

		endPageWithBack("Text page", [this]() {
			goToScene<gallery::TextPage>();
		});
	}

}	 // namespace app::scenes::widgets
