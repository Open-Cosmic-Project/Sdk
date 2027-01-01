/*
 * SPDX-License-Identifier: LGPL-3.0-or-later
 * Copyright (C) 2026 OpenCosmicProject Contributors
 *
 * CosmicUI C ABI — Reconocedores de gestos y composición (spec 9.2).
 */

#ifndef COSMIC_UI_GESTURE_H
#define COSMIC_UI_GESTURE_H

#include "cosmic_ui_types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define COSMIC_UI_GESTURE_API_VERSION 1u

typedef enum CosmicUI_GestureKind {
  COSMIC_UI_GESTURE_TAP = 1,
  COSMIC_UI_GESTURE_LONG_PRESS = 2,
  COSMIC_UI_GESTURE_PAN = 3,
  COSMIC_UI_GESTURE_SWIPE = 4,
  COSMIC_UI_GESTURE_PINCH = 5,
  COSMIC_UI_GESTURE_ROTATE = 6,
  COSMIC_UI_GESTURE_GROUP = 100,
  COSMIC_UI_GESTURE_KIND_FORCE_32BIT =
      0x7FFFFFFF /* fuerza tamaño de 4 bytes en cualquier compilador
                    (-fshort-enums) */
} CosmicUI_GestureKind;

typedef enum CosmicUI_GestureGroupMode {
  COSMIC_UI_GESTURE_MODE_SEQUENTIAL = 0,
  COSMIC_UI_GESTURE_MODE_PARALLEL = 1,
  COSMIC_UI_GESTURE_MODE_EXCLUSIVE = 2,
  COSMIC_UI_GESTURE_GROUP_MODE_FORCE_32BIT =
      0x7FFFFFFF /* fuerza tamaño de 4 bytes en cualquier compilador
                    (-fshort-enums) */
} CosmicUI_GestureGroupMode;

typedef enum CosmicUI_GesturePhase {
  COSMIC_UI_GESTURE_BEGIN = 0,
  COSMIC_UI_GESTURE_UPDATE = 1,
  COSMIC_UI_GESTURE_END = 2,
  COSMIC_UI_GESTURE_CANCEL = 3,
  COSMIC_UI_GESTURE_PHASE_FORCE_32BIT =
      0x7FFFFFFF /* fuerza tamaño de 4 bytes en cualquier compilador
                    (-fshort-enums) */
} CosmicUI_GesturePhase;

typedef struct CosmicUI_GestureEvent {
  size_t struct_size; /* regla 3 */
  CosmicUI_GestureKind kind;
  CosmicUI_GesturePhase phase;
  CosmicUI_Point offset;
  CosmicUI_Point velocity;
  float scale;        /* Para pinch (1.0 por defecto) */
  float angle_rad;    /* Para rotate */
  uint32_t tap_count; /* Para tap */
  uint64_t timestamp_ns;
  bool consumed;
} CosmicUI_GestureEvent;

typedef void (*CosmicUI_GestureCallback)(CosmicUI_GestureHandle gesture,
                                         CosmicUI_GestureEvent *event,
                                         void *user_data);

typedef struct CosmicUI_GestureAPI_v1 {
  size_t struct_size;
  uint32_t version;

  CosmicUI_Error (*create)(CosmicUI_ContextHandle ctx,
                           CosmicUI_GestureKind kind,
                           CosmicUI_GestureHandle *out_gesture);
  CosmicUI_Error (*create_group)(CosmicUI_ContextHandle ctx,
                                 CosmicUI_GestureGroupMode mode,
                                 CosmicUI_GestureHandle *out_group);
  void (*dispose)(CosmicUI_GestureHandle gesture);
  CosmicUI_Error (*add_child)(CosmicUI_GestureHandle group,
                              CosmicUI_GestureHandle child);
  CosmicUI_Error (*attach_to_node)(CosmicUI_NodeHandle node,
                                   CosmicUI_GestureHandle gesture,
                                   int32_t priority);
  CosmicUI_Error (*detach_from_node)(CosmicUI_NodeHandle node,
                                     CosmicUI_GestureHandle gesture);
  CosmicUI_Error (*set_callback)(CosmicUI_GestureHandle gesture,
                                 CosmicUI_GestureCallback cb, void *user_data);
  CosmicUI_Error (*set_enabled)(CosmicUI_GestureHandle gesture, bool enabled);
} CosmicUI_GestureAPI_v1;

#ifdef __cplusplus
}
#endif

#endif /* COSMIC_UI_GESTURE_H */
