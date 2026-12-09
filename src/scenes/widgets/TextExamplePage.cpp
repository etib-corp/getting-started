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
 * @brief The Text example page: type roles, colours, font sizes and a text
 * changed at run time.
 */

#include "scenes/widgets/WidgetExamples.hpp"

#include <string>
#include <utility>
#include <vector>

#include <guillaume/theme.hpp>

#include <guillaume/entities/button.hpp>
#include <guillaume/entities/text.hpp>

namespace app::scenes::widgets
{
	namespace entities = guillaume::entities;
	namespace theme	   = guillaume::theme;

	using guillaume::SchemeColorRole;

	void TextExamplePage::onEnter(void)
	{
		using Text	   = entities::Text;
		auto &registry = getComponentRegistry();

		beginPage("Text");

		// One text per role of the type scale used by the sample. The role
		// gives the size, weight and line height.
		{
			auto row = beginRow();
			Text::Builder builder(registry, *row);
			gallery::Entities widgets;
			const std::vector<std::pair<std::string, theme::TypeRole>> roles {
				{ "Display", theme::TypeRole::DisplaySmall },
				{ "Headline", theme::TypeRole::HeadlineSmall },
				{ "Title", theme::TypeRole::TitleMedium },
				{ "Body", theme::TypeRole::BodyMedium },
				{ "Label", theme::TypeRole::LabelSmall },
			};
			for (const auto &[label, role]: roles) {
				widgets.push_back(builder.makeText(
					row, label, role,
					gallery::color(SchemeColorRole::OnSurface)));
			}
			endRow(row, "Type role", widgets);
		}

		// The same role drawn with several colours of the scheme.
		{
			auto row = beginRow();
			Text::Builder builder(registry, *row);
			gallery::Entities widgets;
			const std::vector<std::pair<std::string, SchemeColorRole>> colors {
				{ "OnSurface", SchemeColorRole::OnSurface },
				{ "OnSurfaceVariant", SchemeColorRole::OnSurfaceVariant },
				{ "Primary", SchemeColorRole::Primary },
				{ "Error", SchemeColorRole::Error },
			};
			for (const auto &[label, role]: colors) {
				widgets.push_back(builder.makeText(row, label,
												   theme::TypeRole::BodyMedium,
												   gallery::color(role)));
			}
			endRow(row, "Color", widgets);
		}

		// The other overload: an explicit font size, in dp. The role still
		// gives the weight and line height.
		{
			auto row = beginRow();
			Text::Builder builder(registry, *row);
			gallery::Entities widgets;
			for (const float size: { 12.0f, 18.0f, 28.0f }) {
				widgets.push_back(builder.makeText(
					row, std::to_string(static_cast<int>(size)) + " dp", size,
					gallery::color(SchemeColorRole::OnSurface)));
			}
			endRow(row, "Font size", widgets);
		}

		// The with... options: content, role and colour, then
		// registerEntity() attaches the text to the row.
		{
			auto row = beginRow();
			Text::Builder builder(registry, *row);
			auto widget =
				builder.withContent("Configured with the builder")
					.withTypeRole(theme::TypeRole::TitleMedium)
					.withColor(gallery::color(SchemeColorRole::Primary))
					.registerEntity(row);
			endRow(row, "with...", { widget });
		}

		// A text changed after creation. Each press writes a new content, as
		// HomeScene does with its status line.
		{
			auto row = beginRow();
			Text::Builder builder(registry, *row);
			_runtime = builder.makeText(
				row, "Waiting for a press", theme::TypeRole::BodyLarge,
				gallery::color(SchemeColorRole::OnSurface));

			entities::Button::Builder buttonBuilder(registry, *row);
			auto update = buttonBuilder.makeButton(
				row, "Update",
				[this]() {
					++_updates;
					const std::string content =
						"Updated " + std::to_string(_updates) + " time(s)";
					_runtime->setContent(content);
					gallery::logger("Text content: " + content)();
				},
				entities::Button::Color::Filled, entities::Button::Shape::Round,
				entities::Button::Size::Small, false);
			endRow(row, "After creation", { _runtime, update });
		}

		endPageWithBack("Text page", [this]() {
			goToScene<gallery::TextPage>();
		});
	}

	void TextExamplePage::onExit(void)
	{
		gallery::Page::onExit();
		_runtime.reset();
		_updates = 0;
	}

}	 // namespace app::scenes::widgets
