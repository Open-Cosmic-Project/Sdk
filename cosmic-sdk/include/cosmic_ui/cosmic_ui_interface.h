/*
 * SPDX-License-Identifier: LGPL-3.0-or-later
 * Copyright (C) 2026 OpenCosmicProject Contributors
 *
 * CosmicUI C ABI — Punto de entrada único versionado y comprobaciones en
 * runtime.
 */

#ifndef COSMIC_UI_INTERFACE_H
#define COSMIC_UI_INTERFACE_H

#include "cosmic_ui_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* --------------------------------------------------------------------------
 * Familias de interfaz exportadas por el runtime de CosmicUI
 * -------------------------------------------------------------------------- */

typedef enum CosmicUI_InterfaceKind {
  COSMIC_UI_IFACE_NODE = 0,          /* CosmicUI_NodeAPI_v1 */
  COSMIC_UI_IFACE_INPUT = 1,         /* CosmicUI_InputAPI_v1 */
  COSMIC_UI_IFACE_IME = 2,           /* CosmicUI_ImeAPI_v1 */
  COSMIC_UI_IFACE_GESTURE = 3,       /* CosmicUI_GestureAPI_v1 */
  COSMIC_UI_IFACE_FOCUS = 4,         /* CosmicUI_FocusAPI_v1 */
  COSMIC_UI_IFACE_ACCESSIBILITY = 5, /* CosmicUI_A11yAPI_v1 */
  COSMIC_UI_IFACE_MATERIAL = 6,      /* CosmicUI_MaterialAPI_v1 */
  COSMIC_UI_IFACE_SURFACE = 7,       /* CosmicUI_SurfaceAPI_v1 */
  COSMIC_UI_IFACE_THEME = 8,         /* CosmicUI_ThemeAPI_v1 */
  COSMIC_UI_IFACE_ANIMATE = 9,       /* CosmicUI_AnimateAPI_v1 */
  COSMIC_UI_IFACE_DIALOG = 10,       /* CosmicUI_DialogAPI_v1 */
  COSMIC_UI_INTERFACE_KIND_FORCE_32BIT =
      0x7FFFFFFF /* fuerza tamaño de 4 bytes en cualquier compilador
                    (-fshort-enums) */
} CosmicUI_InterfaceKind;

/* --------------------------------------------------------------------------
 * Comprobaciones de uso indebido en tiempo de ejecución (hardening)
 * -------------------------------------------------------------------------- */

typedef enum CosmicUI_CheckKind {
  COSMIC_UI_CHECK_UI_THREAD = 0,     /* Llamadas UI fuera del hilo principal */
  COSMIC_UI_CHECK_NODE_DISPOSED = 1, /* Uso tras dispose_node */
  COSMIC_UI_CHECK_HANDLE_TYPE =
      2,                      /* Validación de etiqueta/generación de handle */
  COSMIC_UI_CHECK_BOUNDS = 3, /* Índices y rangos fuera de límite */
  COSMIC_UI_CHECK_KIND_FORCE_32BIT =
      0x7FFFFFFF /* fuerza tamaño de 4 bytes en cualquier compilador
                    (-fshort-enums) */
} CosmicUI_CheckKind;

typedef enum CosmicUI_CheckMode {
  COSMIC_UI_CHECK_MODE_DISABLED = 0,
  COSMIC_UI_CHECK_MODE_LOG = 1,
  COSMIC_UI_CHECK_MODE_CRASH = 2,
  COSMIC_UI_CHECK_MODE_FORCE_32BIT =
      0x7FFFFFFF /* fuerza tamaño de 4 bytes en cualquier compilador
                    (-fshort-enums) */
} CosmicUI_CheckMode;

/* --------------------------------------------------------------------------
 * Punto de entrada y diagnóstico
 * -------------------------------------------------------------------------- */

/**
 * Obtiene la tabla de funciones para una interfaz y versión dadas.
 *
 * A diferencia de una búsqueda solo por nombre, verifica explícitamente:
 *  - la versión solicitada (abi_version), y
 *  - el tamaño de la struct conocida por el llamador (struct_size).
 *
 * La tabla devuelta lleva su propio `struct_size` (regla 3): si es menor que el
 * del llamador, el runtime es más antiguo y el llamador NO debe usar los campos
 * que queden fuera.
 *
 * @return Puntero constante a la tabla de funciones o NULL si es incompatible.
 */
COSMIC_UI_API const void *cosmic_ui_query_interface(CosmicUI_InterfaceKind kind,
                                                    uint32_t api_version,
                                                    size_t struct_size);

/**
 * Macro auxiliar con comprobación automática de tipo y tamaño.
 */
#define COSMIC_UI_GET_INTERFACE(kind, StructType, api_ver, out_ptr)            \
  ((out_ptr) = (const StructType *)cosmic_ui_query_interface(                  \
       (kind), (api_ver), sizeof(StructType)))

/**
 * Devuelve la versión de ABI empaquetada del runtime instalado.
 */
COSMIC_UI_API uint32_t cosmic_ui_get_abi_version(void);

/**
 * Comprueba la regla de CosmicOS (spec 7.1):
 * compatible_since <= app_abi_version <= runtime_abi_version.
 */
COSMIC_UI_API bool cosmic_ui_is_abi_compatible(uint32_t app_abi_version);

/**
 * Devuelve el último mensaje de error de diagnóstico (buffer thread-local).
 * Solo para depuración y registro; nunca tomar decisiones de lógica con su
 * texto. El llamador no debe modificar ni liberar el puntero.
 */
COSMIC_UI_API const char *cosmic_ui_last_error_message(void);

/**
 * Configura el comportamiento de las comprobaciones en tiempo de ejecución.
 * Debe invocarse desde el hilo de UI.
 */
COSMIC_UI_API CosmicUI_Error cosmic_ui_set_check_mode(CosmicUI_CheckKind kind,
                                                      CosmicUI_CheckMode mode);

/**
 * Crea y destruye el contexto de UI de una ventana/instancia de aplicación.
 */
COSMIC_UI_API CosmicUI_Error cosmic_ui_context_create(
    CosmicUI_StringView app_id, CosmicUI_ContextHandle *out_ctx);

COSMIC_UI_API void cosmic_ui_context_destroy(CosmicUI_ContextHandle ctx);

#ifdef __cplusplus
}
#endif

#endif /* COSMIC_UI_INTERFACE_H */
