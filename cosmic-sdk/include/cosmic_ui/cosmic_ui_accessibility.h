/*
 * SPDX-License-Identifier: LGPL-2.1-or-later
 * Copyright (C) 2026 OpenCosmicProject Contributors
 *
 * CosmicUI C ABI — Contrato de accesibilidad (puente hacia AT-SPI2 / AccessKit).
 * Ligado directamente a D-49 (criterio 1) y spec sección 18.
 *
 * Frontera de seguridad (spec 7.2 y 18.2): cada app solo EXPORTA su propio
 * árbol a través del proxy filtrado; nunca puede leer el árbol de otras apps.
 */

#ifndef COSMIC_UI_ACCESSIBILITY_H
#define COSMIC_UI_ACCESSIBILITY_H

#include "cosmic_ui_types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define COSMIC_UI_A11Y_API_VERSION 1u

typedef enum CosmicUI_A11yRole {
    COSMIC_UI_A11Y_ROLE_UNKNOWN        = 0,
    COSMIC_UI_A11Y_ROLE_WINDOW         = 1,
    COSMIC_UI_A11Y_ROLE_GROUP          = 2,
    COSMIC_UI_A11Y_ROLE_TEXT           = 3,
    COSMIC_UI_A11Y_ROLE_HEADING        = 4,
    COSMIC_UI_A11Y_ROLE_BUTTON         = 5,
    COSMIC_UI_A11Y_ROLE_CHECKBOX       = 6,
    COSMIC_UI_A11Y_ROLE_SWITCH         = 7,
    COSMIC_UI_A11Y_ROLE_SLIDER         = 8,
    COSMIC_UI_A11Y_ROLE_TEXT_INPUT     = 9,
    COSMIC_UI_A11Y_ROLE_PASSWORD_INPUT = 10,
    COSMIC_UI_A11Y_ROLE_IMAGE          = 11,
    COSMIC_UI_A11Y_ROLE_LINK           = 12,
    COSMIC_UI_A11Y_ROLE_LIST           = 13,
    COSMIC_UI_A11Y_ROLE_LIST_ITEM      = 14,
    COSMIC_UI_A11Y_ROLE_SCROLL_AREA    = 15,
    COSMIC_UI_A11Y_ROLE_DIALOG         = 16,
    COSMIC_UI_A11Y_ROLE_ALERT          = 17,
    COSMIC_UI_A11Y_ROLE_PROGRESS       = 18,
    COSMIC_UI_A11Y_ROLE_TAB            = 19,
    COSMIC_UI_A11Y_ROLE_TOOLBAR        = 20,
    COSMIC_UI_A11Y_ROLE_STATUS_BAR     = 21,
    COSMIC_UI_A11Y_ROLE_CUSTOM         = 100,
    COSMIC_UI_A11Y_ROLE_FORCE_32BIT = 0x7FFFFFFF /* fuerza tamaño de 4 bytes en cualquier compilador (-fshort-enums) */
} CosmicUI_A11yRole;

/* Estados de un elemento accesible (bitmask) */
enum {
    COSMIC_UI_A11Y_STATE_ENABLED        = 1u << 0,
    COSMIC_UI_A11Y_STATE_VISIBLE        = 1u << 1,
    COSMIC_UI_A11Y_STATE_FOCUSED        = 1u << 2,
    COSMIC_UI_A11Y_STATE_FOCUSABLE      = 1u << 3,
    COSMIC_UI_A11Y_STATE_SELECTED       = 1u << 4,
    COSMIC_UI_A11Y_STATE_CHECKED        = 1u << 5,
    COSMIC_UI_A11Y_STATE_EXPANDED       = 1u << 6,
    COSMIC_UI_A11Y_STATE_PRESSED        = 1u << 7,
    COSMIC_UI_A11Y_STATE_READ_ONLY      = 1u << 8,
    COSMIC_UI_A11Y_STATE_REQUIRED       = 1u << 9,
    COSMIC_UI_A11Y_STATE_HIDDEN         = 1u << 10,
    COSMIC_UI_A11Y_STATE_MULTILINE      = 1u << 11,
    COSMIC_UI_A11Y_STATE_MODAL          = 1u << 12,
    COSMIC_UI_A11Y_STATE_BUSY           = 1u << 13,
    COSMIC_UI_A11Y_STATE_LIVE_POLITE    = 1u << 14,
    COSMIC_UI_A11Y_STATE_LIVE_ASSERTIVE = 1u << 15
};

/* Acciones invocables por lectores de pantalla o control por interruptores */
typedef uint32_t CosmicUI_A11yActionKind; /* máscara o código de 32 bits sin signo (tamaño fijo) */
enum {
    COSMIC_UI_A11Y_ACTION_INVALID         = 0,
    COSMIC_UI_A11Y_ACTION_CLICK           = 1u << 0,
    COSMIC_UI_A11Y_ACTION_LONG_CLICK      = 1u << 1,
    COSMIC_UI_A11Y_ACTION_GAIN_FOCUS      = 1u << 2,
    COSMIC_UI_A11Y_ACTION_CLEAR_FOCUS     = 1u << 3,
    COSMIC_UI_A11Y_ACTION_SCROLL_FORWARD  = 1u << 4,
    COSMIC_UI_A11Y_ACTION_SCROLL_BACKWARD = 1u << 5,
    COSMIC_UI_A11Y_ACTION_SET_TEXT        = 1u << 6,
    COSMIC_UI_A11Y_ACTION_SET_SELECTION   = 1u << 7,
    COSMIC_UI_A11Y_ACTION_COPY            = 1u << 8,
    COSMIC_UI_A11Y_ACTION_CUT             = 1u << 9,
    COSMIC_UI_A11Y_ACTION_PASTE           = 1u << 10,
    COSMIC_UI_A11Y_ACTION_EXPAND          = 1u << 11,
    COSMIC_UI_A11Y_ACTION_COLLAPSE        = 1u << 12,
    COSMIC_UI_A11Y_ACTION_INCREMENT       = 1u << 13,
    COSMIC_UI_A11Y_ACTION_DECREMENT       = 1u << 14
};

