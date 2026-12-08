// behaviortree::CDaivoBackToPositionAction: picks the end of the AI's range on the target's side,
// keeps it as the goal and sends a go-to-point request with it to the navigation.
// Names and layouts are placeholders.

#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkActor.h"
#include "game/UnkTU2702.h"
#include "game_s2/UnkParams.h"
#include "types.h"

extern void* g_unk_7101a25b60[];

struct UnkDaivoPoint {
    f32 x;
    f32 y;
    f32 z;
};

struct UnkDaivoWords {
    u64 a;
    u64 b;
};

namespace {

using UnkPoint = UnkDaivoPoint;
using UnkWords = UnkDaivoWords;

// A point target (reflected as CAIGotoPointNavigationState::SPointTarget).
struct UnkPointTarget {
    void** vtable;
    UnkPoint pos;

    explicit UnkPointTarget(const UnkPoint& p) : vtable(g_unk_7101a25b60 + 2), pos(p) {}
};

// The go-to-point parameter block handed to the navigation.
struct UnkGotoParams {
    void** vtable;
    f32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    u8 field_0x14;
    u8 pad_0x15[3];
    f32 field_0x18;
    u8 field_0x1c;
    u8 pad_0x1d[3];
    UnkWords field_0x20;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;
    u8 pad_0x38[4];
    u8 field_0x3c;
    u8 field_0x3d;
    u8 field_0x3e;
    u8 pad_0x3f;
    u8 field_0x40;
    u8 pad_0x41[7];
    u64 field_0x48;
    u64 field_0x50;
    u8 field_0x58;
    u8 pad_0x59[15];
    u8 field_0x68;
    u8 pad_0x69;
    u8 field_0x6a;
    u8 pad_0x6b[5];
    base::reflection::UnkReflValue target;
    u8 field_0x88;
    u8 pad_0x89[7];

    explicit UnkGotoParams(f32 dir)
        : vtable(g_unk_7101a25b38 + 2), field_0x8(dir), field_0xc(0), field_0x10(0), field_0x14(1),
          field_0x18(1.0f), field_0x1c(1), field_0x20{0, 0}, field_0x30(0), field_0x34(1), field_0x3c(0),
          field_0x3e(0), field_0x40(0), field_0x48(0), field_0x50(0), field_0x58(0), field_0x68(0),
          field_0x6a(0), field_0x88(1) {
        target.data = nullptr;
        target.type = nullptr;
        target.kind = 2;
        target.by_reference = 1;
    }

    ~UnkGotoParams() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&target);
    }

    // Stores the point target in the reflected value, in place when it already holds a compatible type.
    void SetTarget(const base::reflection::CType* type, const void* object) {
        const base::reflection::CType* cur = target.type;
        if (cur && target.by_reference == 0 &&
            (cur == type ? *reinterpret_cast<void* const*>(reinterpret_cast<const char*>(type) + 0x48) != nullptr
                         : fn_710009d52c(type, cur))) {
            fn_71000a1cc8(&target, type, object);
        } else {
            fn_71000a1c60(&target);
            fn_71000a18d4(&target, type, object, 0);
        }
    }
};

struct UnkAIState {
    u8 pad_0x0[0xc5];
    u8 field_0xc5;
};

struct UnkAIComponentView {
    u8 pad_0x0[0x1610];
    UnkAIState* field_0x1610;
};

}  // namespace

struct UnkDaivoBackToPositionAction {
    u8 pad_0x0[0x18];
    UnkActor* owner;
    u8 pad_0x20[0xc];
    UnkPoint goal;
    f32 dir;
    u32 field_0x3c;
    u32 field_0x40;
    u8 pad_0x44[4];
    UnkWords field_0x48;
};

bool fn_71004dd3d8(UnkDaivoBackToPositionAction* self) {
    UnkActor* owner = self->owner;
    if (!owner)
        return false;

    void* ai = owner->field_0x240;
    void* navigation = owner->field_0x298;
    UnkActor* target = fn_7100d7c990(owner);
    if (!ai || !navigation || !target)
        return false;

    UnkActor* me = self->owner;
    f32 x = me->field_0x44;
    f32 y = me->field_0x54;
    f32 z = me->field_0x64;
    f32 targetX = target->field_0x44;
    UnkPoint low = {x, y, z};
    UnkPoint high = {x, y, z};
    {
        u32 kind = 2;
        if (!fn_71010fc864(reinterpret_cast<UnkBigFistAI3_ovb0050*>(ai),
                           reinterpret_cast<UnkBigFistKind_ovb0050*>(&kind),
                           reinterpret_cast<UnkBigFistLimit_ovb0050*>(&low),
                           reinterpret_cast<UnkBigFistLimit_ovb0050*>(&high)))
            return false;
    }

    f32 dir = targetX - x > 0.0f ? 1.0f : -1.0f;
    const UnkPoint& goal = dir < 0.0f ? high : low;
    self->goal = goal;
    self->dir = dir;
    self->field_0x3c = 0;
    self->field_0x40 = 0;

    UnkGotoParams params(dir);
    UnkPointTarget point(goal);
    params.SetTarget(fn_7100701c54(), &point);
    params.field_0x3d = reinterpret_cast<UnkAIComponentView*>(ai)->field_0x1610->field_0xc5;
    params.field_0x3e = 1;
    params.field_0x20 = self->field_0x48;
    params.field_0x30 = 1;
    fn_71006f4b0c(navigation, &params, 1);
    fn_7101105e14(reinterpret_cast<UnkQuetzoaDodgeAI_A3_b76*>(ai), 0.0f);
    return true;
}
