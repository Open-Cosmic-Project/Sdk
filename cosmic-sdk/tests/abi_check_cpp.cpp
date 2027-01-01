/*
 * SPDX-License-Identifier: LGPL-3.0-or-later
 * Copyright (C) 2026 OpenCosmicProject Contributors
 *
 * Verificación de compilación en C++20 estricto para todas las cabeceras
 * CosmicUI.
 */

#include "cosmic_ui/cosmic_ui.h"

#include <cstddef>

static_assert(COSMIC_UI_ABI_VERSION == COSMIC_UI_ABI_PACK(0, 2, 0),
              "ABI version mismatch");
static_assert(offsetof(CosmicUI_NodeAPI_v1, struct_size) == 0,
              "struct_size must be first");
static_assert(offsetof(CosmicUI_InputAPI_v1, struct_size) == 0,
              "struct_size must be first");
static_assert(offsetof(CosmicUI_ImeAPI_v1, struct_size) == 0,
              "struct_size must be first");
static_assert(offsetof(CosmicUI_GestureAPI_v1, struct_size) == 0,
              "struct_size must be first");
static_assert(offsetof(CosmicUI_FocusAPI_v1, struct_size) == 0,
              "struct_size must be first");
static_assert(offsetof(CosmicUI_A11yAPI_v1, struct_size) == 0,
              "struct_size must be first");
static_assert(offsetof(CosmicUI_MaterialAPI_v1, struct_size) == 0,
              "struct_size must be first");
static_assert(offsetof(CosmicUI_SurfaceAPI_v1, struct_size) == 0,
              "struct_size must be first");
static_assert(offsetof(CosmicUI_ThemeAPI_v1, struct_size) == 0,
              "struct_size must be first");
static_assert(offsetof(CosmicUI_AnimateAPI_v1, struct_size) == 0,
              "struct_size must be first");
static_assert(offsetof(CosmicUI_DialogAPI_v1, struct_size) == 0,
              "struct_size must be first");

int cosmic_ui_abi_check_cpp() {
  CosmicUI_DmabufFrame frame{};
  frame.format = COSMIC_UI_FMT_ARGB8888;
  frame.acquire_fence_fd = -1;

  CosmicUI_AnimOptions anim{};
  anim.curve = COSMIC_UI_CURVE_SPRING;
  anim.spring_stiffness = 280.0f;
  anim.spring_damping = 24.0f;
  anim.spring_mass = 1.0f;

  CosmicUI_A11yRange range{sizeof(CosmicUI_A11yRange), 0.0, 100.0, 50.0, 1.0};

  (void)frame;
  (void)anim;
  (void)range;
  return static_cast<int>(COSMIC_UI_OK);
}
