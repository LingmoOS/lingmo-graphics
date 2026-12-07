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
- CMake package, pkg-config files, Debian packaging, CI with sanitizers and a
  parser fuzz target.
