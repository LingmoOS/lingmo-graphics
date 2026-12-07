# lingmo-graphics

An independent style engine for LingmoOS. It parses a small, well-defined
subset of CSS, resolves it against a widget tree, and exposes typed computed
styles and theme variables. A separate reference layer adds lightweight
widgets and a software renderer for demos and tests.

`lingmo-graphics` does not depend on `lingmo-sdk`, Skia or Qt. The public
namespace is `Lingmo::render`. Existing SDK controls are not modified; the SDK
will consume this library as an optional dependency behind new, opt-in widgets.

## What is included

- `lingmo-graphics` — the engine: parser, selectors, cascade, custom
  properties, typed values, theme variables. Standard library only.
- `lingmo-graphics-reference` — reference widgets (`Button`, `Label`,
  `CheckBox`, `Switch`, `TextField`) and a supersampled software canvas backed
  by FreeType and libpng.
- `lingmo-graphics-demo` — renders the same widget tree in light and dark
  themes to `demo-light.png` and `demo-dark.png`.

## Build

```sh
cmake -S . -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure
./build/examples/demo/lingmo-graphics-demo
```

The demo looks for `examples/demo/theme.css`. Pass another theme file and an
output directory as arguments:

```sh
./build/examples/demo/lingmo-graphics-demo my-theme.css /tmp/lingmo-demo
```

## Using the engine

```cpp
#include <lingmo/graphics/resolver.h>
#include <lingmo/graphics/style_sheet.h>
#include <lingmo/graphics/theme.h>

using namespace Lingmo::render;

const ParseResult parsed = StyleSheet::parse(cssText);
if (!parsed.ok())
    report(parsed.errors);

const StyleNode root = StyleNode::root(/* dark = */ true);
const StyleResolver resolver(parsed.sheet, root);

StyleNode button;
button.type = "Button";
button.classes = {"primary"};
button.states = {"hover"};

const ComputedStyle style = resolver.compute(button);
const Theme theme = Theme::fromStyleSheet(parsed.sheet, /* dark = */ true);
```

`StyleNode` is plain data. A toolkit adapter fills `type`, `id`, `classes`,
`states` and `parent` from its own widget; the engine never includes toolkit
headers.

## CSS subset

Supported:

- Comments, rule sets, multiple selectors per rule.
- Compound selectors: `Button`, `.primary`, `#save`, `Button.primary#save:hover`.
- State pseudo-classes: `:hover`, `:focus`, `:disabled`, `:checked`, `:active`.
- Cascade by specificity (`id` > `class`/state > `type`) and source order.
- Custom properties on `:root` and `:root.dark`, plus `var(--name, fallback)`.
- Properties: `color`, `background-color`, `border-color`, `border-width`,
  `border-radius`, `font-size`, `font-family`, `font-weight`, `opacity`.
- Values: `#rgb`, `#rgba`, `#rrggbb`, `#rrggbbaa`, `rgb()`, `rgba()`,
  `transparent`, `px`, `%`, `em`, unitless zero.

Not supported in the first version: combinators (`>`, `+`, `~`, descendant),
attribute selectors, pseudo-elements, at-rules, `!important` semantics (it is
stripped), and layout properties such as `width`, `height`, `display`, `flex`
or `grid`. The engine is a styling system, not a CSS layout engine.

## Theme variables

A theme is a style sheet whose `:root` block declares variables. The reference
widgets understand these names:

| Variable | Meaning |
| --- | --- |
| `--background` | Window/page background |
| `--panel` | Card or panel background |
| `--text` | Primary text |
| `--muted` | Secondary text |
| `--disabled-text` | Disabled text |
| `--highlight` | Accent, checked controls |
| `--highlighted-text` | Text on the accent colour |
| `--button-background`, `--button-hover` | Button surfaces |
| `--field-background`, `--border` | Input surfaces |
| `--placeholder-text` | Empty input text |
| `--switch-track`, `--switch-handle` | Switch colours |
| `--radius-small`, `--radius-medium` | Corner radii |
| `--font-size` | Default text size |

Third-party themes are ordinary `.css` files using the same subset. See
`examples/demo/theme.css` for a complete light/dark example.

## SDK integration (planned)

The SDK will add an optional `LINGMO_SDK_CSS` build option and new opt-in
widgets that wrap `StyleContext`, `Widget` and the engine. Applications keep
using the existing controls by default, or choose the CSS-styled widgets; both
can coexist. No existing control is modified.

## License

GPL-3.0-or-later. See `LICENSE`.
