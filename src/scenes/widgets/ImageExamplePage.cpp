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
 * @brief The Image example page: a texture drawn stretched over a rectangle.
 */

#include "scenes/widgets/WidgetExamples.hpp"

#include <string>

#include <guillaume/theme.hpp>

#include <guillaume/components/image.hpp>

#include <guillaume/entities/button.hpp>
#include <guillaume/entities/image.hpp>

namespace app::scenes::widgets
{
	namespace entities	 = guillaume::entities;
	namespace components = guillaume::components;

	namespace
	{
		/**
		 * @brief Name of a load state, for a `[gallery]` line.
		 * @param state The state read from an image.
		 * @return The name used by the documentation page.
		 */
		const char *loadStateName(components::Image::LoadState state)
		{
			switch (state) {
				case components::Image::LoadState::Pending:
					return "Pending";
				case components::Image::LoadState::Loaded:
					return "Loaded";
				case components::Image::LoadState::Failed:
					return "Failed";
			}
			return "Unknown";
		}
	}	 // namespace

	void ImageExamplePage::onEnter(void)
	{
		auto &registry = getComponentRegistry();

		beginPage("Image");

		// The smallest call: a texture path, then a size. The render system
		// stretches the picture over the Bound, so a size is what makes it
		// visible.
		{
			auto row = beginRow();
			entities::Image::Builder builder(registry, *row);
			auto image = builder.makeImage(row, "textures/default_texture.png");
			image->setSize(64.0f, 64.0f);
			endRow(row, "Image", { image });
		}

		// with...() configures the same fields as makeImage(), then
		// registerEntity() builds and registers the widget.
		{
			auto row = beginRow();
			entities::Image::Builder builder(registry, *row);
			auto image = builder.withTexturePath("textures/default_texture.png")
							 .withFallbackPath("textures/default_texture.png")
							 .withSize(96.0f, 96.0f)
							 .registerEntity(row);
			endRow(row, "Builder options", { image });
		}

		// setSize() stretches the texture over the rectangle; the aspect
		// ratio of the file is not kept.
		{
			auto row = beginRow();
			entities::Image::Builder builder(registry, *row);
			auto wide = builder.makeImage(row, "textures/default_texture.png");
			wide->setSize(160.0f, 64.0f);
			auto tall = builder.makeImage(row, "textures/default_texture.png");
			tall->setSize(64.0f, 160.0f);
			endRow(row, "setSize", { wide, tall });
		}

		// setAspectRatio() gives the height from the width and the ratio.
		{
			auto row = beginRow();
			entities::Image::Builder builder(registry, *row);
			auto image = builder.makeImage(row, "textures/default_texture.png");
			image->setAspectRatio(160.0f, 16.0f / 9.0f);
			endRow(row, "setAspectRatio", { image });
		}

		// A missing texture with a fallback draws the fallback instead, and
		// the load state stays Loaded.
		{
			auto row = beginRow();
			entities::Image::Builder builder(registry, *row);
			auto image =
				builder.withFallbackPath("textures/default_texture.png")
					.makeImage(row, "images/missing.png");
			image->setSize(96.0f, 96.0f);
			endRow(row, "Fallback", { image });
		}

		// The three load states, printed on demand. Pending is only visible
		// before the first Render phase, so a click reports Loaded or Failed.
		{
			auto row = beginRow();
			entities::Image::Builder builder(registry, *row);
			auto loaded =
				builder.makeImage(row, "textures/default_texture.png");
			loaded->setSize(48.0f, 48.0f);
			auto fallback =
				builder.withFallbackPath("textures/default_texture.png")
					.makeImage(row, "images/missing.png");
			fallback->setSize(48.0f, 48.0f);
			auto failed = builder.makeImage(row, "images/missing.png");
			failed->setSize(48.0f, 48.0f);

			entities::Button::Builder buttonBuilder(registry, *row);
			gallery::Entities widgets { loaded, fallback, failed };
			widgets.push_back(buttonBuilder.makeButton(
				row, "Load states",
				[loaded, fallback, failed]() {
					gallery::logger(
						std::string("Load states: texture=")
						+ loadStateName(loaded->getLoadState()) + ", fallback="
						+ loadStateName(fallback->getLoadState()) + ", missing="
						+ loadStateName(failed->getLoadState()))();
				},
				entities::Button::Color::Tonal, entities::Button::Shape::Round,
				entities::Button::Size::Small, false));
			endRow(row, "LoadState", widgets);
		}

		endPageWithBack("Text page", [this]() {
			goToScene<gallery::TextPage>();
		});
	}

}	 // namespace app::scenes::widgets
