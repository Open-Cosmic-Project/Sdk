/*
 * SPDX-License-Identifier: LGPL-2.1-or-later
 * Copyright (C) 2026 OpenCosmicProject Contributors
 *
 * CosmicUI C ABI — Tipos fundamentales, handles opacos y códigos de error.
 * Diseñado desde cero (clean-room) para CosmicOS (spec secciones 7.1, 9, 11, 18).
 */

#ifndef COSMIC_UI_TYPES_H
#define COSMIC_UI_TYPES_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* --------------------------------------------------------------------------
 * Versionado de ABI (spec 7.1: X.Y.Z, independiente de la versión del OS)
 * -------------------------------------------------------------------------- */

#define COSMIC_UI_ABI_MAJOR 0u
#define COSMIC_UI_ABI_MINOR 1u
#define COSMIC_UI_ABI_PATCH 0u

#define COSMIC_UI_ABI_PACK(major, minor, patch) \
    ((((uint32_t)(major) & 0xFFu) << 16) |      \
     (((uint32_t)(minor) & 0xFFu) << 8)  |      \
      ((uint32_t)(patch) & 0xFFu))

#define COSMIC_UI_ABI_VERSION \
    COSMIC_UI_ABI_PACK(COSMIC_UI_ABI_MAJOR, COSMIC_UI_ABI_MINOR, COSMIC_UI_ABI_PATCH)

#define COSMIC_UI_ABI_MAJOR_OF(v) (((uint32_t)(v) >> 16) & 0xFFu)
#define COSMIC_UI_ABI_MINOR_OF(v) (((uint32_t)(v) >> 8)  & 0xFFu)
#define COSMIC_UI_ABI_PATCH_OF(v)  ((uint32_t)(v)        & 0xFFu)

/* Visibilidad de símbolos exportados */
#if defined(_WIN32) || defined(__CYGWIN__)
#  define COSMIC_UI_API __declspec(dllexport)
#elif defined(__GNUC__) || defined(__clang__)
#  define COSMIC_UI_API __attribute__((visibility("default")))
#else
#  define COSMIC_UI_API
#endif

/* --------------------------------------------------------------------------
 * Códigos de error explícitos (0 = éxito, negativos = error)
 * -------------------------------------------------------------------------- */

typedef enum CosmicUI_Error {
    COSMIC_UI_OK                     = 0,
    COSMIC_UI_ERR_INVALID_ARG        = -1,
    COSMIC_UI_ERR_NULL_HANDLE        = -2,
    COSMIC_UI_ERR_OUT_OF_MEMORY      = -3,
    COSMIC_UI_ERR_NOT_SUPPORTED      = -4,
    COSMIC_UI_ERR_WRONG_THREAD       = -5,
    COSMIC_UI_ERR_NODE_DISPOSED      = -6,
    COSMIC_UI_ERR_ALREADY_ATTACHED   = -7,
    COSMIC_UI_ERR_NOT_ATTACHED       = -8,
    COSMIC_UI_ERR_INVALID_STATE      = -9,
    COSMIC_UI_ERR_PERMISSION_DENIED  = -10,
    COSMIC_UI_ERR_BUFFER_TOO_SMALL   = -11,
    COSMIC_UI_ERR_ABI_MISMATCH       = -12,
    COSMIC_UI_ERR_ACCESSIBILITY_DENY = -13,
    COSMIC_UI_ERR_SURFACE_LOST       = -14,
    COSMIC_UI_ERR_TYPE_MISMATCH      = -15,
    COSMIC_UI_ERR_NOT_FOCUSABLE      = -16,
    COSMIC_UI_ERR_INTERNAL           = -100
} CosmicUI_Error;

/* --------------------------------------------------------------------------
 * Handles opacos — ningún layout interno se expone a las apps
 * -------------------------------------------------------------------------- */

typedef struct CosmicUI_Context      CosmicUI_Context;
typedef struct CosmicUI_Node         CosmicUI_Node;
typedef struct CosmicUI_Material     CosmicUI_Material;
typedef struct CosmicUI_LightEffect  CosmicUI_LightEffect;
typedef struct CosmicUI_Surface      CosmicUI_Surface;
typedef struct CosmicUI_Gesture      CosmicUI_Gesture;
typedef struct CosmicUI_Animator     CosmicUI_Animator;
typedef struct CosmicUI_Dialog       CosmicUI_Dialog;
typedef struct CosmicUI_A11yProvider CosmicUI_A11yProvider;
typedef struct CosmicUI_A11yElement  CosmicUI_A11yElement;
typedef struct CosmicUI_A11yEvent    CosmicUI_A11yEvent;

