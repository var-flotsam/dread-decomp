// CBigFistAIComponent: enables the navigation, sends it the offset for the side the target is on
// (and keeps that offset when it is not zero), then resets three animation tracks and sets a flag.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game/CActorComponent.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAIComponent.h"
#include "game/UnkActor.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::Vector3;

// The offsets for a target on the right and on the left.
__attribute__((visibility("hidden"))) extern const Vector3 g_unk_710164935c;
__attribute__((visibility("hidden"))) extern const Vector3 g_unk_7101649368;

// The query handed to the navigation.
struct UnkOffsetQuery_l3e84bc {
    void** vtable;
    Vector3 offset;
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
        field_0x34 = 0;
        field_0x20 = 0;
        field_0x28 = 0;
        vtable = g_unk_7101a24b58 + 2;
        field_0x30 = 0;
        field_0x18 = 0;
        field_0x1c = 1;
    }

    void SetOffset(const Vector3& value) {
        offset = value;
        field_0x14 = 1;
    }
};

struct UnkOffsetHolder_l3e84bc {
    u8 pad_0x0[0x70];
    Vector3 offset;
};

struct UnkBigFistAI_l3e84bc : UnkAIComponent {
    u8 pad_0x146b0[0x14b54 - 0x146b0];
    bool field_0x14b54;
};

static inline bool NearZero(f32 value) {
    return value - 0.001f <= 0.0f && value + 0.001f >= 0.0f;
}

static inline bool NearZero(const Vector3& v) {
    return NearZero(v.x) && NearZero(v.y) && NearZero(v.z);
}

void fn_71003e84bc(UnkBigFistAI_l3e84bc* self) {
    UnkNavigation* nav = fn_71010fccf8(self);
    UnkOffsetHolder_l3e84bc* holder = static_cast<UnkOffsetHolder_l3e84bc*>(self->field_0x30->field_0x218);
    UnkActor* target = fn_7100d7c990(self->field_0x30);
    const bool can_navigate = nav && target;
    if (holder && can_navigate) {
        fn_710024fa0c(reinterpret_cast<UnkStruct_710024fa0c*>(nav), true);
        UnkOffsetQuery_l3e84bc query;
        Vector3 offset =
            target->field_0x44 - self->field_0x30->field_0x44 > 0.0f ? g_unk_710164935c : g_unk_7101649368;
        query.SetOffset(offset);
        fn_71006f4b0c(nav, &query, 1);
        if (!NearZero(offset))
            holder->offset = offset;
    }
    UnkActorTarget* animation = static_cast<UnkActorTarget*>(self->field_0x30->field_0x220);
    if (animation) {
        fn_710117662c(animation, 0xb, 0, false, false, -1.0f);
        fn_7101178e08(animation, 6, false, false, -1.0f);
        fn_7101178e08(animation, 0xc, false, false, -1.0f);
    }
    self->field_0x14b54 = true;
}
