/*
 * SPDX-License-Identifier: LGPL-2.1-or-later
 * Copyright (C) 2026 OpenCosmicProject Contributors
 *
 * CosmicUI C ABI — Enumeraciones modulares para atributos de layout y componentes.
 */

#ifndef COSMIC_UI_ATTRIBUTES_H
#define COSMIC_UI_ATTRIBUTES_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum CosmicUI_Visibility {
    COSMIC_UI_VIS_VISIBLE = 0,
    COSMIC_UI_VIS_HIDDEN  = 1, /* Ocupa espacio en layout */
    COSMIC_UI_VIS_GONE    = 2  /* No ocupa espacio en layout */
} CosmicUI_Visibility;

typedef enum CosmicUI_FlexAlign {
    COSMIC_UI_ALIGN_AUTO    = 0,
    COSMIC_UI_ALIGN_START   = 1,
    COSMIC_UI_ALIGN_CENTER  = 2,
    COSMIC_UI_ALIGN_END     = 3,
    COSMIC_UI_ALIGN_STRETCH = 4,
    COSMIC_UI_ALIGN_BASE    = 5
} CosmicUI_FlexAlign;

typedef enum CosmicUI_FlexJustify {
    COSMIC_UI_JUSTIFY_START         = 0,
    COSMIC_UI_JUSTIFY_CENTER        = 1,
    COSMIC_UI_JUSTIFY_END           = 2,
    COSMIC_UI_JUSTIFY_SPACE_BETWEEN = 3,
    COSMIC_UI_JUSTIFY_SPACE_AROUND  = 4,
    COSMIC_UI_JUSTIFY_SPACE_EVENLY  = 5
} CosmicUI_FlexJustify;

typedef enum CosmicUI_FlexWrap {
    COSMIC_UI_WRAP_NONE    = 0,
    COSMIC_UI_WRAP_WRAP    = 1,
    COSMIC_UI_WRAP_REVERSE = 2
} CosmicUI_FlexWrap;

typedef enum CosmicUI_Overflow {
    COSMIC_UI_OVERFLOW_VISIBLE = 0,
    COSMIC_UI_OVERFLOW_HIDDEN  = 1,
    COSMIC_UI_OVERFLOW_CLIP    = 2,
    COSMIC_UI_OVERFLOW_SCROLL  = 3
} CosmicUI_Overflow;

typedef enum CosmicUI_PositionMode {
    COSMIC_UI_POS_RELATIVE = 0,
    COSMIC_UI_POS_ABSOLUTE = 1
} CosmicUI_PositionMode;

typedef enum CosmicUI_TextAlign {
    COSMIC_UI_TEXT_ALIGN_START  = 0, /* Respeta LTR/RTL */
    COSMIC_UI_TEXT_ALIGN_CENTER = 1,
    COSMIC_UI_TEXT_ALIGN_END    = 2, /* Respeta LTR/RTL */
    COSMIC_UI_TEXT_ALIGN_JUSTIFY = 3
} CosmicUI_TextAlign;

typedef enum CosmicUI_TextOverflow {
    COSMIC_UI_TEXT_OVERFLOW_CLIP     = 0,
    COSMIC_UI_TEXT_OVERFLOW_ELLIPSIS = 1,
    COSMIC_UI_TEXT_OVERFLOW_WRAP     = 2
} CosmicUI_TextOverflow;

typedef enum CosmicUI_FontWeight {
    COSMIC_UI_WEIGHT_THIN       = 100,
    COSMIC_UI_WEIGHT_EXTRA_LIGHT = 200,
    COSMIC_UI_WEIGHT_LIGHT      = 300,
    COSMIC_UI_WEIGHT_NORMAL     = 400,
    COSMIC_UI_WEIGHT_MEDIUM     = 500,
    COSMIC_UI_WEIGHT_SEMI_BOLD  = 600,
    COSMIC_UI_WEIGHT_BOLD       = 700,
    COSMIC_UI_WEIGHT_EXTRA_BOLD = 800,
    COSMIC_UI_WEIGHT_BLACK      = 900
} CosmicUI_FontWeight;

typedef enum CosmicUI_FontStyle {
    COSMIC_UI_FONT_NORMAL = 0,
    COSMIC_UI_FONT_ITALIC = 1
} CosmicUI_FontStyle;

typedef enum CosmicUI_ButtonVariant {
    COSMIC_UI_BUTTON_FILLED   = 0,
    COSMIC_UI_BUTTON_TONAL    = 1,
    COSMIC_UI_BUTTON_OUTLINED = 2,
    COSMIC_UI_BUTTON_TEXT     = 3,
    COSMIC_UI_BUTTON_CAPSULE  = 4,
    COSMIC_UI_BUTTON_CIRCLE   = 5,
    COSMIC_UI_BUTTON_ICON     = 6
} CosmicUI_ButtonVariant;

typedef enum CosmicUI_InputPurpose {
    COSMIC_UI_INPUT_TEXT     = 0,
    COSMIC_UI_INPUT_PASSWORD = 1, /* Sensible: cboard NO debe aprender (spec 10.3) */
    COSMIC_UI_INPUT_PIN      = 2, /* Sensible: cboard NO debe aprender (spec 10.3) */
    COSMIC_UI_INPUT_NUMBER   = 3,
    COSMIC_UI_INPUT_PHONE    = 4,
    COSMIC_UI_INPUT_EMAIL    = 5,
    COSMIC_UI_INPUT_URL      = 6,
    COSMIC_UI_INPUT_SEARCH   = 7
} CosmicUI_InputPurpose;

typedef enum CosmicUI_EnterKeyHint {
    COSMIC_UI_ENTER_DEFAULT = 0,
    COSMIC_UI_ENTER_DONE    = 1,
    COSMIC_UI_ENTER_GO      = 2,
    COSMIC_UI_ENTER_NEXT    = 3,
    COSMIC_UI_ENTER_SEARCH  = 4,
    COSMIC_UI_ENTER_SEND    = 5
} CosmicUI_EnterKeyHint;

typedef enum CosmicUI_ImageFit {
    COSMIC_UI_FIT_CONTAIN    = 0,
    COSMIC_UI_FIT_COVER      = 1,
    COSMIC_UI_FIT_FILL       = 2,
    COSMIC_UI_FIT_NONE       = 3,
    COSMIC_UI_FIT_SCALE_DOWN = 4
} CosmicUI_ImageFit;

typedef enum CosmicUI_ScrollAxis {
    COSMIC_UI_SCROLL_VERTICAL   = 0,
    COSMIC_UI_SCROLL_HORIZONTAL = 1,
    COSMIC_UI_SCROLL_BOTH       = 2
} CosmicUI_ScrollAxis;

#ifdef __cplusplus
}
#endif

#endif /* COSMIC_UI_ATTRIBUTES_H */
