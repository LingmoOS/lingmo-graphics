# Changelog

## 0.3.0

- `transform` parsing and rendering: `translate()`/`translateX()`/
  `translateY()`, `scale()`/`scaleX()`/`scaleY()`, `rotate()` (`deg`, `rad`,
  `grad`, `turn`) and `matrix()`, composed left to right around
  `transform-origin` (keywords or lengths). `Widget::paint()` renders a
  transformed subtree to an offscreen `Canvas` and blits it back with
  `Canvas::drawImageTransformed()`.
- `Canvas::setOrigin()` lets offscreen painting keep absolute widget bounds.
- `box-shadow: inset` layers now render through `Canvas::fillInsetShadow()`,
  clipped to the element's rounded shape and painted above the background but
  below the border and text for Button and TextField.
- Pseudo-elements and a full flex layout engine remain unsupported by design;
  the reference tree keeps explicit widget bounds.
- Version 0.3.0.

## 0.2.0

- `@supports` blocks with `(property: value)` conditions joined by `and`/`or`
  and negated with `not`, evaluated against the declarations the resolver
  understands.
- `@import` and `StyleSheet::parseFile()`: imports resolve relative to the
  importing file, keep source order, and report cycles, missing files and
  over-deep chains as `ImportFailed`. `ParseOptions::maxImportDepth` guards the
  chain.
- Box-model parsing into `ComputedStyle`: `padding`/`margin` shorthands and
  longhands, `width`, `height`, `min-*`, `max-*`, `gap`, `display`,
  `flex-direction`, `justify-content`, `align-items` and `flex-wrap`.
  `display: none` now hides a widget subtree from `Widget::paint()`.
- Reference widgets apply padding to their content box for captions, labels,
  check-box text and text-field input.
- `box-shadow` parsing (multiple layers, `inset`, colour, blur, spread) and
  `Canvas::fillShadow()` soft rendering; Button and TextField paint their outer
  shadows. Inset shadows are parsed but not painted, and `transform` and
  pseudo-elements remain unsupported by design.
- The theme validator uses `parseFile()`, so validated themes may use imports.
- Version 0.2.0.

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
