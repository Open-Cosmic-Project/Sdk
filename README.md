# Sdk

SDK oficial de CosmicOS: el kit para desarrollar apps `.sps`.

| Crate | Qué es |
|---|---|
| `CosmicSDK` | Biblioteca general (SDK) para desarrollar apps en CosmicOS y derivados |
| `CosmicUI` | Framework grafico para C, Rust y C++ pensado para desarrollar interfaces graficas para App's en CosmicOS |
| `CosmicABI` | ABI base versionada en C, pensada para identificar intercompatibilidad de apps segun la versión del SO y la ABI de este |

```text
sdk/cosmic-sdk
├── Cargo.toml
├── .gitkeep
├── include
│   ├── cosmic.h
│   └── cosmic_ui
│       ├── cosmic_ui.abi.json
│       ├── cosmic_ui_accessibility.h
│       ├── cosmic_ui_animate.h
│       ├── cosmic_ui_attributes.h
│       ├── cosmic_ui_dialog.h
│       ├── cosmic_ui_focus.h
│       ├── cosmic_ui_gesture.h
│       ├── cosmic_ui.h
│       ├── cosmic_ui_input.h
│       ├── cosmic_ui_interface.h
│       ├── cosmic_ui_material.h
│       ├── cosmic_ui_node.h
│       ├── cosmic_ui_surface.h
│       ├── cosmic_ui_theme.h
│       ├── cosmic_ui_types.h
│       └── README.md
├── src
│   ├── bindings
│   ├── core_api
│   ├── graphics_profile.rs
│   ├── lib.rs
│   ├── ui_components
│   └── web_view.rs
└── tests
    ├── abi_check_c.c
    ├── abi_check_cpp.cpp
    ├── abi_layout.c
    └── abi_smoke_c.c
```

La interfaz recomendada es CosmicUI; sin Qt6 ni GTK4.

Ver **[NOTICE](https://github.com/Open-Cosmic-Project/Sdk/blob/eventhorizon/NOTICE.md)** para las atribuciones y alcance de la inspiración en ArkUI/OpenHarmony SDK en el proyecto :3

## Licencia

**LGPL-3.0-or-later**, para que las apps de terceros puedan usarlo sin ceder su propio código pero manteniendo el copyleft sobre la cualquier modificación en el código del SDK.
