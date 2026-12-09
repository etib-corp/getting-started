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
 * @brief The TextField example page: filled, outlined and error fields, with
 * the change and focus callbacks.
 */

#include "scenes/widgets/WidgetExamples.hpp"

#include <string>

#include <guillaume/theme.hpp>

#include <guillaume/entities/button.hpp>
#include <guillaume/entities/text_field.hpp>

namespace app::scenes::widgets
{
	namespace entities = guillaume::entities;

	using TextField = entities::TextField;

	void TextFieldExamplePage::onEnter(void)
	{
		auto &registry = getComponentRegistry();

		beginPage("TextField");

		// The smallest call: a variant, a label, a leading icon and a
		// supporting text. The callbacks print what the field does.
		{
			auto row = beginRow();
			TextField::Builder builder(registry, *row);
			auto filled =
				builder.makeTextField(row, TextField::Variant::Filled, "Name",
									  "person", "", "Click, then type", false);
			filled->setOnChange([](const std::string &text) {
				gallery::logger(std::string("Name: ") + text)();
			});
			filled->setOnFocus(gallery::logger("Name: focused"));
			filled->setOnBlur(gallery::logger("Name: blurred"));
			auto outlined = builder.makeTextField(
				row, TextField::Variant::Outlined, "Email", "", "mail", "",
				false, "someone@example.com");

			entities::Button::Builder buttonBuilder(registry, *row);
			gallery::Entities widgets { filled, outlined };
			widgets.push_back(buttonBuilder.makeButton(
				row, "Read text",
				[filled]() {
					gallery::logger(std::string("Name holds: ")
									+ filled->getText())();
				},
				entities::Button::Color::Tonal, entities::Button::Shape::Round,
				entities::Button::Size::Small, false));
			endRow(row, "TextField", widgets);
		}

		// with...() configures the same fields as makeTextField(), then
		// registerEntity() builds and registers the widget.
		{
			auto row = beginRow();
			TextField::Builder builder(registry, *row);
			auto field = builder.withVariant(TextField::Variant::Filled)
							 .withPlaceholder("Search")
							 .withLeadingIcon("search")
							 .withTrailingIcon("clear")
							 .withSupportingText("Type a name")
							 .withText("hello")
							 .registerEntity(row);
			endRow(row, "Builder options", { field });
		}

		// setErrorText() shows a message under the box in the error state;
		// setError() switches that state on and off.
		{
			auto row = beginRow();
			TextField::Builder builder(registry, *row);
			auto error =
				builder.makeTextField(row, TextField::Variant::Filled, "Age",
									  "", "error", "", true, "abc");
			error->setErrorText("Enter a number");
			auto code =
				builder.makeTextField(row, TextField::Variant::Outlined, "Code",
									  "", "", "We never share it", false);

			entities::Button::Builder buttonBuilder(registry, *row);
			gallery::Entities widgets { error, code };
			widgets.push_back(buttonBuilder.makeButton(
				row, "Toggle error",
				[code]() {
					code->setError(!code->isError());
					gallery::logger(std::string("Code: error=")
									+ (code->isError() ? "true" : "false"))();
				},
				entities::Button::Color::Tonal, entities::Button::Shape::Round,
				entities::Button::Size::Small, false));
			endRow(row, "Error", widgets);
		}

		// setText() replaces the typed text without calling the change
		// handler; setEditable(false) and setMultiline(true) change how the
		// field takes text.
		{
			auto row = beginRow();
			TextField::Builder builder(registry, *row);
			auto prefilled = builder.makeTextField(
				row, TextField::Variant::Filled, "Prefilled", "", "",
				"Replaced by setText()", false);
			prefilled->setText("already here");
			auto readOnly = builder.makeTextField(
				row, TextField::Variant::Filled, "Read only", "", "",
				"setEditable(false)", false, "fixed");
			readOnly->setEditable(false);
			auto multiline = builder.makeTextField(
				row, TextField::Variant::Outlined, "Message", "", "",
				"setMultiline(true)", false, "first line");
			multiline->setMultiline(true);
			endRow(row, "setText, setEditable, setMultiline",
				   { prefilled, readOnly, multiline });
		}

		endPageWithBack("Text page", [this]() {
			goToScene<gallery::TextPage>();
		});
	}

}	 // namespace app::scenes::widgets
