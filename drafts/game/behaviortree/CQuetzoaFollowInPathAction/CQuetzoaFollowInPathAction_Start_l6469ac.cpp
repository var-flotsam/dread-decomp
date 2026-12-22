// behaviortree::CQuetzoaFollowInPathAction: marks the action started and, when the owner's AI is a
// CQuetzoaAIComponent with a path, sends the owner's +0x298 target a kind-3 block to follow it.
// Names and layouts are placeholders.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "game_s2/UnkParams.h"
#include "game_s2/UnkRefPtr.h"
#include "types.h"

extern void* g_unk_7101a59f90[];

struct UnkFollowInPathAction_l6469ac {
    u8 pad_0x0[0x18];
    UnkActor* owner;
    u8 pad_0x20[0x14];
    u8 field_0x34;
};

namespace {

struct UnkXYZ_l6469ac {
    f32 x = 0.0f;
    f32 y = 0.0f;
    f32 z = 0.0f;
};

// The path the handle refers to.
struct UnkPath_l6469ac {
    u8 pad_0x0[0x30];
    u8 field_0x30;
};

struct UnkPathHandle_l6469ac : UnkRefObject {
    UnkPath_l6469ac* target;
};

// The AI's path: the handle to it and the point it starts from.
struct UnkPathFollow_l6469ac {
    UnkPathHandle_l6469ac* handle;
    u8 pad_0x8[0x2c];
    UnkXYZ_l6469ac field_0x34;

    UnkPath_l6469ac* Path() const {
        if (!handle)
            return nullptr;
        UnkRefPtr held;
        held.ptr = handle;
        ++handle->ref_count;
        return handle->target;
    }
};

struct UnkQuetzoaAI_l6469ac {
    void** vtable;
    u8 pad_0x8[0x14ab8];
    UnkPathFollow_l6469ac field_0x14ac0;

    const base::reflection::CClass* vf_0x0() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkQuetzoaAI_l6469ac*)>(vtable[0])(this);
    }
};
static_assert(__builtin_offsetof(UnkQuetzoaAI_l6469ac, field_0x14ac0) == 0x14ac0, "");

struct UnkFlag_l6469ac {
    u8 value = 0;
};

struct UnkFacing_l6469ac {
    f32 x = 0.0f;
    f32 y = 0.0f;
    f32 z = 0.0f;
    bool set = false;
};

struct UnkSpeed_l6469ac {
    f32 value;
    bool set = false;
};

struct UnkPoint_l6469ac {
    UnkXYZ_l6469ac pos;
    bool set = false;
};

// The kind-3 block handed to fn_71006f4b0c.
struct UnkParams3_l6469ac {
    void** vtable;
    UnkFacing_l6469ac facing;          // 0x8
    UnkSpeed_l6469ac speed;            // 0x18
    u64 field_0x20 = 0;
    u64 field_0x28 = 0;
    bool field_0x30 = false;
    u32 kind;                          // 0x34
    void* path;                        // 0x38
    bool path_set = false;             // 0x40
    u32 field_0x44;
    bool field_0x48 = false;
    u32 field_0x4c;
    bool field_0x50 = false;
    bool field_0x51;
    bool field_0x52 = false;
    UnkPoint_l6469ac start;            // 0x54

    UnkParams3_l6469ac() : vtable(g_unk_7101a59f90 + 2), kind(3) {}
};

inline void SendFollowPath(void* sink, const UnkPathFollow_l6469ac& follow, const UnkFollowInPathAction_l6469ac* self,
                           const UnkActor* target) {
    UnkParams3_l6469ac params;
    UnkPath_l6469ac* path = follow.Path();
    if (!path)
        return;
    params.path = &path->field_0x30;
    params.path_set = true;
    params.speed.value = 1.0f;
    params.speed.set = true;
    params.field_0x44 = 1;
    params.field_0x48 = true;
    params.field_0x4c = 1;
    params.field_0x50 = true;
    params.field_0x51 = true;
    params.field_0x52 = true;
    params.start.pos = follow.field_0x34;
    params.start.set = true;
    params.facing.x = target->field_0x44 - self->owner->field_0x44 >= 0.0f ? 1.0f : -1.0f;
    params.facing.y = 0.0f;
    params.facing.z = 0.0f;
    params.facing.set = true;
    fn_71006f4b0c(sink, &params, 1);
}

}  // namespace


void fn_71006469ac(UnkFollowInPathAction_l6469ac* self) {
    self->field_0x34 = 1;
    UnkQuetzoaAI_l6469ac* ai = static_cast<UnkQuetzoaAI_l6469ac*>(self->owner->field_0x240);
    if (ai && !fn_710009d50c(ai->vf_0x0(), fn_7100649630()))
        ai = nullptr;
    void* sink = self->owner->field_0x298;
    UnkActor* target = fn_7100d7c990(self->owner);
    if (!ai || !sink || !target)
        return;
    SendFollowPath(sink, ai->field_0x14ac0, self, target);
}
