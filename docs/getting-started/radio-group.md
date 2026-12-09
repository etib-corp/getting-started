# RadioGroup

A `RadioGroup` is a column of labelled radio buttons that keeps one value for
the whole set. It builds one [radio button](radio-button.md) per option,
selects the button of the current value, deselects the others and calls one
handler with the index of the option the user selects.

Use a group instead of hand-built radio buttons when the options share one
value: two radios that are not in a group each select themselves, so they can
show their dot at the same time. Use a `Checkbox` when several options can be
on at once, and a `Switch` for a setting that takes effect at once.

## Minimal example

```cpp
// src/scenes/widgets/RadioGroupExamplePage.cpp (excerpt)
using RadioGroup = entities::RadioGroup;
auto &registry = getComponentRegistry();
RadioGroup::Builder builder(registry, *row);
auto group =
    builder.makeRadioGroup(row, { "Small", "Medium", "Large" });
group->setOnValueChange([](std::size_t index) {
    gallery::logger("Radio group: " + std::to_string(index))();
});
```

`makeRadioGroup(parent, options)` creates one radio button per label in
`options`, in the order given, gives the group a vertical layout with 20 dp
between buttons, attaches it to `parent` and registers it. The group owns its
radio buttons, so do not add children to it; it also replaces their press
handlers with its own and rewrites its layout children every frame.

The builder takes the component registry and the entity registry of the
parent, and the same parent is the first argument of `makeRadioGroup()`. In
the scene the parent is a row of the page (`beginRow()`); in an application
scene it is the view the group belongs to. The builder is back to its defaults
after each call, so one builder can create several groups in a row.

The options are identified by their index, starting at 0, in the order they
were given: `"Small"` is 0, `"Medium"` is 1 and `"Large"` is 2. The list is
fixed at construction; there is no way to add or remove an option afterwards.
A group starts with no option selected unless a value is given with
`withValue()` or `makeRadioGroup()`.

`RadioGroup::create(registry, config, options, value, onValueChange)` builds
the same widget and its radio buttons without registering it in an entity
registry. The application uses the builder.

## Values and changes

`getValue()` returns the selected index as a `std::optional<std::size_t>`, or
`std::nullopt` while nothing is selected. `getOptionCount()` gives the number
of options, and `getOption(index)` returns the radio button of an option, for
example to disable it.

There are two ways to change the value, and only one of them calls the
handler:

| How the value changes | `getValue()` afterwards | Value-change handler |
| --- | --- | --- |
| `setValue(index)` from code | `index` | not called |
| the user presses another option | the new index | called with the new index |
| the user presses the selected option | unchanged | not called |

`setValue(index)` selects an option from code and updates the radio buttons at
once. It does not call the handler, and it throws `std::out_of_range` when
`index` is not less than `getOptionCount()`. Selecting from code is how a
scene restores a saved value or resets the group: it is not a user choice, so
a reader of the handler would see a change that the user did not make.

Once an option is selected, the selection cannot be cleared: the radio
buttons never return to the empty state of a new group.

## The value-change handler

`setOnValueChange(handler)` stores a function that receives the index of the
newly selected option. It runs only when the user selects a different option;
pressing the selected option again does nothing, and neither `setValue()` nor
the selection made while the group is built runs it. Passing an empty function
removes the handler.

The handler runs on the frame's thread, inside the scene: keep it short.

## Builder options

Every `with...` method returns the builder, so they chain, and
`makeRadioGroup(parent, options)` builds and attaches the group.

| Call | Effect | Default |
| --- | --- | --- |
| `withValue(index)` | the option selected when the group is built; checked when it is built, `std::out_of_range` if it matches no option | no selection |
| `withOnValueChange(handler)` | the function called when the user selects another option | empty |
| `withPose(pose)` | the pose of the column | a default pose |
| `addOption(label)` | append an option to the list `makeRadioGroup()` appends to | empty |

`makeRadioGroup()` is the shortcut that appends the labels to the options
from `addOption()`, applies the pose, value and handler set with the `with...`
methods, then registers the group.

The rows of a page are laid out every frame, and the layout system writes the
position of each child, so inside a row the position given to `withPose()` is
replaced. Use it where the group is placed and moved by hand, outside a
container that arranges its children.

## In-app example

