/*
 * SPDX-License-Identifier: LGPL-3.0-or-later
 * Copyright (C) 2026 OpenCosmicProject Contributors
 *
 * Verificación de compilación en C11 puro para todas las cabeceras CosmicUI.
 */

#include "cosmic_ui/cosmic_ui.h"

#include <stddef.h>

_Static_assert(COSMIC_UI_ABI_MAJOR_OF(COSMIC_UI_ABI_VERSION) ==
                   COSMIC_UI_ABI_MAJOR,
               "ABI major mismatch");
_Static_assert(COSMIC_UI_ABI_MINOR_OF(COSMIC_UI_ABI_VERSION) ==
                   COSMIC_UI_ABI_MINOR,
               "ABI minor mismatch");
_Static_assert(COSMIC_UI_ABI_PATCH_OF(COSMIC_UI_ABI_VERSION) ==
                   COSMIC_UI_ABI_PATCH,
               "ABI patch mismatch");
_Static_assert(COSMIC_UI_OK == 0, "COSMIC_UI_OK must be 0");
_Static_assert(sizeof(CosmicUI_Color) == 4, "CosmicUI_Color must be 32-bit");
_Static_assert(sizeof(CosmicUI_NodeId) == 8, "CosmicUI_NodeId must be 64-bit");

int cosmic_ui_abi_check_c(void) {
  CosmicUI_AttrValue val;
  val.kind = COSMIC_UI_VAL_COLOR;
  val.data.color = 0xFF112233u;

  CosmicUI_StringView label = {"CosmicOS", 8u};
  CosmicUI_Locale locale = {label, COSMIC_UI_DIR_LTR};
  CosmicUI_ThemeTokens tokens = {0};
  COSMIC_UI_INIT_STRUCT(tokens);
  tokens.scheme = COSMIC_UI_SCHEME_DARK;
  tokens.reduced_motion = false;

  const CosmicUI_NodeAPI_v1 *node_api = NULL;
  const CosmicUI_A11yAPI_v1 *a11y_api = NULL;
  const CosmicUI_MaterialAPI_v1 *mat_api = NULL;
  const CosmicUI_ImeAPI_v1 *ime_api = NULL;

  (void)locale;
  (void)tokens;
  (void)val;
  (void)node_api;
  (void)a11y_api;
  (void)mat_api;
  (void)ime_api;

  return (int)COSMIC_UI_OK;
}
