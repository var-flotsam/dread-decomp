// Unit 2563 (near CMinimapData): places a minimap marker at its owner's position and picks its icon:
// missile or power bomb pickups by item, a generic item otherwise, or a life pickup by its kind.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/ComponentKinds.h"
#include "game/UnkActor.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU55.h"
#include "game/UnkVec3.h"
#include "types.h"

using base::global::CStrId;

struct UnkMinimapSource_e3c6a0 {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0x78];
    CStrId item;  // 0x98
    u8 pad_0xa0[0x8];
    f32 amount;  // 0xa8
    u8 pad_0xac[0x4];
    s32 kind;  // 0xb0
    u8 pad_0xb4[0x4];
    CStrId pickup;  // 0xb8
    u8 pad_0xc0[0x69];
    bool is_item;  // 0x129
};

struct UnkMinimapMarker_e3c6a0 {
    f32 x, y;        // 0x0
    f32 min_x, min_y;  // 0x8
    f32 max_x, max_y;  // 0x10
    CStrId icon;     // 0x18

    // A box 2 * half wide and height tall, standing on the marker's position.
    void SetBounds(f32 half, f32 height) {
        f32 x1 = x - half;
        f32 y1 = y;
        f32 x2 = x + half;
        f32 y2 = y + height;
        min_y = y1;
        min_x = x1;
        max_x = x2;
        max_y = y2;
    }
};

static inline const CStrId& ItemId(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), g_empty_str_id);
    return qid.id;
}

void fn_7100e3c6a0(UnkMinimapSource_e3c6a0* self, UnkMinimapMarker_e3c6a0* marker) {
    UnkActor* owner = self->owner;
    f32 a = owner->field_0x44;
    f32 b = owner->field_0x54;
    f32 c = owner->field_0x64;
    UnkVec3 pos = {a, b, c};
    fn_710007b444(marker, &pos);
    marker->SetBounds(50.0f, 100.0f);

    if (self->is_item) {
        if (self->item == ItemId(g_unk_717275a218)) {
            marker->icon = self->amount > 3.0f ? g_unk_71727c8340 : g_unk_71727c8338;
        } else if (self->item == ItemId(g_unk_717275a298)) {
            marker->icon = g_unk_71727c8348;
        } else {
            marker->icon = g_unk_71727c8320;
            marker->SetBounds(100.0f, 200.0f);
        }
    } else {
        if (!(self->pickup == Kind_LIFE()))
            return;
        if (self->kind == 2)
            marker->icon = g_unk_71727c8328;
        else
            marker->icon = g_unk_71727c8330;
    }
}
