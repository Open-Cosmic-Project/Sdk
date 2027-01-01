/*
 * SPDX-License-Identifier: LGPL-2.1-or-later
 * Copyright (C) 2026 OpenCosmicProject Contributors
 *
 * CosmicUI C ABI — Tokens semánticos de tema (puente hacia ui/theme_engine).
 * Respeta preferencias globales de accesibilidad (spec 9.2, 10.10 y 18.3).
 */

#ifndef COSMIC_UI_THEME_H
#define COSMIC_UI_THEME_H

#include "cosmic_ui_types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define COSMIC_UI_THEME_API_VERSION 1u

typedef enum CosmicUI_ColorScheme {
    COSMIC_UI_SCHEME_LIGHT               = 0,
    COSMIC_UI_SCHEME_DARK                = 1,
    COSMIC_UI_SCHEME_HIGH_CONTRAST_LIGHT = 2,
    COSMIC_UI_SCHEME_HIGH_CONTRAST_DARK  = 3,
    COSMIC_UI_COLOR_SCHEME_FORCE_32BIT = 0x7FFFFFFF /* fuerza tamaño de 4 bytes en cualquier compilador (-fshort-enums) */
} CosmicUI_ColorScheme;

typedef struct CosmicUI_ThemeTokens {
    size_t struct_size; /* regla 3 */
    CosmicUI_ColorScheme scheme;
    CosmicUI_Color       bg_primary;
    CosmicUI_Color       bg_surface;
    CosmicUI_Color       bg_elevated;
    CosmicUI_Color       fg_primary;
    CosmicUI_Color       fg_secondary;
    CosmicUI_Color       accent;
    CosmicUI_Color       on_accent;
    CosmicUI_Color       danger;
    CosmicUI_Color       warning;
    CosmicUI_Color       success;
    CosmicUI_Color       border;
    CosmicUI_Color       focus_ring;
    float                font_scale;
    float                corner_radius_sm;
    float                corner_radius_md;
    float                corner_radius_lg;
    bool                 reduced_motion;
    bool                 high_contrast;
} CosmicUI_ThemeTokens;

typedef void (*CosmicUI_ThemeChangedCallback)(const CosmicUI_ThemeTokens* tokens, void* user_data);

typedef struct CosmicUI_ThemeAPI_v1 {
    size_t   struct_size;
    uint32_t version;

    CosmicUI_Error (*get_tokens)(CosmicUI_ContextHandle ctx, CosmicUI_ThemeTokens* out_tokens);
    CosmicUI_Error (*set_change_callback)(
        CosmicUI_ContextHandle        ctx,
        CosmicUI_ThemeChangedCallback cb,
        void*                         user_data);
} CosmicUI_ThemeAPI_v1;

#ifdef __cplusplus
}
#endif

#endif /* COSMIC_UI_THEME_H */
