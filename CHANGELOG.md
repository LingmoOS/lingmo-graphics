# Changelog

## 0.1.0

- Independent, dependency-free style engine in the `Lingmo::render` namespace.
- CSS subset: compound selectors, states, specificity, cascade, custom
  properties with inheritance, `:root`/`:root.dark` themes.
- Typed `Theme` access and `ComputedStyle` with colours, radii, fonts and
  opacity.
- Parser resource limits and machine-readable error codes.
- Reference widgets (Button, Label, CheckBox, Switch, TextField) and a
  supersampled software canvas with FreeType text and libpng output.
- Software-rendered light/dark demo and `lingmo-graphics-validate`.
- Fluent UI v9 token theme (`themes/fluent.css`) with Fluent Button,
  CheckBox, Switch and TextField styling plus a two-colour focus ring.
- `Canvas` can render at a device scale for crisp HiDPI output; the original
  constructor is kept for ABI compatibility.
- Material Design 3 theme (`themes/material-you.css`) with BeerCSS token names,
  state-layer colours and Material shapes for the reference widgets.
- `transition` shorthand and longhands with durations, delays and CSS timing
  functions, including `cubic-bezier()`. Widgets interpolate colours, radii,
  widths, font size/weight and opacity when states change, advance through
  `Widget::advance()`, and expose `stateWeight()` for the switch thumb and
  check mark. `var()` is now substituted inside composite values.
- `@keyframes` parsing and the `animation` shorthand and longhands: iteration
  counts (including `infinite`), direction, fill mode, delays and timing
  functions. Keyframe steps animate the same typed properties and resolve
  variables.
- Selector functions `:is()`, `:where()` and `:not()` with CSS specificity, and
  `steps()`/`step-start`/`step-end` timing functions for transitions and
  animations.
- `rem` length units alongside `px`, `%` and `em`.
- Attribute selectors (`[disabled]`, `[type="checkbox"]`, `[role~=chip]`,
  `[href^=...]`, `[href$=...]`, `[title*=...]`), `Widget::setAttribute()` and
  automatic `disabled` attribute reflection.
- Descendant (space), child (`>`) and sibling (`+`, `~`) combinators, matched
  right-to-left through the `StyleNode` ancestor and previous-sibling chains;
  specificity sums the compounds.
- `calc()` for lengths with `+`, `-`, `*`, `/`, parentheses and matching
  `px`/`%`/`em`/`rem` units; mixed percentage and absolute expressions are
  rejected.
- `@media` blocks for `prefers-color-scheme` and `prefers-reduced-motion`, with
  `StyleResolver`/`StyleContext::setReducedMotion()` and dark mode taken from
  the root node. Other media queries parse but never match.
- CMake package, pkg-config files, Debian packaging, CI with sanitizers and a
  parser fuzz target.
