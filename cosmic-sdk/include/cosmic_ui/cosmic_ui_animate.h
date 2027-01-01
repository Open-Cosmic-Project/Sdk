/*
 * SPDX-License-Identifier: LGPL-2.1-or-later
 * Copyright (C) 2026 OpenCosmicProject Contributors
 *
 * CosmicUI C ABI — Animaciones ligeras con respeto automático a reduced_motion.
 */

#ifndef COSMIC_UI_ANIMATE_H
#define COSMIC_UI_ANIMATE_H

#include "cosmic_ui_types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define COSMIC_UI_ANIMATE_API_VERSION 1u

typedef enum CosmicUI_CurveKind {
    COSMIC_UI_CURVE_LINEAR       = 0,
    COSMIC_UI_CURVE_EASE         = 1,
    COSMIC_UI_CURVE_EASE_IN      = 2,
    COSMIC_UI_CURVE_EASE_OUT     = 3,
    COSMIC_UI_CURVE_EASE_IN_OUT  = 4,
    COSMIC_UI_CURVE_CUBIC_BEZIER = 5,
    COSMIC_UI_CURVE_SPRING       = 6,
    COSMIC_UI_CURVE_KIND_FORCE_32BIT = 0x7FFFFFFF /* fuerza tamaño de 4 bytes en cualquier compilador (-fshort-enums) */
} CosmicUI_CurveKind;

typedef struct CosmicUI_AnimOptions {
    size_t struct_size; /* regla 3 */
    uint32_t                duration_ms;
    uint32_t                delay_ms;
    int32_t                 iterations; /* -1 = infinito */
    bool                    auto_reverse;
    CosmicUI_CurveKind      curve;
    float                   bezier[4]; /* x1, y1, x2, y2 */
    float                   spring_stiffness;
    float                   spring_damping;
    float                   spring_mass;
    CosmicUI_FrameRateRange frame_rate;
} CosmicUI_AnimOptions;

typedef void (*CosmicUI_AnimFrameCallback)(float progress, void* user_data);
typedef void (*CosmicUI_AnimFinishCallback)(bool completed, void* user_data);

typedef struct CosmicUI_AnimateAPI_v1 {
    size_t   struct_size;
    uint32_t version;

    CosmicUI_Error (*create)(
        CosmicUI_ContextHandle      ctx,
        const CosmicUI_AnimOptions* options,
        CosmicUI_AnimatorHandle*    out_anim);
    void           (*destroy)(CosmicUI_AnimatorHandle anim);
    CosmicUI_Error (*set_on_frame)(CosmicUI_AnimatorHandle anim, CosmicUI_AnimFrameCallback cb, void* user_data);
    CosmicUI_Error (*set_on_finish)(CosmicUI_AnimatorHandle anim, CosmicUI_AnimFinishCallback cb, void* user_data);
    CosmicUI_Error (*play)(CosmicUI_AnimatorHandle anim);
    CosmicUI_Error (*pause)(CosmicUI_AnimatorHandle anim);
    CosmicUI_Error (*cancel)(CosmicUI_AnimatorHandle anim);
} CosmicUI_AnimateAPI_v1;

#ifdef __cplusplus
}
#endif

#endif /* COSMIC_UI_ANIMATE_H */
