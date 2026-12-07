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
- `Panel Button` — descendant; `Panel > Button` — direct child
- `Button + Button` — adjacent sibling; `Button ~ Label` — any following sibling
- States: `:hover`, `:focus`, `:disabled`, `:checked`, `:active`
- `:is(.primary, .secondary)` and `:where(...)` — match any argument;
  `:where()` adds no specificity
- `:not(.muted)` — exclude nodes matching any argument
- `[disabled]`, `[type="checkbox"]`, `[role~=chip]`, `[href^="https"]`,
  `[href$=".css"]`, `[title*="Lingmo"]` — attribute selectors

Hosts set attributes through `Widget::setAttribute()`; a widget in the
`disabled` state reflects that state as a `disabled` attribute automatically,
so ported themes using `[disabled]` keep working.

Specificity is the sum of the compounds; each id counts 100, each
class/state/attribute 10 and each type 1.

Not supported: pseudo-elements. A rule that uses them is rejected and reported; the rest of
the sheet still loads. At-rules are rejected except `@keyframes`.

## Animations

`@keyframes` holds `from`, `to` and percentage steps. The `animation` shorthand
takes name, duration, delay, iteration count (`infinite` included), timing
function, direction (`normal`, `reverse`, `alternate`, `alternate-reverse`) and
fill mode (`none`, `forwards`, `backwards`, `both`):

```css
@keyframes pulse {
    from { opacity: 1; }
    50%  { opacity: 0.4; }
    to   { opacity: 1; }
}

Spinner {
    animation: pulse 1s ease-in-out infinite alternate;
}
```

The separate `animation-name`, `animation-duration`, `animation-delay`,
`animation-iteration-count`, `animation-timing-function`,
`animation-direction` and `animation-fill-mode` properties work too. Keyframe
steps animate the same typed properties as transitions; variables resolve
inside them.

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
| `transition` | property, duration, delay and timing function, comma separated |
| `transition-property`, `transition-duration`, `transition-delay`, `transition-timing-function` | longhands |
| `animation` | name, duration, delay, iteration count, timing, direction, fill mode |
| `animation-*` | the matching longhands |

Lengths accept `px`, `%`, `em`, `rem` and unitless numbers. Percentages resolve
against the widget height for radii; `em` and `rem` against the font size
(reference widgets approximate the root size with the element size).

`calc()` supports `+`, `-`, `*`, `/`, parentheses, numbers and `px`, `%`, `em`
and `rem` terms:

```css
:root { --gutter: 8px; }

Panel {
    border-radius: calc(var(--gutter) * 2);
    font-size: calc(1em + 2px);
}
```

Mixing percentages and absolute units (`calc(50% - 8px)`) cannot be reduced to
one length and is rejected; multiplication and division require a unitless
operand.

Custom properties (`--name`) are allowed on any rule and inherit. `var()` is
substituted inside a value, so `transition: all var(--duration) ease` works.

## Transitions

`transition` animates the properties above when a widget's states change, so a
hover or focus layer fades instead of switching:

```css
Button {
    background-color: var(--primary);
    transition: background-color 200ms ease, color 200ms ease;
}

Button:hover {
    background-color: var(--primary-hover);
}
```

Durations are `ms` or `s`; the timing function accepts `linear`, `ease`,
`ease-in`, `ease-out`, `ease-in-out`, `cubic-bezier(x1, y1, x2, y2)`,
`steps(count, start|end)`, `step-start` and `step-end`.

## Media queries

`@media` blocks are parsed and evaluated per state:

```css
@media (prefers-color-scheme: dark) {
    Button { background-color: #cfbcff; }
}

@media (prefers-reduced-motion: reduce) {
    Button, CheckBox, Switch { transition: none; }
}
```

Supported features are `prefers-color-scheme: light|dark` and
`prefers-reduced-motion: reduce|no-preference`; `screen`/`all` media types and
`and` combinations work. Other queries (including `print`) are parsed but never
match. The dark flag comes from the root node (`:root.dark`); reduced motion is
set on the context with `StyleContext::setReducedMotion()` or passed to the
`StyleResolver` constructor. Nested at-rules inside `@media` are rejected. Delays
and several comma-separated transitions are supported, as are the four longhand
properties. The shorthand resets the longhands, as in CSS.

Widgets advance their transitions with `Widget::advance(seconds)`; call
`isAnimating()` to know when to stop requesting frames. The reference demo
renders one static frame, while a windowed host (such as `lingmo-app-demo`)
ticks the tree once per rendered frame.

Controls also read `stateWeight("checked")`, an eased 0–1 weight driven by the
same duration, for movement that is not a CSS property: a switch thumb crossing
its track and a check mark fading in.

Repeating animations keep requesting frames until the host stops ticking, so
use `infinite` deliberately.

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