typedef CosmicUI_Context*      CosmicUI_ContextHandle;
typedef CosmicUI_Node*         CosmicUI_NodeHandle;
typedef CosmicUI_Material*     CosmicUI_MaterialHandle;
typedef CosmicUI_LightEffect*  CosmicUI_LightEffectHandle;
typedef CosmicUI_Surface*      CosmicUI_SurfaceHandle;
typedef CosmicUI_Gesture*      CosmicUI_GestureHandle;
typedef CosmicUI_Animator*     CosmicUI_AnimatorHandle;
typedef CosmicUI_Dialog*       CosmicUI_DialogHandle;
typedef CosmicUI_A11yProvider* CosmicUI_A11yProviderHandle;
typedef CosmicUI_A11yElement*  CosmicUI_A11yElementHandle;
typedef CosmicUI_A11yEvent*    CosmicUI_A11yEventHandle;

typedef uint64_t CosmicUI_NodeId;
#define COSMIC_UI_NODE_ID_INVALID ((CosmicUI_NodeId)0u)

/* --------------------------------------------------------------------------
 * Cadenas UTF-8 sin copia obligatoria de '\0' (friendly para Rust/Zig/C)
 * -------------------------------------------------------------------------- */

typedef struct CosmicUI_StringView {
    const char* ptr; /* UTF-8, puede no terminar en '\0' */
    size_t      len; /* Longitud en bytes */
} CosmicUI_StringView;

typedef struct CosmicUI_StringBuf {
    char*  ptr;      /* Buffer propiedad del llamador */
    size_t capacity; /* Capacidad total en bytes */
    size_t out_len;  /* Bytes escritos (o requeridos si BUFFER_TOO_SMALL) */
} CosmicUI_StringBuf;

/* --------------------------------------------------------------------------
 * Tipos geométricos, color, longitud y dirección de texto (i18n / RTL, D-49)
 * -------------------------------------------------------------------------- */

typedef uint32_t CosmicUI_Color; /* Formato 0xAARRGGBB */

typedef struct CosmicUI_Point {
    float x;
    float y;
} CosmicUI_Point;

typedef struct CosmicUI_Size {
    float width;
    float height;
} CosmicUI_Size;

typedef struct CosmicUI_Rect {
    float x;
    float y;
    float width;
    float height;
} CosmicUI_Rect;

typedef struct CosmicUI_Insets {
    float top;
    float right;
    float bottom;
    float left;
} CosmicUI_Insets;

typedef struct CosmicUI_FrameRateRange {
    uint32_t min_fps;
    uint32_t max_fps;
    uint32_t expected_fps;
} CosmicUI_FrameRateRange;

typedef enum CosmicUI_LengthUnit {
    COSMIC_UI_UNIT_VP      = 0, /* Píxeles virtuales (independientes de densidad) */
    COSMIC_UI_UNIT_PX      = 1, /* Píxeles físicos */
    COSMIC_UI_UNIT_PERCENT = 2, /* Porcentaje [0..100] */
    COSMIC_UI_UNIT_AUTO    = 3  /* Calculado por el motor de layout */
} CosmicUI_LengthUnit;

typedef struct CosmicUI_Length {
    float               value;
    CosmicUI_LengthUnit unit;
} CosmicUI_Length;

typedef enum CosmicUI_Direction {
    COSMIC_UI_DIR_AUTO = 0,
    COSMIC_UI_DIR_LTR  = 1,
    COSMIC_UI_DIR_RTL  = 2
} CosmicUI_Direction;

typedef struct CosmicUI_Locale {
    CosmicUI_StringView language_tag; /* BCP 47, ej. "es-CO", "en-US", "ar" */
    CosmicUI_Direction  direction;
} CosmicUI_Locale;

#ifdef __cplusplus
}
#endif

#endif /* COSMIC_UI_TYPES_H */
