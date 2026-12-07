# Writing a theme

A theme is a `.css` file using the subset below. Validate it with:

```sh
lingmo-graphics-validate my-theme.css
```

The validator prints every error as `file:line:column: [code] message` and
exits non-zero when a sheet has errors.

## Theme variables

Declare variables on `:root` and override them for the dark variant:

```css
:root {
    --background: #f4f5f7;
    --text: #1f2328;
    --highlight: #3b82f6;
    --radius-medium: 10px;
    --font-size: 14px;
}

:root.dark {
    --background: #16181c;
    --text: #eef1f5;
}
```

Variables may reference other variables: `--ink: var(--text, #000000);`.
Cycles are detected and do not hang.

## Selectors

- `Button` — by type
- `.primary` — by class
- `#save` — by id
- `Button.primary#save:hover` — compound
- States: `:hover`, `:focus`, `:disabled`, `:checked`, `:active`

Not supported: descendant/child/sibling combinators, attribute selectors,
pseudo-elements and at-rules. A rule that uses them is rejected and reported;
the rest of the sheet still loads.

Specificity follows CSS: id > class/state > type; ties use source order.
`!important` is stripped but has no extra precedence.

## Properties

| Property | Values |
| --- | --- |
| `color`, `background-color`, `border-color` | `#rgb`, `#rgba`, `#rrggbb`, `#rrggbbaa`, `rgb()`, `rgba()`, named colours, `transparent` |
| `border-width` | number or length |
| `border-radius` | length |
| `font-size` | length |
| `font-family` | string |
| `font-weight` | `normal`, `bold`, `lighter`, `bolder`, 1–1000 |
| `opacity` | 0–1 |

Lengths accept `px`, `%`, `em` and unitless numbers. Percentages resolve
against the widget height for radii, `em` against the font size.

Custom properties (`--name`) are allowed on any rule and inherit.

## Reference widget variables

| Variable | Used by |
| --- | --- |
| `--background` | Page background in the demo |
| `--panel` | Card background |
| `--text` | Primary text |
| `--muted` | Secondary text |
| `--disabled-text` | Disabled text |
| `--highlight`, `--highlighted-text` | Accent and text on it |
| `--button-background`, `--button-hover` | Buttons |
| `--field-background`, `--border` | Inputs and outlines |
| `--placeholder-text` | Empty input text |
| `--switch-track`, `--switch-handle` | Switches |
| `--radius-small`, `--radius-medium` | Corner radii |
| `--font-size` | Default text size |

## Example

```css
Button {
    background-color: var(--button-background);
    color: var(--text);
    border-radius: var(--radius-medium);
}

Button.primary {
    background-color: var(--highlight);
    color: var(--highlighted-text);
}

Button.primary:hover {
    background-color: #2563eb;
}

Button:disabled {
    color: var(--disabled-text);
    opacity: 0.6;
}

TextField {
    background-color: var(--field-background);
    border-color: var(--border);
    border-width: 1px;
    border-radius: var(--radius-medium);
}
```

## Fluent UI tokens

`themes/fluent.css` is a working example that keeps Microsoft Fluent UI v9's
token names (`--colorNeutralBackground1`, `--borderRadiusMedium`,
`--fontSizeBase300`, ...). Custom property names are case-sensitive, so the
camel-cased Fluent names resolve exactly as written. The reference aliases
(`--background`, `--highlight`, ...) derive from those tokens for both the
light and dark themes.

## Fonts in the demo

The reference text engine uses, in order:

- `LINGMO_GRAPHICS_FONT` (primary)
- Noto Sans, DejaVu Sans, Liberation Sans
- `LINGMO_GRAPHICS_FONT_FALLBACK` (CJK)
- Noto Sans CJK, WenQuanYi Zen Hei / Micro Hei, Droid Sans Fallback

Set the environment variables to override them.