- Scene: `RadioGroupExamplePage` in
  `src/scenes/widgets/RadioGroupExamplePage.cpp`.
- By tap: **Home** -> **Widget gallery** -> **Selection** ->
  **RadioGroup page**.
- By name:
  `GETTING_STARTED_MAX_FRAMES=120 GETTING_STARTED_WIDGET=radio-group ./build/bin/getting_started`,
  which closes the window after 120 frames.
- Code: this is the whole `onEnter()` of the scene.

```cpp
// src/scenes/widgets/RadioGroupExamplePage.cpp
void RadioGroupExamplePage::onEnter(void)
{
    using RadioGroup = entities::RadioGroup;
    auto &registry    = getComponentRegistry();

    beginPage("RadioGroup");

    // One group for the three sizes: one value and one handler for the
    // set. Pressing the selected option again does nothing.
    {
        auto row = beginRow();
        RadioGroup::Builder builder(registry, *row);
        auto group = builder.makeRadioGroup(
            row, { "Small", "Medium", "Large" });
        group->setOnValueChange([](std::size_t index) {
            gallery::logger("Radio group: " + std::to_string(index))();
        });
        endRow(row, "Options", { group });
    }

    // setValue() selects from code. The dot moves, but the handler is
    // not called: only the button prints.
    {
        auto row = beginRow();
        RadioGroup::Builder builder(registry, *row);
        auto group =
            builder.makeRadioGroup(row, { "Low", "Medium", "High" });
        group->setOnValueChange([](std::size_t index) {
            gallery::logger("Level: " + std::to_string(index))();
        });

        entities::Button::Builder buttonBuilder(registry, *row);
        auto selectHigh = buttonBuilder.makeButton(
            row, "Select High",
            [group]() {
                gallery::logger("Button: setValue(2)")();
                group->setValue(2);
            },
            entities::Button::Color::Tonal, entities::Button::Shape::Round,
            entities::Button::Size::Small, false);
        endRow(row, "setValue", { group, selectHigh });
    }

    // The with... options: withValue() selects the option at
    // construction, withOnValueChange() sets the handler and withPose()
    // sets the pose of the column before makeRadioGroup() registers it.
    {
        auto row = beginRow();
        RadioGroup::Builder builder(registry, *row);
        auto period = builder.withPose(utility::graphic::PoseF())
                          .withValue(1)
                          .withOnValueChange([](std::size_t index) {
                              gallery::logger(
                                  "Period: " + std::to_string(index))();
                          })
                          .makeRadioGroup(row, { "Day", "Week", "Month" });
        endRow(row, "withValue", { period });
    }

    endPageWithBack("Selection page", [this]() {
        goToScene<gallery::SelectionPage>();
    });
}
```

Every interaction prints a `[gallery]` line on standard output:

| Click | Prints | On screen |
| --- | --- | --- |
| `Small`, `Medium` or `Large` | `[gallery] Radio group: 0`, `1` or `2` | The dot moves to the pressed option. Pressing the selected option again prints nothing. |
| `Select High` | `[gallery] Button: setValue(2)` | The dot moves to `High`. The group's handler is not called, so no `Level` line is printed: a change from code is not a user change. |
| `Low`, `Medium` or `High` | `[gallery] Level: 0`, `1` or `2` | The dot moves to the pressed option. Pressing the selected option again prints nothing. |
| `Day`, `Week` or `Month` | `[gallery] Period: 0`, `1` or `2` | `Week` is selected when the page opens, from `withValue(1)`. The dot moves to the pressed option. |
| `Selection page` | nothing | Returns to the family page; `Home` on that page returns to the start-up scene. |

## See also

- [guillaume `radio_group.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/entities/radio_group.hpp):
  the widget and its builder.
- [guillaume `components/radio_group.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/components/radio_group.hpp):
  the options, the selected index, the handler and `RowSpacing`.
- [guillaume `systems/radio_group.hpp`](https://github.com/etib-corp/guillaume/blob/19acdbf973e157be350bd5d71c0e2845b3a98c77/headers/guillaume/systems/radio_group.hpp):
  the selection, the layout and `select()`.
- [RadioButton](radio-button.md): one option of a group, used alone.
- Family page: [`SelectionPage`](../../src/scenes/gallery/SelectionPage.cpp)
- Gallery page: [widget gallery](../../README.md#guillaume-the-widget-gallery)
