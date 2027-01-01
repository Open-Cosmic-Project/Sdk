/*
 * SPDX-License-Identifier: LGPL-2.1-or-later
 * Copyright (C) 2026 OpenCosmicProject Contributors
 *
 * CosmicUI C ABI — Árbol de nodos, atributos tipados y eventos.
 *
 * Mejora clave frente a ArkUI: `get_attr` escribe en un struct propiedad del
 * llamador en vez de devolver un puntero interno que se sobrescribe.
 */

#ifndef COSMIC_UI_NODE_H
#define COSMIC_UI_NODE_H

#include "cosmic_ui_types.h"
#include "cosmic_ui_attributes.h"

#ifdef __cplusplus
extern "C" {
#endif

#define COSMIC_UI_NODE_API_VERSION 1u

typedef enum CosmicUI_NodeKind {
    /* Contenedores */
    COSMIC_UI_NODE_COLUMN     = 1,
    COSMIC_UI_NODE_ROW        = 2,
    COSMIC_UI_NODE_STACK      = 3,
    COSMIC_UI_NODE_SCROLL     = 4,
    COSMIC_UI_NODE_LIST       = 5,
    COSMIC_UI_NODE_GRID       = 6,
    /* Visuales */
    COSMIC_UI_NODE_TEXT       = 100,
    COSMIC_UI_NODE_IMAGE      = 101,
    COSMIC_UI_NODE_ICON       = 102,
    COSMIC_UI_NODE_DIVIDER    = 103,
    COSMIC_UI_NODE_PROGRESS   = 104,
    /* Interactivos */
    COSMIC_UI_NODE_BUTTON     = 200,
    COSMIC_UI_NODE_CHECKBOX   = 201,
    COSMIC_UI_NODE_SWITCH     = 202,
    COSMIC_UI_NODE_SLIDER     = 203,
    COSMIC_UI_NODE_TEXT_INPUT = 204,
    COSMIC_UI_NODE_TEXT_AREA  = 205,
    /* Especiales */
    COSMIC_UI_NODE_SURFACE    = 300, /* Superficie externa dmabuf/Vulkan/WebView */
    COSMIC_UI_NODE_SPACER     = 301,
    COSMIC_UI_NODE_CUSTOM     = 302, /* exige A11Y_ROLE y A11Y_LABEL antes de adjuntarse; si no, ERR_ACCESSIBILITY_DENY */
    COSMIC_UI_NODE_KIND_FORCE_32BIT = 0x7FFFFFFF /* fuerza tamaño de 4 bytes en cualquier compilador (-fshort-enums) */
} CosmicUI_NodeKind;

typedef enum CosmicUI_AttrId {
    /* Layout */
    COSMIC_UI_ATTR_WIDTH          = 1,
    COSMIC_UI_ATTR_HEIGHT         = 2,
    COSMIC_UI_ATTR_MIN_WIDTH      = 3,
    COSMIC_UI_ATTR_MIN_HEIGHT     = 4,
    COSMIC_UI_ATTR_MAX_WIDTH      = 5,
    COSMIC_UI_ATTR_MAX_HEIGHT     = 6,
    COSMIC_UI_ATTR_PADDING        = 7,
    COSMIC_UI_ATTR_MARGIN         = 8,
    COSMIC_UI_ATTR_GAP            = 9,
    COSMIC_UI_ATTR_FLEX_GROW      = 10,
    COSMIC_UI_ATTR_FLEX_SHRINK    = 11,
    COSMIC_UI_ATTR_ALIGN_ITEMS    = 12,
    COSMIC_UI_ATTR_ALIGN_SELF     = 13,
    COSMIC_UI_ATTR_JUSTIFY        = 14,
    COSMIC_UI_ATTR_FLEX_WRAP      = 15,
    COSMIC_UI_ATTR_POSITION_MODE  = 16,
    COSMIC_UI_ATTR_OFFSET         = 17,
    COSMIC_UI_ATTR_OVERFLOW       = 18,
    COSMIC_UI_ATTR_DIRECTION      = 19, /* CosmicUI_Direction (LTR/RTL/AUTO) */
    COSMIC_UI_ATTR_VISIBILITY     = 20,
    /* Estilo y material */
    COSMIC_UI_ATTR_BG_COLOR       = 100,
    COSMIC_UI_ATTR_FG_COLOR       = 101,
    COSMIC_UI_ATTR_BORDER_COLOR   = 102,
    COSMIC_UI_ATTR_BORDER_WIDTH   = 103,
    COSMIC_UI_ATTR_CORNER_RADIUS  = 104,
    COSMIC_UI_ATTR_OPACITY        = 105,
    COSMIC_UI_ATTR_ELEVATION      = 106,
    COSMIC_UI_ATTR_MATERIAL       = 107, /* CosmicUI_MaterialHandle */
    COSMIC_UI_ATTR_CLIP_TO_BOUNDS = 108,
    /* Estado e interacción */
    COSMIC_UI_ATTR_ENABLED        = 200,
    COSMIC_UI_ATTR_FOCUSABLE      = 201,
    COSMIC_UI_ATTR_CHECKED        = 202,
    COSMIC_UI_ATTR_VALUE_F64      = 203,
    COSMIC_UI_ATTR_MIN_F64        = 204,
    COSMIC_UI_ATTR_MAX_F64        = 205,
    COSMIC_UI_ATTR_BUTTON_VARIANT = 206,
    /* Texto y entrada */
    COSMIC_UI_ATTR_TEXT           = 300, /* CosmicUI_StringView */
    COSMIC_UI_ATTR_PLACEHOLDER    = 301, /* CosmicUI_StringView */
    COSMIC_UI_ATTR_FONT_FAMILY    = 302, /* CosmicUI_StringView */
    COSMIC_UI_ATTR_FONT_SIZE      = 303, /* float (vp) */
    COSMIC_UI_ATTR_FONT_WEIGHT    = 304, /* CosmicUI_FontWeight */
    COSMIC_UI_ATTR_FONT_STYLE     = 305, /* CosmicUI_FontStyle */
    COSMIC_UI_ATTR_TEXT_ALIGN     = 306, /* CosmicUI_TextAlign */
    COSMIC_UI_ATTR_TEXT_OVERFLOW  = 307, /* CosmicUI_TextOverflow */
    COSMIC_UI_ATTR_MAX_LINES      = 308, /* int32_t */
    COSMIC_UI_ATTR_INPUT_PURPOSE  = 309, /* CosmicUI_InputPurpose */
    COSMIC_UI_ATTR_ENTER_HINT     = 310, /* CosmicUI_EnterKeyHint */
    /* Scroll */
    COSMIC_UI_ATTR_SCROLL_AXIS    = 400,
    COSMIC_UI_ATTR_SCROLL_OFFSET  = 401,
    /* Imagen */
    COSMIC_UI_ATTR_IMAGE_FIT      = 500,
    /* Accesibilidad (integrada desde el día 1, D-49) */
    COSMIC_UI_ATTR_A11Y_LABEL     = 600, /* CosmicUI_StringView */
    COSMIC_UI_ATTR_A11Y_HINT      = 601, /* CosmicUI_StringView */
    COSMIC_UI_ATTR_A11Y_ROLE      = 602, /* CosmicUI_A11yRole */
    COSMIC_UI_ATTR_A11Y_LIVE      = 603, /* bool */
    /* Superficie */
    COSMIC_UI_ATTR_SURFACE        = 700, /* CosmicUI_SurfaceHandle */
    COSMIC_UI_ATTR_ID_FORCE_32BIT = 0x7FFFFFFF /* fuerza tamaño de 4 bytes en cualquier compilador (-fshort-enums) */
} CosmicUI_AttrId;

typedef enum CosmicUI_ValueKind {
    COSMIC_UI_VAL_NONE   = 0,
    COSMIC_UI_VAL_BOOL   = 1,
    COSMIC_UI_VAL_I32    = 2,
    COSMIC_UI_VAL_I64    = 3,
    COSMIC_UI_VAL_F32    = 4,
    COSMIC_UI_VAL_F64    = 5,
    COSMIC_UI_VAL_COLOR  = 6,
    COSMIC_UI_VAL_LENGTH = 7,
    COSMIC_UI_VAL_INSETS = 8,
    COSMIC_UI_VAL_POINT  = 9,
    COSMIC_UI_VAL_SIZE   = 10,
    COSMIC_UI_VAL_RECT   = 11,
    COSMIC_UI_VAL_STRING = 12,
    COSMIC_UI_VAL_HANDLE = 13,
    COSMIC_UI_VALUE_KIND_FORCE_32BIT = 0x7FFFFFFF /* fuerza tamaño de 4 bytes en cualquier compilador (-fshort-enums) */
} CosmicUI_ValueKind;

typedef struct CosmicUI_AttrValue {
    CosmicUI_ValueKind kind;
    union {
        bool                b;
        int32_t             i32;
        int64_t             i64;
        float               f32;
        double              f64;
        CosmicUI_Color      color;
        CosmicUI_Length     length;
        CosmicUI_Insets     insets;
        CosmicUI_Point      point;
        CosmicUI_Size       size;
        CosmicUI_Rect       rect;
        CosmicUI_StringView str;
        uint64_t            handle; /* handle opaco de 64 bits */
    } data;
} CosmicUI_AttrValue;

typedef enum CosmicUI_NodeEventKind {
    COSMIC_UI_EVT_CLICK         = 1,
    COSMIC_UI_EVT_LONG_PRESS    = 2,
    COSMIC_UI_EVT_FOCUS_GAINED  = 3,
    COSMIC_UI_EVT_FOCUS_LOST    = 4,
    COSMIC_UI_EVT_VALUE_CHANGED = 5,
    COSMIC_UI_EVT_TEXT_CHANGED  = 6,
    COSMIC_UI_EVT_TEXT_SUBMIT   = 7,
    COSMIC_UI_EVT_SCROLL        = 8,
    COSMIC_UI_EVT_ATTACH        = 9,
    COSMIC_UI_EVT_DETACH        = 10,
    COSMIC_UI_EVT_LAYOUT_DONE   = 11,
    COSMIC_UI_NODE_EVENT_KIND_FORCE_32BIT = 0x7FFFFFFF /* fuerza tamaño de 4 bytes en cualquier compilador (-fshort-enums) */
} CosmicUI_NodeEventKind;

typedef struct CosmicUI_NodeEvent {
    size_t struct_size; /* regla 3 */
    CosmicUI_NodeEventKind kind;
    CosmicUI_NodeHandle    target;
    uint64_t               timestamp_ns;
    void*                  user_data;
    bool                   consumed;
    union {
        bool                bool_val;
        double              f64_val;
        CosmicUI_Point      point;
        CosmicUI_Rect       rect;
        CosmicUI_StringView text;
    } payload;
} CosmicUI_NodeEvent;

typedef void (*CosmicUI_NodeEventCallback)(CosmicUI_NodeEvent* event);

typedef struct CosmicUI_NodeAPI_v1 {
    size_t   struct_size;
    uint32_t version;

    /* Ciclo de vida */
    CosmicUI_Error (*create_node)(
        CosmicUI_ContextHandle ctx,
        CosmicUI_NodeKind      kind,
        CosmicUI_NodeHandle*   out_node);

    void (*dispose_node)(CosmicUI_NodeHandle node);

    CosmicUI_NodeId   (*node_id)(CosmicUI_NodeHandle node);
    CosmicUI_NodeKind (*node_kind)(CosmicUI_NodeHandle node);

    /* Árbol */
    CosmicUI_Error (*set_root)(CosmicUI_ContextHandle ctx, CosmicUI_NodeHandle root);
    CosmicUI_Error (*add_child)(CosmicUI_NodeHandle parent, CosmicUI_NodeHandle child);
    CosmicUI_Error (*remove_child)(CosmicUI_NodeHandle parent, CosmicUI_NodeHandle child);
    CosmicUI_Error (*insert_child_at)(CosmicUI_NodeHandle parent, CosmicUI_NodeHandle child, size_t index);
    CosmicUI_Error (*insert_child_before)(CosmicUI_NodeHandle parent, CosmicUI_NodeHandle child, CosmicUI_NodeHandle sibling);
    CosmicUI_Error (*insert_child_after)(CosmicUI_NodeHandle parent, CosmicUI_NodeHandle child, CosmicUI_NodeHandle sibling);
    size_t              (*child_count)(CosmicUI_NodeHandle parent);
    CosmicUI_NodeHandle (*child_at)(CosmicUI_NodeHandle parent, size_t index);
    CosmicUI_NodeHandle (*parent_of)(CosmicUI_NodeHandle node);

    /* Atributos tipados (sin buffer interno compartido) */
    CosmicUI_Error (*set_attr)(CosmicUI_NodeHandle node, CosmicUI_AttrId attr, const CosmicUI_AttrValue* value);
    CosmicUI_Error (*get_attr)(CosmicUI_NodeHandle node, CosmicUI_AttrId attr, CosmicUI_AttrValue* out_value);
    CosmicUI_Error (*get_attr_string)(CosmicUI_NodeHandle node, CosmicUI_AttrId attr, CosmicUI_StringBuf* out_buf);
    CosmicUI_Error (*reset_attr)(CosmicUI_NodeHandle node, CosmicUI_AttrId attr);
    bool           (*has_attr)(CosmicUI_NodeHandle node, CosmicUI_AttrId attr);

    /* Eventos */
    CosmicUI_Error (*set_event_callback)(CosmicUI_NodeHandle node, CosmicUI_NodeEventCallback cb, void* user_data);
    CosmicUI_Error (*subscribe_event)(CosmicUI_NodeHandle node, CosmicUI_NodeEventKind kind);
    CosmicUI_Error (*unsubscribe_event)(CosmicUI_NodeHandle node, CosmicUI_NodeEventKind kind);

    /* Metadatos y planificación */
    CosmicUI_Error (*set_user_data)(CosmicUI_NodeHandle node, void* user_data);
    void*          (*get_user_data)(CosmicUI_NodeHandle node);
    CosmicUI_Error (*mark_dirty)(CosmicUI_NodeHandle node);
    CosmicUI_Error (*request_frame)(CosmicUI_ContextHandle ctx);
} CosmicUI_NodeAPI_v1;

#ifdef __cplusplus
}
#endif

#endif /* COSMIC_UI_NODE_H */
