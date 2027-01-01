/*
 * SPDX-License-Identifier: LGPL-3.0-or-later
 * Copyright (C) 2026 OpenCosmicProject Contributors
 *
 * CosmicUI C ABI — Sistema de foco, teclado externo e interruptores
 * (spec 18.5). Sin dependencias de NAPI ni de ninguna máquina virtual.
 */

#ifndef COSMIC_UI_FOCUS_H
#define COSMIC_UI_FOCUS_H

#include "cosmic_ui_types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define COSMIC_UI_FOCUS_API_VERSION 1u

typedef enum CosmicUI_FocusMoveDir {
  COSMIC_UI_FOCUS_NEXT = 0,
  COSMIC_UI_FOCUS_PREV = 1,
  COSMIC_UI_FOCUS_UP = 2,
  COSMIC_UI_FOCUS_DOWN = 3,
  COSMIC_UI_FOCUS_LEFT = 4,
  COSMIC_UI_FOCUS_RIGHT = 5,
  COSMIC_UI_FOCUS_MOVE_DIR_FORCE_32BIT =
      0x7FFFFFFF /* fuerza tamaño de 4 bytes en cualquier compilador
                    (-fshort-enums) */
} CosmicUI_FocusMoveDir;

typedef enum CosmicUI_KeyProcessingMode {
  COSMIC_UI_KEY_PROC_FOCUS_NAV = 0, /* Las teclas mueven el foco */
  COSMIC_UI_KEY_PROC_BUBBLE = 1,    /* Las teclas suben al ancestro */
  COSMIC_UI_KEY_PROCESSING_MODE_FORCE_32BIT =
      0x7FFFFFFF /* fuerza tamaño de 4 bytes en cualquier compilador
                    (-fshort-enums) */
} CosmicUI_KeyProcessingMode;

typedef struct CosmicUI_FocusAPI_v1 {
  size_t struct_size;
  uint32_t version;

  CosmicUI_Error (*request_focus)(CosmicUI_NodeHandle node);
  CosmicUI_Error (*clear_focus)(CosmicUI_ContextHandle ctx);
  CosmicUI_Error (*move_focus)(CosmicUI_ContextHandle ctx,
                               CosmicUI_FocusMoveDir dir);
  CosmicUI_Error (*get_focused)(CosmicUI_ContextHandle ctx,
                                CosmicUI_NodeHandle *out_node);
  bool (*is_focused)(CosmicUI_NodeHandle node);
  CosmicUI_Error (*set_auto_transfer)(CosmicUI_ContextHandle ctx,
                                      bool auto_transfer);
  CosmicUI_Error (*set_focus_ring_visible)(CosmicUI_ContextHandle ctx,
                                           bool visible,
                                           bool auto_hide_on_touch);
  CosmicUI_Error (*set_key_processing_mode)(CosmicUI_ContextHandle ctx,
                                            CosmicUI_KeyProcessingMode mode);
} CosmicUI_FocusAPI_v1;

#ifdef __cplusplus
}
#endif

#endif /* COSMIC_UI_FOCUS_H */
