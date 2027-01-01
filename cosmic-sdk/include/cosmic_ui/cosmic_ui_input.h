/*
 * SPDX-License-Identifier: LGPL-3.0-or-later
 * Copyright (C) 2026 OpenCosmicProject Contributors
 *
 * CosmicUI C ABI — Entrada de puntero, teclado e IME (input-method-v2 /
 * text-input-v3). Cero dependencias de runtimes de JS ni de headers de VM.
 */

#ifndef COSMIC_UI_INPUT_H
#define COSMIC_UI_INPUT_H

#include "cosmic_ui_attributes.h"
#include "cosmic_ui_types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define COSMIC_UI_INPUT_API_VERSION 1u
#define COSMIC_UI_IME_API_VERSION 1u

typedef enum CosmicUI_InputSource {
  COSMIC_UI_SRC_TOUCH = 0,
  COSMIC_UI_SRC_MOUSE = 1,
  COSMIC_UI_SRC_PEN = 2,
  COSMIC_UI_SRC_KEYBOARD = 3,
  COSMIC_UI_SRC_SWITCH = 4, /* Acceso alternativo (spec 18.5) */
  COSMIC_UI_INPUT_SOURCE_FORCE_32BIT =
      0x7FFFFFFF /* fuerza tamaño de 4 bytes en cualquier compilador
                    (-fshort-enums) */
} CosmicUI_InputSource;

typedef enum CosmicUI_PointerPhase {
  COSMIC_UI_PTR_DOWN = 0,
  COSMIC_UI_PTR_MOVE = 1,
  COSMIC_UI_PTR_UP = 2,
  COSMIC_UI_PTR_CANCEL = 3,
  COSMIC_UI_PTR_HOVER_ENTER = 4,
  COSMIC_UI_PTR_HOVER_MOVE = 5,
  COSMIC_UI_PTR_HOVER_EXIT = 6,
  COSMIC_UI_PTR_SCROLL = 7,
  COSMIC_UI_POINTER_PHASE_FORCE_32BIT =
      0x7FFFFFFF /* fuerza tamaño de 4 bytes en cualquier compilador
                    (-fshort-enums) */
} CosmicUI_PointerPhase;

typedef enum CosmicUI_KeyPhase {
  COSMIC_UI_KEY_DOWN = 0,
  COSMIC_UI_KEY_UP = 1,
  COSMIC_UI_KEY_REPEAT = 2,
  COSMIC_UI_KEY_PHASE_FORCE_32BIT =
      0x7FFFFFFF /* fuerza tamaño de 4 bytes en cualquier compilador
                    (-fshort-enums) */
} CosmicUI_KeyPhase;

/* Máscara de modificadores */
enum {
  COSMIC_UI_MOD_SHIFT = 1u << 0,
  COSMIC_UI_MOD_CTRL = 1u << 1,
  COSMIC_UI_MOD_ALT = 1u << 2,
  COSMIC_UI_MOD_SUPER = 1u << 3,
  COSMIC_UI_MOD_CAPS_LOCK = 1u << 4,
  COSMIC_UI_MOD_NUM_LOCK = 1u << 5
};

typedef struct CosmicUI_PointerEvent {
  size_t struct_size; /* regla 3 */
  CosmicUI_InputSource source;
  CosmicUI_PointerPhase phase;
  uint32_t pointer_id;
  uint32_t button; /* Bitmask para ratón */
  uint32_t modifiers;
  CosmicUI_Point local_pos;
  CosmicUI_Point window_pos;
  CosmicUI_Point scroll_delta;
  float pressure; /* [0.0..1.0] */
  uint64_t timestamp_ns;
  bool consumed;
} CosmicUI_PointerEvent;

typedef struct CosmicUI_KeyEvent {
  size_t struct_size; /* regla 3 */
  CosmicUI_KeyPhase phase;
  uint32_t keycode; /* Scancode evdev/xkb */
  uint32_t keysym;  /* Símbolo xkb */
  uint32_t modifiers;
  CosmicUI_StringView utf8_text; /* Vacío para teclas no imprimibles */
  uint64_t timestamp_ns;
  bool consumed;
} CosmicUI_KeyEvent;

typedef void (*CosmicUI_PointerCallback)(CosmicUI_NodeHandle node,
                                         CosmicUI_PointerEvent *event,
                                         void *user_data);
typedef void (*CosmicUI_KeyCallback)(CosmicUI_NodeHandle node,
                                     CosmicUI_KeyEvent *event, void *user_data);

typedef struct CosmicUI_InputAPI_v1 {
  size_t struct_size;
  uint32_t version;

  CosmicUI_Error (*set_pointer_callback)(CosmicUI_NodeHandle node,
                                         CosmicUI_PointerCallback cb,
                                         void *user_data);
  CosmicUI_Error (*set_key_callback)(CosmicUI_NodeHandle node,
                                     CosmicUI_KeyCallback cb, void *user_data);
  CosmicUI_Error (*set_hit_test_enabled)(CosmicUI_NodeHandle node,
                                         bool enabled);
} CosmicUI_InputAPI_v1;

/* --------------------------------------------------------------------------
 * IME / Métodos de entrada (directamente ligado a D-49 criterio 2 y spec 10.3)
 * -------------------------------------------------------------------------- */

typedef struct CosmicUI_ImePreedit {
  size_t struct_size; /* regla 3 */
  CosmicUI_StringView text;
  int32_t cursor_begin_bytes;
  int32_t cursor_end_bytes;
} CosmicUI_ImePreedit;

typedef struct CosmicUI_ImeCallbacks {
  size_t struct_size; /* regla 3 */
  void (*on_preedit)(CosmicUI_NodeHandle node,
                     const CosmicUI_ImePreedit *preedit, void *user_data);
  void (*on_commit)(CosmicUI_NodeHandle node, CosmicUI_StringView utf8_text,
                    void *user_data);
  void (*on_delete_surrounding)(CosmicUI_NodeHandle node, uint32_t before_bytes,
                                uint32_t after_bytes, void *user_data);
  void (*on_action)(CosmicUI_NodeHandle node, CosmicUI_EnterKeyHint hint,
                    void *user_data);
  void *user_data;
} CosmicUI_ImeCallbacks;

typedef struct CosmicUI_ImeAPI_v1 {
  size_t struct_size;
  uint32_t version;

  CosmicUI_Error (*set_callbacks)(CosmicUI_NodeHandle node,
                                  const CosmicUI_ImeCallbacks *callbacks);
  CosmicUI_Error (*begin_session)(CosmicUI_NodeHandle node,
                                  CosmicUI_InputPurpose purpose,
                                  CosmicUI_EnterKeyHint hint);
  CosmicUI_Error (*end_session)(CosmicUI_NodeHandle node);
  CosmicUI_Error (*set_cursor_rect)(CosmicUI_NodeHandle node,
                                    CosmicUI_Rect local_rect);
  CosmicUI_Error (*update_surrounding_text)(CosmicUI_NodeHandle node,
                                            CosmicUI_StringView utf8_text,
                                            uint32_t cursor_bytes,
                                            uint32_t anchor_bytes);
  CosmicUI_Error (*commit_pending)(CosmicUI_NodeHandle node);
} CosmicUI_ImeAPI_v1;

#ifdef __cplusplus
}
#endif

#endif /* COSMIC_UI_INPUT_H */
