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
 * @brief The View example page: a column, a row and their layout options.
 */

#include "scenes/widgets/WidgetExamples.hpp"

#include <vector>

#include <guillaume/theme.hpp>

#include <guillaume/entities/button.hpp>
#include <guillaume/entities/text.hpp>
#include <guillaume/entities/view.hpp>

namespace app::scenes::widgets
{
	namespace entities = guillaume::entities;
	namespace theme	   = guillaume::theme;

	using gallery::color;
	using gallery::Entities;
	using gallery::logger;
	using guillaume::SchemeColorRole;
	using utility::graphic::PoseF;

	void ViewExamplePage::onEnter(void)
	{
		auto &registry = getComponentRegistry();

		_isVertical	 = true;
		_isSpaced	 = false;
		_isPadded	 = false;
		_isRounded	 = true;
		_isSecondary = true;

		beginPage("View");

		// A filled column with a fixed size: the children stack top to
		// bottom and are centered across the axis.
		{
			auto row = beginRow();
			entities::View::Builder builder(registry, *row);
			_column = builder.makeColorView(
				row, PoseF(), color(SchemeColorRole::SecondaryContainer), {});
			_column->setAxis(entities::View::Axis::Vertical)
				.setCrossAxisAlignment(
					entities::View::CrossAxisAlignment::Center)
				.setSpacing(8.0f)
				.setPadding(12.0f)
				.setBorderRadius(24.0f)
				.setFixedWidth(200.0f)
				.setFixedHeight(120.0f);

			entities::Text::Builder textBuilder(registry, *_column);
			_column->setEntities({
				textBuilder.makeText(_column, "First",
									 theme::TypeRole::BodyMedium,
									 color(SchemeColorRole::OnSurface)),
				textBuilder.makeText(_column, "Second",
									 theme::TypeRole::BodyMedium,
									 color(SchemeColorRole::OnSurface)),
				textBuilder.makeText(_column, "Third",
									 theme::TypeRole::BodyMedium,
									 color(SchemeColorRole::OnSurface)),
			});
			endRow(row, "Column", { _column });
		}

		// A transparent row with a fixed size: the children sit left to
		// right, with the free space distributed between them.
		{
			auto row = beginRow();
			entities::View::Builder builder(registry, *row);
			auto horizontal = builder.makeDefaultView(row, PoseF(), {});
			horizontal->setAxis(entities::View::Axis::Horizontal)
				.setMainAxisAlignment(
					entities::View::MainAxisAlignment::SpaceBetween)
				.setCrossAxisAlignment(
					entities::View::CrossAxisAlignment::Center)
				.setSpacing(16.0f)
				.setPadding(12.0f)
				.setFixedWidth(240.0f)
				.setFixedHeight(72.0f);

			entities::Text::Builder textBuilder(registry, *horizontal);
			horizontal->setEntities({
				textBuilder.makeText(horizontal, "Left",
									 theme::TypeRole::BodyMedium,
									 color(SchemeColorRole::OnSurfaceVariant)),
				textBuilder.makeText(horizontal, "Center",
									 theme::TypeRole::BodyMedium,
									 color(SchemeColorRole::OnSurfaceVariant)),
				textBuilder.makeText(horizontal, "Right",
									 theme::TypeRole::BodyMedium,
									 color(SchemeColorRole::OnSurfaceVariant)),
			});
			endRow(row, "Row", { horizontal });
		}

		// Each button changes one layout setting of the column and prints
		// what changed.
		{
			auto row = beginRow();
			entities::Button::Builder builder(registry, *row);
			Entities widgets;
			widgets.push_back(builder.makeButton(
				row, "Axis",
				[this]() {
					_isVertical = !_isVertical;
					_column->setAxis(_isVertical
										 ? entities::View::Axis::Vertical
										 : entities::View::Axis::Horizontal);
					logger(_isVertical ? "column axis: vertical"
									   : "column axis: horizontal")();
				},
				entities::Button::Color::Tonal, entities::Button::Shape::Round,
				entities::Button::Size::Small, false));
			widgets.push_back(builder.makeButton(
				row, "Spacing",
				[this]() {
					_isSpaced = !_isSpaced;
					_column->setSpacing(_isSpaced ? 16.0f : 8.0f);
					logger(_isSpaced ? "column spacing: 16"
									 : "column spacing: 8")();
				},
				entities::Button::Color::Tonal, entities::Button::Shape::Round,
				entities::Button::Size::Small, false));
			widgets.push_back(builder.makeButton(
				row, "Padding",
				[this]() {
					_isPadded = !_isPadded;
					_column->setPadding(_isPadded ? 20.0f : 12.0f);
					logger(_isPadded ? "column padding: 20"
									 : "column padding: 12")();
				},
				entities::Button::Color::Tonal, entities::Button::Shape::Round,
				entities::Button::Size::Small, false));
			widgets.push_back(builder.makeButton(
				row, "Radius",
				[this]() {
					_isRounded = !_isRounded;
					_column->setBorderRadius(_isRounded ? 24.0f : 0.0f);
					logger(_isRounded ? "column radius: 24"
									  : "column radius: 0")();
				},
				entities::Button::Color::Tonal, entities::Button::Shape::Round,
				entities::Button::Size::Small, false));
			widgets.push_back(builder.makeButton(
				row, "Color",
				[this]() {
					_isSecondary = !_isSecondary;
					_column->setColor(color(
						_isSecondary ? SchemeColorRole::SecondaryContainer
									 : SchemeColorRole::TertiaryContainer));
					logger(_isSecondary ? "column color: secondary"
										: "column color: tertiary")();
				},
				entities::Button::Color::Tonal, entities::Button::Shape::Round,
				entities::Button::Size::Small, false));
			endRow(row, "Controls", widgets);
		}

		endPageWithBack("Containers", [this]() {
			goToScene<gallery::ContainersPage>();
		});
	}

	void ViewExamplePage::onExit(void)
	{
		gallery::Page::onExit();
		_column.reset();
	}

}	 // namespace app::scenes::widgets
