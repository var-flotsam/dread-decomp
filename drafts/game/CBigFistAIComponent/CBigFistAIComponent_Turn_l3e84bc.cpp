// CBigFistAIComponent: enables the navigation, sends it the offset for the side the target is on
// (and keeps that offset when it is not zero), then resets three animation tracks and sets a flag.
// Names and layouts are placeholders.
#include "game/CActorComponent.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAIComponent.h"
#include "game/UnkActor.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

struct UnkOffset_l3e84bc {
    f32 x;
    f32 y;
    f32 z;
};

__attribute__((visibility("hidden"))) extern const UnkOffset_l3e84bc g_unk_710164935c;
__attribute__((visibility("hidden"))) extern const UnkOffset_l3e84bc g_unk_7101649368;

struct UnkOffsetQuery_l3e84bc {
    void** vtable;
    UnkOffset_l3e84bc offset;
    u8 field_0x14;
    u8 pad_0x15[3];
    u32 field_0x18;
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;

    UnkOffsetQuery_l3e84bc() {
        vtable = g_unk_7101a24b58 + 2;
        __builtin_memset(&offset, 0, 13);
        field_0x18 = 0;
        field_0x1c = 1;
        field_0x20 = 0;
        field_0x28 = 0;
        field_0x30 = 0;
        field_0x34 = 0;
    }
};

struct UnkOffsetHolder_l3e84bc {
    u8 pad_0x0[0x70];
    UnkOffset_l3e84bc offset;
};

struct UnkBigFistAI_l3e84bc : UnkAIComponent {
    u8 pad_0x146b0[0x14b54 - 0x146b0];
    bool field_0x14b54;
};

inline bool NearZero(f32 value, f32 epsilon) {
    return value + epsilon >= 0.0f && value - epsilon <= 0.0f;
}

inline bool NearZero(UnkOffset_l3e84bc offset) {
    const f32 epsilon = 0.001f;
    return NearZero(offset.x, epsilon) && NearZero(offset.y, epsilon) && NearZero(offset.z, epsilon);
}

void fn_71003e84bc(UnkBigFistAI_l3e84bc* self) {
    UnkNavigation* nav = fn_71010fccf8(self);
    UnkOffsetHolder_l3e84bc* holder = static_cast<UnkOffsetHolder_l3e84bc*>(self->field_0x30->field_0x218);
    UnkActor* target = fn_7100d7c990(self->field_0x30);
    if (holder && nav && target) {
        fn_710024fa0c(reinterpret_cast<UnkStruct_710024fa0c*>(nav), true);
        UnkOffsetQuery_l3e84bc query;
        query.field_0x14 = 1;
        const UnkOffset_l3e84bc* offset =
            target->field_0x44 - self->field_0x30->field_0x44 > 0.0f ? &g_unk_710164935c : &g_unk_7101649368;
        query.offset = *offset;
        fn_71006f4b0c(nav, &query, 1);
        if (!NearZero(*offset))
            holder->offset = *offset;
    }
    UnkActorTarget* animation = static_cast<UnkActorTarget*>(self->field_0x30->field_0x220);
    if (animation) {
        fn_710117662c(animation, 0xb, 0, false, false, -1.0f);
        fn_7101178e08(animation, 6, false, false, -1.0f);
        fn_7101178e08(animation, 0xc, false, false, -1.0f);
    }
    self->field_0x14b54 = true;
}
