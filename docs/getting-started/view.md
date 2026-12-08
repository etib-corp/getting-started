# View

A `View` is a rectangle that lays its children out in a row or a column —
filled or transparent — and it is the container every other widget of a scene
is placed in.

## What a View is

[`View`](https://github.com/etib-corp/guillaume/blob/15a2426dfa7892823126cfc6eb653d81f06fd093/headers/guillaume/entities/view.hpp)
has no component of its own. Its state lives in the components
`Transform` (the pose of its top-left corner), `Color` (the background),
`Borders` (the corner radius) and `Layout` (axis, alignments, spacing,
padding, fixed size and the ordered children to arrange). Every frame, in the
Layout phase, `systems::Layout` places each child along the axis and writes
the size of the view into `Bound`.

A view is also an entity registry, so it can own the widgets built inside it.
Sizes, spacing, padding and radius are in dp.

## The two factories

`View::Builder` creates a view in one call and registers it in the scene:

| Call | Background | Use it for |
| --- | --- | --- |
| `makeDefaultView(parent, pose, children)` | Transparent | A row or a column that only arranges its children. |
| `makeColorView(parent, pose, color, children)` | The color given | A page root, a panel, or any box with a visible fill. |

Both take the parent entity — `nullptr` for a root view — the pose of the
top-left corner, and the children to arrange in layout order. The builder is
constructed with the component registry and the entity registry that owns the
view:

```cpp
entities::View::Builder builder(getComponentRegistry(), *row);
_column = builder.makeColorView(
	row, PoseF(), color(SchemeColorRole::SecondaryContainer), {});
```

## Layout methods

| Method | Effect |
| --- | --- |
| `setAxis()` | `Vertical` arranges the children top to bottom, `Horizontal` left to right. |
| `setMainAxisAlignment()` | `Start`, `Center`, `End` or `SpaceBetween` along the axis. It only shows when the view has a fixed size on that axis. |
| `setCrossAxisAlignment()` | `Start`, `Center` or `End` across the axis. |
| `setSpacing()` | The gap between two consecutive children. |
| `setPadding()` | The space between the edges of the view and its children, the same on the four sides. |
| `setBorderRadius()` | The radius of the four corners of the background. |
| `setColor()` | The background color. A fully transparent color hides it. |
| `setFixedWidth()` / `setFixedHeight()` | Force a size. Without them, the view takes the size of its children plus the padding. |
| `clearFixedWidth()` / `clearFixedHeight()` | Let the size follow the children again. |

The setters write the components and arrange the children at once, so they
can be chained after the view is built. `setEntities()` replaces the
children the view arranges.

## Ownership

A row is a `View` owned by the page `View`. Each widget's builder takes the
owning view as its entity registry, so the widget lives as long as the view
that contains it:

```cpp
// src/scenes/gallery/Page.cpp (beginPage and beginRow)
entities::View::Builder pageBuilder(getComponentRegistry(),
									getEntityRegistry());
_page = pageBuilder.makeColorView(nullptr, PoseF(),
								  color(SchemeColorRole::Surface), {});

entities::View::Builder rowBuilder(getComponentRegistry(), *_page);
auto row = rowBuilder.makeDefaultView(_page, PoseF(), {});
```

An entity that is parented to a view but not passed to `setEntities()` is not
arranged. Every child must be owned by an entity registry — the view itself
or another one — or it is destroyed when the last pointer to it goes away.

## Root versus child

A root view passes `nullptr` as its parent. guillaume places the root
entities of a scene in front of the camera when the scene is entered
(`Scene::placeEntitiesInFrontOfView`), so one root view is enough to show a
whole page. A child passes its parent instead, as the row above does.

## When to use a Surface instead

A [`Surface`](surface.md) is also a container, but its fill is tinted by an
elevation level and it can cast a shadow. Use a `Surface` for a raised panel
and a `View` for a flat background or a box that only arranges its children.

## Minimal example

This is `onEnter()` of the scene that this page documents, copied from
`src/scenes/widgets/ViewExamplePage.cpp`:

```cpp
// src/scenes/widgets/ViewExamplePage.cpp (onEnter)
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
```

## In-app example

- Scene: `ViewExamplePage` in
  [`src/scenes/widgets/ViewExamplePage.cpp`](../../src/scenes/widgets/ViewExamplePage.cpp).
- By tap: **Home** -> **Widget gallery** -> **Containers** -> **View page**.
- By name:
  `GETTING_STARTED_WIDGET=view ./build/bin/getting_started`.
- Without a person closing the window:
  `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=view ./build/bin/getting_started`.

The page shows a filled column of three texts and a transparent row of three
texts, both with a fixed size, followed by five buttons. Each click prints a
`[gallery]` line:

| Click | What it prints | What changes on screen |
| --- | --- | --- |
| **Axis** | `column axis: horizontal` or `column axis: vertical` | The three texts stack or sit side by side. |
| **Spacing** | `column spacing: 16` or `column spacing: 8` | The gap between the texts. |
| **Padding** | `column padding: 20` or `column padding: 12` | The space between the texts and the edge of the column. |
| **Radius** | `column radius: 0` or `column radius: 24` | The corners of the column. |
| **Color** | `column color: tertiary` or `column color: secondary` | The background of the column. |

**Back** returns to `ContainersPage`; **Home** returns to `HomeScene`.

## See also

- [guillaume `view.hpp`](https://github.com/etib-corp/guillaume/blob/15a2426dfa7892823126cfc6eb653d81f06fd093/headers/guillaume/entities/view.hpp)
- Family page: [`ContainersPage`](../../src/scenes/gallery/ContainersPage.cpp)
- Gallery page: [widget gallery](../../README.md#guillaume-the-widget-gallery)
