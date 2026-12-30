#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkListObject_b0169.h"
#include "game/UnkReadyObject_b0169.h"
#include "types.h"

// What fn_71006fe430 and fn_71006ff330 do past the ends of the list: step the other way from the index they started at,
// or go on at the other end.
enum UnkTU1118BounceOrWrap : s32 {
    UnkTU1118BounceOrWrap_Bounce = 2,
    UnkTU1118BounceOrWrap_Wrap = 3,
};

// The object fn_71006fe430 and fn_71006ff330 are given. UnkTU1119_l6ff9c4 (game/UnkTU1119.h) is another view.
struct UnkTU1118Stepper {
    u8 pad_0x0[0xac];
    s32 field_0xac;
    u8 pad_0xb0[4];
    s32 field_0xb4;
    u8 pad_0xb8[4];
    s32 step;  // 0xbc
    u8 pad_0xc0[0x78];
    UnkListObject_b0169* field_0x138;
    u8 field_0x140;  // whether field_0x138 is used
    u8 pad_0x141[3];
    UnkTU1118BounceOrWrap field_0x144;
    u8 field_0x148;  // whether field_0x144 is used
    u8 pad_0x149[0xc7];
    u8 field_0x210;  // whether the list at +0x218 is used
    u8 pad_0x211[7];
    u8 field_0x218[8];  // a list object held in place
    u8 pad_0x220[0x12a7c];
    u8 field_0x12c9c;

    // The list, when there is one and its slot 0x20 holds.
    UnkListObject_b0169* List() {
        UnkListObject_b0169* result = nullptr;
        if (field_0x140) {
            result = field_0x138;
            if (result && !result->vf_0x20())
                result = nullptr;
        }
        return result;
    }

    // The number of elements in the list's first element.
    static s32 Count(UnkListObject_b0169* list) {
        if (!list || !list->vf_0x20() || !list->vf_0x28())
            return 0;
        return reinterpret_cast<UnkListObject_b0169*>(list->vf_0x30(0))->vf_0x28();
    }

    // The element at `index` (counted from the end of the list at +0x218 when negative), or null.
    UnkReadyObject_b0169* At(UnkListObject_b0169* list, s32 index) {
        if (index >= 0) {
            if (!list || !list->vf_0x20() || !list->vf_0x28())
                return nullptr;
            list->vf_0x28();
            UnkListObject_b0169* sub = reinterpret_cast<UnkListObject_b0169*>(list->vf_0x30(0));
            if (sub->vf_0x28() <= index)
                return nullptr;
            return sub->vf_0x30(index);
        }
        if (!field_0x210)
            return nullptr;
        UnkListObject_b0169* second = reinterpret_cast<UnkListObject_b0169*>(field_0x218);
        s32 at = second->vf_0x28() + index;
        if (at < 1 || at >= second->vf_0x28())
            return nullptr;
        return second->vf_0x30(at);
    }
};
static_assert(__builtin_offsetof(UnkTU1118Stepper, field_0x218) == 0x218, "layout");
static_assert(__builtin_offsetof(UnkTU1118Stepper, field_0x12c9c) == 0x12c9c, "layout");
