/*
 * SPDX-License-Identifier: LGPL-3.0-or-later
 * Copyright (C) 2026 OpenCosmicProject Contributors
 *
 * CosmicUI C ABI — Superficies externas por dmabuf (WebView, vídeo, Vulkan).
 * Implementa la frontera neutral de la spec sección 11 (sin enlazar motor web).
 */

#ifndef COSMIC_UI_SURFACE_H
#define COSMIC_UI_SURFACE_H

#include "cosmic_ui_types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define COSMIC_UI_SURFACE_API_VERSION 1u
#define COSMIC_UI_DMABUF_MAX_PLANES 4u

typedef enum CosmicUI_SurfaceMode {
  COSMIC_UI_SURFACE_DIRECT_OVERLAY =
      0, /* Plano directo del compositor si es posible */
  COSMIC_UI_SURFACE_COMPOSITED_TEXTURE =
      1, /* Compuesto dentro del árbol de nodos */
  COSMIC_UI_SURFACE_MODE_FORCE_32BIT =
      0x7FFFFFFF /* fuerza tamaño de 4 bytes en cualquier compilador
                    (-fshort-enums) */
} CosmicUI_SurfaceMode;

/* Valores compatibles con DRM fourcc comunes */
typedef uint32_t CosmicUI_SurfaceFormat; /* máscara o código de 32 bits sin
                                            signo (tamaño fijo) */
enum {
  COSMIC_UI_FMT_ARGB8888 = 0x34325241u,
  COSMIC_UI_FMT_XRGB8888 = 0x34325258u,
  COSMIC_UI_FMT_ABGR8888 = 0x34324241u,
  COSMIC_UI_FMT_RGBA1010102 = 0x30334152u,
  COSMIC_UI_FMT_NV12 = 0x3231564Eu
};

typedef struct CosmicUI_DmabufPlane {
  int32_t fd; /* Descriptor de archivo dmabuf */
  uint32_t offset;
  uint32_t stride;
  uint64_t modifier; /* Modificador DRM */
} CosmicUI_DmabufPlane;

typedef struct CosmicUI_DmabufFrame {
  size_t struct_size; /* regla 3 */
  uint32_t width;
  uint32_t height;
  CosmicUI_SurfaceFormat format;
  uint32_t plane_count;
  CosmicUI_DmabufPlane planes[COSMIC_UI_DMABUF_MAX_PLANES];
  uint64_t frame_id;
  int32_t acquire_fence_fd; /* -1 si no hay sync fence */
} CosmicUI_DmabufFrame;

typedef struct CosmicUI_SurfaceCallbacks {
  size_t struct_size; /* regla 3 */
  void (*on_resize)(CosmicUI_SurfaceHandle surface, uint32_t width_px,
                    uint32_t height_px, float scale, void *user_data);
  void (*on_frame_released)(CosmicUI_SurfaceHandle surface, uint64_t frame_id,
                            int32_t release_fence_fd, void *user_data);
  void (*on_lost)(CosmicUI_SurfaceHandle surface, void *user_data);
  void *user_data;
} CosmicUI_SurfaceCallbacks;

typedef struct CosmicUI_SurfaceAPI_v1 {
  size_t struct_size;
  uint32_t version;

  CosmicUI_Error (*create)(CosmicUI_ContextHandle ctx,
                           CosmicUI_SurfaceMode mode,
                           CosmicUI_SurfaceHandle *out_surface);
  void (*destroy)(CosmicUI_SurfaceHandle surface);
  CosmicUI_Error (*attach_to_node)(CosmicUI_NodeHandle node,
                                   CosmicUI_SurfaceHandle surface);
  CosmicUI_Error (*set_mode)(CosmicUI_SurfaceHandle surface,
                             CosmicUI_SurfaceMode mode);
  CosmicUI_Error (*set_callbacks)(CosmicUI_SurfaceHandle surface,
                                  const CosmicUI_SurfaceCallbacks *callbacks);
  CosmicUI_Error (*submit_dmabuf)(CosmicUI_SurfaceHandle surface,
                                  const CosmicUI_DmabufFrame *frame);
} CosmicUI_SurfaceAPI_v1;

#ifdef __cplusplus
}
#endif

#endif /* COSMIC_UI_SURFACE_H */