typedef enum CosmicUI_A11yEventKind {
    COSMIC_UI_A11Y_EVT_TREE_UPDATED  = 1,
    COSMIC_UI_A11Y_EVT_FOCUS_CHANGED = 2,
    COSMIC_UI_A11Y_EVT_TEXT_CHANGED  = 3,
    COSMIC_UI_A11Y_EVT_VALUE_CHANGED = 4,
    COSMIC_UI_A11Y_EVT_CLICKED       = 5,
    COSMIC_UI_A11Y_EVT_SCROLLED      = 6,
    COSMIC_UI_A11Y_EVT_WINDOW_OPENED = 7,
    COSMIC_UI_A11Y_EVT_WINDOW_CLOSED = 8,
    COSMIC_UI_A11Y_EVT_ANNOUNCE      = 9,
    COSMIC_UI_A11Y_EVENT_KIND_FORCE_32BIT = 0x7FFFFFFF /* fuerza tamaño de 4 bytes en cualquier compilador (-fshort-enums) */
} CosmicUI_A11yEventKind;

typedef struct CosmicUI_A11yRange {
    size_t struct_size; /* regla 3 */
    double min_val;
    double max_val;
    double current;
    double step;
} CosmicUI_A11yRange;

typedef struct CosmicUI_A11yActionPayload {
    size_t struct_size; /* regla 3 */
    CosmicUI_A11yActionKind action;
    CosmicUI_StringView     text;
    int32_t                 sel_start_bytes;
    int32_t                 sel_end_bytes;
} CosmicUI_A11yActionPayload;

typedef struct CosmicUI_A11yProviderCallbacks {
    size_t struct_size; /* regla 3 */
    CosmicUI_Error (*find_element)(
        CosmicUI_NodeId          element_id,
        CosmicUI_A11yElementHandle out_elem,
        void*                    user_data);

    CosmicUI_Error (*find_focused)(
        CosmicUI_NodeId*         out_element_id,
        void*                    user_data);

    CosmicUI_Error (*execute_action)(
        CosmicUI_NodeId                    element_id,
        const CosmicUI_A11yActionPayload*  payload,
        void*                              user_data);

    void* user_data;
} CosmicUI_A11yProviderCallbacks;

typedef struct CosmicUI_A11yAPI_v1 {
    size_t   struct_size;
    uint32_t version;

    /* Proveedor por contexto/nodo */
    CosmicUI_Error (*get_provider)(CosmicUI_ContextHandle ctx, CosmicUI_A11yProviderHandle* out_provider);
    CosmicUI_Error (*register_callbacks)(
        CosmicUI_A11yProviderHandle          provider,
        const CosmicUI_A11yProviderCallbacks* callbacks);

    /* Construcción de metadatos de elemento */
    CosmicUI_Error (*elem_set_role)(CosmicUI_A11yElementHandle elem, CosmicUI_A11yRole role);
    CosmicUI_Error (*elem_set_label)(CosmicUI_A11yElementHandle elem, CosmicUI_StringView label);
    CosmicUI_Error (*elem_set_description)(CosmicUI_A11yElementHandle elem, CosmicUI_StringView desc);
    CosmicUI_Error (*elem_set_value)(CosmicUI_A11yElementHandle elem, CosmicUI_StringView value);
    CosmicUI_Error (*elem_set_bounds)(CosmicUI_A11yElementHandle elem, CosmicUI_Rect screen_rect);
    CosmicUI_Error (*elem_set_states)(CosmicUI_A11yElementHandle elem, uint32_t state_flags);
    CosmicUI_Error (*elem_set_actions)(CosmicUI_A11yElementHandle elem, uint32_t action_mask);
    CosmicUI_Error (*elem_set_range)(CosmicUI_A11yElementHandle elem, const CosmicUI_A11yRange* range);
    CosmicUI_Error (*elem_set_parent)(CosmicUI_A11yElementHandle elem, CosmicUI_NodeId parent_id);
    CosmicUI_Error (*elem_set_children)(CosmicUI_A11yElementHandle elem, const CosmicUI_NodeId* ids, size_t count);

    /* Notificación hacia el lector de pantalla */
    CosmicUI_Error (*send_event)(
        CosmicUI_A11yProviderHandle provider,
        CosmicUI_NodeId             element_id,
        CosmicUI_A11yEventKind      kind);

    CosmicUI_Error (*announce)(
        CosmicUI_A11yProviderHandle provider,
        CosmicUI_StringView         utf8_message,
        bool                        assertive);
} CosmicUI_A11yAPI_v1;

#ifdef __cplusplus
}
#endif

#endif /* COSMIC_UI_ACCESSIBILITY_H */
