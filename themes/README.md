# Themes

- `fluent.css` derives from the Microsoft Fluent UI v9 design tokens (MIT).
- `material-you.css` derives from the Material Design 3 baseline palette and
  the token names used by BeerCSS (MIT).

Both are hand-adapted to the properties supported by the engine and the
reference widgets; they do not load the original library stylesheets.

## fluent.css

A native port of the Microsoft Fluent UI v9 web design tokens, mapped onto the
lingmo-graphics CSS subset and reference widgets.

- Token names match Fluent UI (`--colorNeutralBackground1`,
  `--borderRadiusMedium`, `--fontSizeBase300`, ...).
- `:root` holds the light theme and `:root.dark` the dark theme; the reference
  widget aliases (`--background`, `--highlight`, ...) derive from the Fluent
  tokens.
- Component rules cover Button (default, primary, secondary, outline, subtle,
  hover, pressed, disabled), CheckBox, Switch and TextField.

Render it with the demo:

```sh
./build/examples/demo/lingmo-graphics-demo themes/fluent.css /tmp/fluent-demo
```

The token values are adapted from
[Microsoft Fluent UI](https://github.com/microsoft/fluentui), which is
distributed under the MIT License. This file keeps the same token names so
future Fluent releases can be compared directly.
