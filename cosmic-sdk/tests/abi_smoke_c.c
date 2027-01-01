/*
 * SPDX-License-Identifier: LGPL-3.0-or-later
 * Copyright (C) 2026 OpenCosmicProject Contributors
 *
 * Smoke test real en C11: carga libcosmic_ui_core.so con dlopen(), valida ABI,
 * consulta las 5 vtables implementadas, construye un árbol, lee texto sin
 * buffer estático (incluyendo BUFFER_TOO_SMALL), mueve el foco y crea un
 * material.
 */

#include <dlfcn.h>
#include <stdio.h>
#include <string.h>

#include "cosmic_ui/cosmic_ui.h"

typedef const void *(*fn_query_t)(CosmicUI_InterfaceKind, uint32_t, size_t);
typedef uint32_t (*fn_abi_ver_t)(void);
typedef bool (*fn_abi_compat_t)(uint32_t);
typedef CosmicUI_Error (*fn_ctx_create_t)(CosmicUI_StringView,
                                          CosmicUI_ContextHandle *);
typedef void (*fn_ctx_destroy_t)(CosmicUI_ContextHandle);

#define ASSERT_TRUE(cond)                                                      \
  do {                                                                         \
    if (!(cond)) {                                                             \
      fprintf(stderr, "FALLO línea %d: %s\n", __LINE__, #cond);                \
      return 1;                                                                \
    }                                                                          \
  } while (0)

int main(int argc, char **argv) {
  if (argc < 2) {
    fprintf(stderr, "Uso: %s <ruta/a/libcosmic_ui_core.so>\n", argv[0]);
    return 2;
  }

  void *lib = dlopen(argv[1], RTLD_NOW | RTLD_LOCAL);
  ASSERT_TRUE(lib != NULL);

  fn_query_t query = NULL;
  fn_abi_ver_t abi_ver = NULL;
  fn_abi_compat_t abi_compat = NULL;
  fn_ctx_create_t ctx_create = NULL;
  fn_ctx_destroy_t ctx_destroy = NULL;
  {
    void *p_query = dlsym(lib, "cosmic_ui_query_interface");
    void *p_ver = dlsym(lib, "cosmic_ui_get_abi_version");
    void *p_compat = dlsym(lib, "cosmic_ui_is_abi_compatible");
    void *p_create = dlsym(lib, "cosmic_ui_context_create");
    void *p_destroy = dlsym(lib, "cosmic_ui_context_destroy");
    memcpy(&query, &p_query, sizeof(query));
    memcpy(&abi_ver, &p_ver, sizeof(abi_ver));
    memcpy(&abi_compat, &p_compat, sizeof(abi_compat));
    memcpy(&ctx_create, &p_create, sizeof(ctx_create));
    memcpy(&ctx_destroy, &p_destroy, sizeof(ctx_destroy));
  }
  ASSERT_TRUE(query && abi_ver && abi_compat && ctx_create && ctx_destroy);

  ASSERT_TRUE(abi_ver() == COSMIC_UI_ABI_VERSION);
  ASSERT_TRUE(abi_compat(COSMIC_UI_ABI_VERSION));

  CosmicUI_ContextHandle ctx = COSMIC_UI_HANDLE_INVALID;
  CosmicUI_StringView app_id = {"org.cosmic.smoke", 16u};
  ASSERT_TRUE(ctx_create(app_id, &ctx) == COSMIC_UI_OK);

  const CosmicUI_NodeAPI_v1 *node_api = (const CosmicUI_NodeAPI_v1 *)query(
      COSMIC_UI_IFACE_NODE, COSMIC_UI_NODE_API_VERSION,
      sizeof(CosmicUI_NodeAPI_v1));
  const CosmicUI_FocusAPI_v1 *focus_api = (const CosmicUI_FocusAPI_v1 *)query(
      COSMIC_UI_IFACE_FOCUS, COSMIC_UI_FOCUS_API_VERSION,
      sizeof(CosmicUI_FocusAPI_v1));
  const CosmicUI_ThemeAPI_v1 *theme_api = (const CosmicUI_ThemeAPI_v1 *)query(
      COSMIC_UI_IFACE_THEME, COSMIC_UI_THEME_API_VERSION,
      sizeof(CosmicUI_ThemeAPI_v1));
  const CosmicUI_MaterialAPI_v1 *mat_api =
      (const CosmicUI_MaterialAPI_v1 *)query(COSMIC_UI_IFACE_MATERIAL,
                                             COSMIC_UI_MATERIAL_API_VERSION,
                                             sizeof(CosmicUI_MaterialAPI_v1));
  const CosmicUI_A11yAPI_v1 *a11y_api = (const CosmicUI_A11yAPI_v1 *)query(
      COSMIC_UI_IFACE_ACCESSIBILITY, COSMIC_UI_A11Y_API_VERSION,
      sizeof(CosmicUI_A11yAPI_v1));
  ASSERT_TRUE(node_api && focus_api && theme_api && mat_api && a11y_api);

  /* Rechazo de struct_size inválido */
  ASSERT_TRUE(query(COSMIC_UI_IFACE_NODE, COSMIC_UI_NODE_API_VERSION, 1u) ==
              NULL);

  CosmicUI_NodeHandle root = COSMIC_UI_HANDLE_INVALID;
  CosmicUI_NodeHandle btn = COSMIC_UI_HANDLE_INVALID;
  ASSERT_TRUE(node_api->create_node(ctx, COSMIC_UI_NODE_COLUMN, &root) ==
              COSMIC_UI_OK);
  ASSERT_TRUE(node_api->create_node(ctx, COSMIC_UI_NODE_BUTTON, &btn) ==
              COSMIC_UI_OK);
  ASSERT_TRUE(node_api->set_root(ctx, root) == COSMIC_UI_OK);
  ASSERT_TRUE(node_api->add_child(root, btn) == COSMIC_UI_OK);
  ASSERT_TRUE(node_api->child_count(root) == 1u);

  CosmicUI_AttrValue txt;
  txt.kind = COSMIC_UI_VAL_STRING;
  txt.data.str.ptr = "Hola CosmicOS";
  txt.data.str.len = 13u;
  ASSERT_TRUE(node_api->set_attr(btn, COSMIC_UI_ATTR_TEXT, &txt) ==
              COSMIC_UI_OK);

  /* Verificar BUFFER_TOO_SMALL + tamaño exacto requerido */
  char small[4];
  CosmicUI_StringBuf sbuf = {small, sizeof(small), 0};
  ASSERT_TRUE(node_api->get_attr_string(btn, COSMIC_UI_ATTR_TEXT, &sbuf) ==
              COSMIC_UI_ERR_BUFFER_TOO_SMALL);
  ASSERT_TRUE(sbuf.out_len == 13u);

  char full[32];
  CosmicUI_StringBuf fbuf = {full, sizeof(full), 0};
  ASSERT_TRUE(node_api->get_attr_string(btn, COSMIC_UI_ATTR_TEXT, &fbuf) ==
              COSMIC_UI_OK);
  ASSERT_TRUE(fbuf.out_len == 13u && memcmp(full, "Hola CosmicOS", 13u) == 0);

  ASSERT_TRUE(focus_api->move_focus(ctx, COSMIC_UI_FOCUS_NEXT) == COSMIC_UI_OK);
  ASSERT_TRUE(focus_api->is_focused(btn));

  CosmicUI_ThemeTokens tokens;
  memset(&tokens, 0, sizeof tokens);
  /* Sin struct_size el runtime debe rechazar la escritura a ciegas */
  ASSERT_TRUE(theme_api->get_tokens(ctx, &tokens) == COSMIC_UI_ERR_INVALID_ARG);
  COSMIC_UI_INIT_STRUCT(tokens);
  ASSERT_TRUE(theme_api->get_tokens(ctx, &tokens) == COSMIC_UI_OK);
  ASSERT_TRUE(tokens.scheme == COSMIC_UI_SCHEME_DARK);

  CosmicUI_MaterialHandle mat = COSMIC_UI_HANDLE_INVALID;
  ASSERT_TRUE(mat_api->create(ctx, COSMIC_UI_MAT_REGULAR, &mat) ==
              COSMIC_UI_OK);
  ASSERT_TRUE(mat_api->get_device_level(ctx) == COSMIC_UI_MAT_LEVEL_GENTLE);
  mat_api->destroy(mat);

  /* Handles obsoletos: error limpio, nunca use-after-free.
   * En debug el runtime aborta por defecto ante NODE_DISPOSED; aquí lo
   * desactivamos porque provocamos el error a propósito. */
  typedef CosmicUI_Error (*fn_set_check_t)(CosmicUI_CheckKind,
                                           CosmicUI_CheckMode);
  fn_set_check_t set_check = NULL;
  {
    void *p_check = dlsym(lib, "cosmic_ui_set_check_mode");
    memcpy(&set_check, &p_check, sizeof(set_check));
  }
  ASSERT_TRUE(set_check != NULL);
  ASSERT_TRUE(set_check(COSMIC_UI_CHECK_NODE_DISPOSED,
                        COSMIC_UI_CHECK_MODE_DISABLED) == COSMIC_UI_OK);
  ASSERT_TRUE(set_check(COSMIC_UI_CHECK_HANDLE_TYPE,
                        COSMIC_UI_CHECK_MODE_DISABLED) == COSMIC_UI_OK);

  node_api->dispose_node(btn);
  ASSERT_TRUE(node_api->mark_dirty(btn) == COSMIC_UI_ERR_NODE_DISPOSED);
  ASSERT_TRUE(node_api->child_count(btn) == 0u);
  ASSERT_TRUE(node_api->mark_dirty(COSMIC_UI_HANDLE_INVALID) ==
              COSMIC_UI_ERR_NULL_HANDLE);
  ASSERT_TRUE(node_api->mark_dirty((CosmicUI_NodeHandle)0xDEADBEEFDEADBEEFull) ==
              COSMIC_UI_ERR_INVALID_ARG);
  /* Un handle de contexto no es un handle de nodo */
  ASSERT_TRUE(node_api->mark_dirty((CosmicUI_NodeHandle)ctx) ==
              COSMIC_UI_ERR_TYPE_MISMATCH);

  ctx_destroy(ctx);
  ASSERT_TRUE(node_api->mark_dirty(root) == COSMIC_UI_ERR_NODE_DISPOSED);
  dlclose(lib);
  puts("OK smoke test C11 -> dlopen(libcosmic_ui_core.so) superado!");
  return 0;
}
