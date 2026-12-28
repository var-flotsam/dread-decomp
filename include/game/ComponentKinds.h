#pragma once

// The kind ids components of each class are registered under: one inline function per kind, its id a
// function-local static built on first use. The original keeps one object per kind, shared by every unit
// that names it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"

inline const base::global::CStrId& Kind_LIFE() {
    static const base::global::CStrId s_id("LIFE", true);
    return s_id;
}

inline const base::global::CStrId& Kind_INPUT() {
    static const base::global::CStrId s_id("INPUT", true);
    return s_id;
}

inline const base::global::CStrId& Kind_SCRIPT() {
    static const base::global::CStrId s_id("SCRIPT", true);
    return s_id;
}

inline const base::global::CStrId& Kind_TRIGGER() {
    static const base::global::CStrId s_id("TRIGGER", true);
    return s_id;
}

inline const base::global::CStrId& Kind_MOVEMENT() {
    static const base::global::CStrId s_id("MOVEMENT", true);
    return s_id;
}

inline const base::global::CStrId& Kind_ANIMATION() {
    static const base::global::CStrId s_id("ANIMATION", true);
    return s_id;
}

inline const base::global::CStrId& Kind_MODELUPDATER() {
    static const base::global::CStrId s_id("MODELUPDATER", true);
    return s_id;
}

inline const base::global::CStrId& Kind_BILLBOARD() {
    static const base::global::CStrId s_id("BILLBOARD", true);
    return s_id;
}

inline const base::global::CStrId& Kind_INTERPOLATION() {
    static const base::global::CStrId s_id("INTERPOLATION", true);
    return s_id;
}

inline const base::global::CStrId& Kind_AI() {
    static const base::global::CStrId s_id("AI", true);
    return s_id;
}

inline const base::global::CStrId& Kind_CAMERA() {
    static const base::global::CStrId s_id("CAMERA", true);
    return s_id;
}

inline const base::global::CStrId& Kind_POSITIONALSOUND() {
    static const base::global::CStrId s_id("POSITIONALSOUND", true);
    return s_id;
}

inline const base::global::CStrId& Kind_ATTACK() {
    static const base::global::CStrId s_id("ATTACK", true);
    return s_id;
}

inline const base::global::CStrId& Kind_GRAB() {
    static const base::global::CStrId s_id("GRAB", true);
    return s_id;
}

inline const base::global::CStrId& Kind_FACTION() {
    static const base::global::CStrId s_id("FACTION", true);
    return s_id;
}

inline const base::global::CStrId& Kind_INVENTORY() {
    static const base::global::CStrId s_id("INVENTORY", true);
    return s_id;
}

inline const base::global::CStrId& Kind_FX() {
    static const base::global::CStrId s_id("FX", true);
    return s_id;
}

inline const base::global::CStrId& Kind_MATERIALFX() {
    static const base::global::CStrId s_id("MATERIALFX", true);
    return s_id;
}

inline const base::global::CStrId& Kind_TARGETCOMP() {
    static const base::global::CStrId s_id("TARGETCOMP", true);
    return s_id;
}

inline const base::global::CStrId& Kind_AINAVIGATION() {
    static const base::global::CStrId s_id("AINAVIGATION", true);
    return s_id;
}

inline const base::global::CStrId& Kind_COLLISION() {
    static const base::global::CStrId s_id("COLLISION", true);
    return s_id;
}

inline const base::global::CStrId& Kind_GUN() {
    static const base::global::CStrId s_id("GUN", true);
    return s_id;
}

inline const base::global::CStrId& Kind_AIM() {
    static const base::global::CStrId s_id("AIM", true);
    return s_id;
}

inline const base::global::CStrId& Kind_AUDIO() {
    static const base::global::CStrId s_id("AUDIO", true);
    return s_id;
}

inline const base::global::CStrId& Kind_RUMBLE() {
    static const base::global::CStrId s_id("RUMBLE", true);
    return s_id;
}

inline const base::global::CStrId& Kind_FROZEN() {
    static const base::global::CStrId s_id("FROZEN", true);
    return s_id;
}

inline const base::global::CStrId& Kind_SHOT() {
    static const base::global::CStrId s_id("SHOT", true);
    return s_id;
}

inline const base::global::CStrId& Kind_SCENEANIM() {
    static const base::global::CStrId s_id("SCENEANIM", true);
    return s_id;
}

inline const base::global::CStrId& Kind_ABILITY() {
    static const base::global::CStrId s_id("ABILITY", true);
    return s_id;
}

inline const base::global::CStrId& Kind_TIMELINECOMPONENT() {
    static const base::global::CStrId s_id("TIMELINECOMPONENT", true);
    return s_id;
}

inline const base::global::CStrId& Kind_MELEE() {
    static const base::global::CStrId s_id("MELEE", true);
    return s_id;
}

inline const base::global::CStrId& Kind_EMMYVALVE() {
    static const base::global::CStrId s_id("EMMYVALVE", true);
    return s_id;
}
