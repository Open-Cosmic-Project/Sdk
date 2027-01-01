/*
 * SPDX-License-Identifier: LGPL-3.0-or-later
 * Copyright (C) 2026 OpenCosmicProject Contributors
 *
 * CosmicUI C ABI — Materiales adaptativos y efecto cristal (glass-core / D-49).
 * Degrada limpiamente de GPU Vulkan (EXQUISITE) a color/borde/sombra (SMOOTH).
 */

#ifndef COSMIC_UI_MATERIAL_H
#define COSMIC_UI_MATERIAL_H

#include "cosmic_ui_types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define COSMIC_UI_MATERIAL_API_VERSION 1u

typedef enum CosmicUI_MaterialLevel {
  COSMIC_UI_MAT_LEVEL_EXQUISITE =
      0, /* Refracción física + blur Vulkan (gama alta) */
  COSMIC_UI_MAT_LEVEL_GENTLE = 1, /* Blur simplificado + sombra (gama media) */
  COSMIC_UI_MAT_LEVEL_SMOOTH = 2, /* Fallback sólido: color + borde + sombra */
  COSMIC_UI_MATERIAL_LEVEL_FORCE_32BIT =
      0x7FFFFFFF /* fuerza tamaño de 4 bytes en cualquier compilador
                    (-fshort-enums) */
} CosmicUI_MaterialLevel;

typedef enum CosmicUI_MaterialStyle {
  COSMIC_UI_MAT_ULTRA_THIN = 0,
  COSMIC_UI_MAT_THIN = 1,
  COSMIC_UI_MAT_REGULAR = 2,
  COSMIC_UI_MAT_THICK = 3,
  COSMIC_UI_MAT_ULTRA_THICK = 4,
  COSMIC_UI_MAT_SOLID = 5,
  COSMIC_UI_MATERIAL_STYLE_FORCE_32BIT =
      0x7FFFFFFF /* fuerza tamaño de 4 bytes en cualquier compilador
                    (-fshort-enums) */
} CosmicUI_MaterialStyle;

typedef struct CosmicUI_MaterialAPI_v1 {
  size_t struct_size;
  uint32_t version;

  bool (*is_supported)(CosmicUI_ContextHandle ctx);
  CosmicUI_MaterialLevel (*get_device_level)(CosmicUI_ContextHandle ctx);

  CosmicUI_Error (*create)(CosmicUI_ContextHandle ctx,
                           CosmicUI_MaterialStyle style,
                           CosmicUI_MaterialHandle *out_mat);
  void (*destroy)(CosmicUI_MaterialHandle mat);

  CosmicUI_Error (*set_style)(CosmicUI_MaterialHandle mat,
                              CosmicUI_MaterialStyle style);
  CosmicUI_Error (*get_style)(CosmicUI_MaterialHandle mat,
                              CosmicUI_MaterialStyle *out_style);
  CosmicUI_Error (*set_tint_color)(CosmicUI_MaterialHandle mat,
                                   CosmicUI_Color color);
  CosmicUI_Error (*set_blur_sigma)(CosmicUI_MaterialHandle mat, float sigma_vp);
  CosmicUI_Error (*set_refraction_index)(CosmicUI_MaterialHandle mat,
                                         float ior);
  CosmicUI_Error (*set_corner_radius)(CosmicUI_MaterialHandle mat,
                                      float radius_vp);
  CosmicUI_Error (*set_apply_shadow)(CosmicUI_MaterialHandle mat,
                                     bool apply_shadow);
  CosmicUI_Error (*set_interactive)(CosmicUI_MaterialHandle mat,
                                    bool interactive);

  CosmicUI_Error (*light_create)(CosmicUI_Color color,
                                 CosmicUI_LightEffectHandle *out_light);
  void (*light_destroy)(CosmicUI_LightEffectHandle light);
  CosmicUI_Error (*set_light_effect)(CosmicUI_MaterialHandle mat,
                                     CosmicUI_LightEffectHandle light_or_null);
} CosmicUI_MaterialAPI_v1;

#ifdef __cplusplus
}
#endif

#endif /* COSMIC_UI_MATERIAL_H */
