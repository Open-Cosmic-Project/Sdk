/*
 * SPDX-License-Identifier: LGPL-2.1-or-later
 * Copyright (C) 2026 OpenCosmicProject Contributors
 *
 * CosmicUI C ABI — Tipos fundamentales, handles opacos y códigos de error.
 * Diseño independiente para CosmicOS (spec secciones 7.1, 9, 11, 18), inspirado en la interfaz
 * nativa de ArkUI de OpenHarmony; no se copió código ni cabeceras.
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
 * Reglas de ABI (propuestas en la revisión del 31 de dic. de 2026; D-55)
 *
 *  1. Los `enum` que cruzan la ABI llevan un centinela `*_FORCE_32BIT` (0x7FFFFFFF):
 *     así miden 4 bytes con cualquier compilador. Un valor desconocido recibido de
 *     un runtime más nuevo debe tratarse como «no soportado», nunca como error fatal.
 *  2. Los handles son enteros de 64 bits opacos (índice + generación), no punteros.
 *     0 es siempre inválido. Un handle ya liberado devuelve COSMIC_UI_ERR_NODE_DISPOSED
 *     (o el error del tipo correspondiente) en lugar de ser comportamiento indefinido.
 *  3. Toda struct extensible empieza con `size_t struct_size`. Quien la rellena la
 *     inicializa con sizeof (macro COSMIC_UI_INIT_STRUCT); quien la lee solo toca
 *     campos que caben dentro de `struct_size`. Solo se añaden campos AL FINAL.
 *  4. Hilos [propuesto]: toda la API se usa desde el hilo de UI del contexto y todos
 *     los callbacks se invocan en ese mismo hilo.
 *  5. Vida de los datos [propuesto]: los punteros recibidos en un callback (cadenas,
 *     eventos, tokens) solo son válidos durante esa llamada. Desde un callback se
 *     puede llamar a la API; liberar el nodo que recibe el evento se aplaza hasta
 *     que el callback termine.
 * -------------------------------------------------------------------------- */

#define COSMIC_UI_INIT_STRUCT(var) ((var).struct_size = sizeof(var))

/* --------------------------------------------------------------------------
 * Versionado de ABI (spec 7.1: X.Y.Z, independiente de la versión del OS)
 * -------------------------------------------------------------------------- */

#define COSMIC_UI_ABI_MAJOR 0u
#define COSMIC_UI_ABI_MINOR 2u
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
#if defined(__GNUC__) || defined(__clang__)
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
    COSMIC_UI_ERR_INTERNAL           = -100,
    COSMIC_UI_ERROR_FORCE_32BIT = 0x7FFFFFFF /* fuerza tamaño de 4 bytes en cualquier compilador (-fshort-enums) */
} CosmicUI_Error;

/* --------------------------------------------------------------------------
 * Handles opacos de 64 bits (índice + generación; ver regla 2). Ningún layout
 * interno se expone a las apps y no se pueden fabricar a partir de un puntero.
 * -------------------------------------------------------------------------- */

typedef uint64_t CosmicUI_ContextHandle;
typedef uint64_t CosmicUI_NodeHandle;
typedef uint64_t CosmicUI_MaterialHandle;
typedef uint64_t CosmicUI_LightEffectHandle;
typedef uint64_t CosmicUI_SurfaceHandle;
typedef uint64_t CosmicUI_GestureHandle;
typedef uint64_t CosmicUI_AnimatorHandle;
typedef uint64_t CosmicUI_DialogHandle;
typedef uint64_t CosmicUI_A11yProviderHandle;
typedef uint64_t CosmicUI_A11yElementHandle;
typedef uint64_t CosmicUI_A11yEventHandle;

#define COSMIC_UI_HANDLE_INVALID ((uint64_t)0u)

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
    COSMIC_UI_UNIT_AUTO    = 3, /* Calculado por el motor de layout */
    COSMIC_UI_LENGTH_UNIT_FORCE_32BIT = 0x7FFFFFFF /* fuerza tamaño de 4 bytes en cualquier compilador (-fshort-enums) */
} CosmicUI_LengthUnit;

typedef struct CosmicUI_Length {
    float               value;
    CosmicUI_LengthUnit unit;
} CosmicUI_Length;

typedef enum CosmicUI_Direction {
    COSMIC_UI_DIR_AUTO = 0,
    COSMIC_UI_DIR_LTR  = 1,
    COSMIC_UI_DIR_RTL  = 2,
    COSMIC_UI_DIRECTION_FORCE_32BIT = 0x7FFFFFFF /* fuerza tamaño de 4 bytes en cualquier compilador (-fshort-enums) */
} CosmicUI_Direction;

typedef struct CosmicUI_Locale {
    CosmicUI_StringView language_tag; /* BCP 47, ej. "es-CO", "en-US", "ar" */
    CosmicUI_Direction  direction;
} CosmicUI_Locale;

#ifdef __cplusplus
}
#endif

#endif /* COSMIC_UI_TYPES_H */
