# Image

An `Image` is a picture loaded from a texture file and stretched over its
bounds. Use it for a logo, a photo or an illustration; a named symbol is an
`Icon`, and a 3D model is a `Mesh`.

## Minimal example

This is the `onEnter()` of `ImageExamplePage`, the scene this page documents,
and the small helper it uses to name a load state:

```cpp
// src/scenes/widgets/ImageExamplePage.cpp (excerpt)
#include <string>

#include <guillaume/theme.hpp>

#include <guillaume/components/image.hpp>

#include <guillaume/entities/button.hpp>
#include <guillaume/entities/image.hpp>

namespace
{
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
		auto loaded = builder.makeImage(row, "textures/default_texture.png");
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
```

## Where the texture comes from

The path is relative to the application's assets directory, as described in
[`assets/README.md`](../../assets/README.md): `textures/default_texture.png`,
`images/photo.png`. The engine's own files (`shaders/`, `fonts/` and
`textures/default_texture.png`) are not in `assets/`; the build copies them
from the pinned libraries, with [`cmake/EngineAssets.cmake`](../../cmake/EngineAssets.cmake).
A file placed under `assets/` at the same path replaces the library's one, so
the application can override `textures/default_texture.png` without changing
the code.

A path that no file matches is not an error at build time. The render system
logs `Failed to open file: <path>` and `Failed to load image material for
texture: <path>` and then looks for the fallback path, if one is set.

## The builder

`Image::Builder` is constructed with the component registry and the entity
registry (the row that owns the image) and builds the widget with
`makeImage()`:

| `makeImage()` argument | Meaning |
| --- | --- |
| `parent` | The entity the image is attached to, usually the row. |
| `texturePath` | The texture file to draw, relative to the assets directory. |

The same fields can be set one at a time, then built with
`registerEntity(parent)`; see the "Builder options" row of the scene:

| Option | Meaning |
| --- | --- |
| `withTexturePath(path)` | The texture file to draw. |
| `withFallbackPath(path)` | The texture drawn when the main one fails to load. |
| `withSize(width, height)` | The displayed size, in dp; both dimensions must be positive. |

The builder returns to its defaults after each widget, so one builder can
build a row of images. In the "LoadState" row above the fallback is set for
one image only; the next `makeImage()` does not inherit it.

## Load states

[`components::Image::LoadState`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/image.hpp)
records what the render system last managed to load:

| State | Meaning |
| --- | --- |
| `Pending` | Not attempted since the path was set; this is the state before the first Render phase. |
| `Loaded` | The texture, or its fallback, is drawn. |
| `Failed` | Neither the texture nor the fallback could be loaded; nothing is drawn. |

`Image::getLoadState()` reads the state from the entity. The component also
has `isUsingFallback()`, which tells whether the picture on screen is the
fallback; the entity does not forward it, so read it from the component with
`getComponentRegistry().getComponent<components::Image>(id)` when it matters.
Setting a different texture path puts the state back to `Pending` for the next
Render phase.

## Size and aspect ratio

The render system does not measure the texture to lay the widget out: it
stretches the picture over the `Bound` the image has. Set that bound with
`setSize()` or `setAspectRatio()`:

- `setSize(width, height)` sets both dimensions, in dp. The texture is
  stretched to fill them; the aspect ratio of the file is not preserved.
- `setAspectRatio(width, aspectRatio)` sets the height from the width:
  `height = width / aspectRatio`. The scene uses `160 / (16 / 9) = 90`. The
  ratio is applied once and is not stored.

Both throw `std::invalid_argument` when a dimension is zero or negative.
Without either call the bound stays as created; when it has no size, the
render system falls back to the texture's own pixel size, in dp.

## Image, Icon and Mesh

- An `Icon` is one glyph of the Material Symbols font, chosen by name and
  drawn as text; it stays sharp at any size and has no bitmap. Use it for a
  symbol, not for a picture.
- An `Image` draws a texture file in the plane, stretched over its bounds. Use
  it for a picture the application ships or loads.
- A `Mesh` loads a 3D model (for example an OBJ file) and draws it at a
  transform in the scene, with an optional texture. Its bound is measured from
  the model every frame, so it is not resized like an image.

## In-app example

- Scene: `ImageExamplePage` in
  `src/scenes/widgets/ImageExamplePage.cpp`.
- By tap: **Home** -> **Widget gallery** -> **Text** -> **Image page**.
- By name: `GETTING_STARTED_WIDGET=image ./build/bin/getting_started`.
- Interactions:
  - **Load states** reads the three images of its row and prints
    `[gallery] Load states: texture=<state>, fallback=<state>, missing=<state>`.
    The first is `Loaded`, the second (a missing texture with a fallback) is
    `Loaded`, and the third (a missing texture without a fallback) is
    `Failed`.
  - The rows show one image at its size, the builder options, a wide and a
    tall stretch, an aspect-ratio image, and a missing texture drawn through
    its fallback.
  - **Text page** returns to the family page, and **Home** to the start-up
    scene.

To see it without a person closing the window:

```sh
GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=image ./build/bin/getting_started
```

## See also

- [guillaume `image.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/image.hpp)
- [guillaume `components/image.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/image.hpp)
- Family page: [`TextPage`](../../src/scenes/gallery/TextPage.cpp)
- Gallery page: [widget gallery](../../README.md#guillaume-the-widget-gallery)
