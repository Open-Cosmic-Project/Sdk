/*
 * SPDX-License-Identifier: LGPL-2.1-or-later
 * Copyright (C) 2026 OpenCosmicProject Contributors
 *
 * Congela el diseño de la ABI de CosmicUI: tamaños de enums y handles, `struct_size`
 * como primer campo de las structs extensibles y tamaños de las structs de datos.
 * Se compila como C11 y como C++17 (y, para probar el centinela, con -fshort-enums).
 * Los tamaños de struct asumen LP64 (arm64, riscv64 y x86_64).
 */
#include <stddef.h>
#include "cosmic_ui/cosmic_ui.h"

#ifdef __cplusplus
#  define ABI_ASSERT(c) static_assert((c), #c)
#else
#  define ABI_ASSERT(c) _Static_assert((c), #c)
#endif

/* Enums: siempre 4 bytes, con cualquier compilador. */
ABI_ASSERT(sizeof(CosmicUI_Error) == 4);
ABI_ASSERT(sizeof(CosmicUI_NodeKind) == 4);
ABI_ASSERT(sizeof(CosmicUI_AttrId) == 4);
ABI_ASSERT(sizeof(CosmicUI_ValueKind) == 4);
ABI_ASSERT(sizeof(CosmicUI_NodeEventKind) == 4);
ABI_ASSERT(sizeof(CosmicUI_Direction) == 4);
ABI_ASSERT(sizeof(CosmicUI_LengthUnit) == 4);
ABI_ASSERT(sizeof(CosmicUI_InterfaceKind) == 4);
ABI_ASSERT(sizeof(CosmicUI_ColorScheme) == 4);
ABI_ASSERT(sizeof(CosmicUI_MaterialLevel) == 4);
ABI_ASSERT(sizeof(CosmicUI_A11yRole) == 4);
ABI_ASSERT(sizeof(CosmicUI_A11yActionKind) == 4);
ABI_ASSERT(sizeof(CosmicUI_SurfaceFormat) == 4);
ABI_ASSERT(sizeof(CosmicUI_FontWeight) == 4);
ABI_ASSERT(sizeof(CosmicUI_InputPurpose) == 4);

/* Handles: enteros de 64 bits. */
ABI_ASSERT(sizeof(CosmicUI_ContextHandle) == 8);
ABI_ASSERT(sizeof(CosmicUI_NodeHandle) == 8);
ABI_ASSERT(sizeof(CosmicUI_A11yElementHandle) == 8);

/* `struct_size` es siempre el primer campo de las structs extensibles. */
#define FIRST(T) ABI_ASSERT(offsetof(T, struct_size) == 0)
FIRST(CosmicUI_NodeAPI_v1);   FIRST(CosmicUI_InputAPI_v1);  FIRST(CosmicUI_ImeAPI_v1);
FIRST(CosmicUI_GestureAPI_v1); FIRST(CosmicUI_FocusAPI_v1); FIRST(CosmicUI_A11yAPI_v1);
FIRST(CosmicUI_MaterialAPI_v1); FIRST(CosmicUI_SurfaceAPI_v1); FIRST(CosmicUI_ThemeAPI_v1);
FIRST(CosmicUI_AnimateAPI_v1); FIRST(CosmicUI_DialogAPI_v1);
FIRST(CosmicUI_NodeEvent); FIRST(CosmicUI_PointerEvent); FIRST(CosmicUI_KeyEvent);
FIRST(CosmicUI_GestureEvent); FIRST(CosmicUI_ThemeTokens); FIRST(CosmicUI_AnimOptions);
FIRST(CosmicUI_DmabufFrame); FIRST(CosmicUI_SurfaceCallbacks); FIRST(CosmicUI_DialogCallbacks);
FIRST(CosmicUI_ImePreedit); FIRST(CosmicUI_ImeCallbacks); FIRST(CosmicUI_A11yRange);
FIRST(CosmicUI_A11yActionPayload); FIRST(CosmicUI_A11yProviderCallbacks);

/* Structs de datos: tamaños congelados (LP64). */
#if defined(__LP64__) || defined(_LP64)
ABI_ASSERT(sizeof(CosmicUI_StringView) == 16);
ABI_ASSERT(sizeof(CosmicUI_Rect) == 16);
ABI_ASSERT(sizeof(CosmicUI_Length) == 8);
ABI_ASSERT(sizeof(CosmicUI_AttrValue) == 24);
ABI_ASSERT(sizeof(CosmicUI_NodeEvent) == 64);
ABI_ASSERT(sizeof(CosmicUI_PointerEvent) == 72);
ABI_ASSERT(sizeof(CosmicUI_KeyEvent) == 56);
ABI_ASSERT(sizeof(CosmicUI_GestureEvent) == 64);
ABI_ASSERT(sizeof(CosmicUI_ThemeTokens) == 80);
ABI_ASSERT(sizeof(CosmicUI_AnimOptions) == 72);
ABI_ASSERT(sizeof(CosmicUI_DmabufFrame) == 136);
ABI_ASSERT(sizeof(CosmicUI_A11yActionPayload) == 40);
ABI_ASSERT(sizeof(CosmicUI_A11yRange) == 40);
ABI_ASSERT(sizeof(CosmicUI_ImePreedit) == 32);
#endif

int main(void) { return 0; }
