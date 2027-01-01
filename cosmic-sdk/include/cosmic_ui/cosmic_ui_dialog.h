/*
 * SPDX-License-Identifier: LGPL-3.0-or-later
 * Copyright (C) 2026 OpenCosmicProject Contributors
 *
 * CosmicUI C ABI — Diálogos nativos, hojas modales y avisos breves.
 */

#ifndef COSMIC_UI_DIALOG_H
#define COSMIC_UI_DIALOG_H

#include "cosmic_ui_types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define COSMIC_UI_DIALOG_API_VERSION 1u

typedef enum CosmicUI_DialogKind {
  COSMIC_UI_DIALOG_ALERT = 0,
  COSMIC_UI_DIALOG_CONFIRM = 1,
  COSMIC_UI_DIALOG_SHEET = 2,
  COSMIC_UI_DIALOG_TOAST = 3,
  COSMIC_UI_DIALOG_KIND_FORCE_32BIT =
      0x7FFFFFFF /* fuerza tamaño de 4 bytes en cualquier compilador
                    (-fshort-enums) */
} CosmicUI_DialogKind;

typedef struct CosmicUI_DialogCallbacks {
  size_t struct_size; /* regla 3 */
  void (*on_dismiss)(CosmicUI_DialogHandle dialog, bool by_user,
                     void *user_data);
  void *user_data;
} CosmicUI_DialogCallbacks;

typedef struct CosmicUI_DialogAPI_v1 {
  size_t struct_size;
  uint32_t version;

  CosmicUI_Error (*create)(CosmicUI_ContextHandle ctx, CosmicUI_DialogKind kind,
                           CosmicUI_DialogHandle *out_dialog);
  void (*destroy)(CosmicUI_DialogHandle dialog);
  CosmicUI_Error (*set_content)(CosmicUI_DialogHandle dialog,
                                CosmicUI_NodeHandle root_node);
  CosmicUI_Error (*set_modal)(CosmicUI_DialogHandle dialog, bool modal);
  CosmicUI_Error (*set_dismissible)(CosmicUI_DialogHandle dialog,
                                    bool dismissible);
  CosmicUI_Error (*set_callbacks)(CosmicUI_DialogHandle dialog,
                                  const CosmicUI_DialogCallbacks *callbacks);
  CosmicUI_Error (*show)(CosmicUI_DialogHandle dialog);
  CosmicUI_Error (*dismiss)(CosmicUI_DialogHandle dialog);
} CosmicUI_DialogAPI_v1;

#ifdef __cplusplus
}
#endif

#endif /* COSMIC_UI_DIALOG_H */
