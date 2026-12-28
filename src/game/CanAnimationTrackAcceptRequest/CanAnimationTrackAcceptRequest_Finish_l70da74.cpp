// Unit 1134 (CanAnimationTrackAcceptRequest), fn_710070da74: a track action's step for an instance: restarts
// its motion or stops it by the definition's flags, takes its name and tells the listener.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CActionInstance.h"
#include "game/UnkMotionRule.h"
#include "game/UnkTU1141.h"
#include "types.h"

using base::global::CStrId;

struct UnkPlayer_b42;

struct UnkRefObj_b257a {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 ref_count;  // 0x8
    void Release() {
        if (--ref_count == 0)
            vf_0x10();
    }
};

struct UnkArgs_b257a {
    UnkRefObj_b257a* obj;
    s32 value;
    ~UnkArgs_b257a() {
        if (obj)
            obj->Release();
    }
};

// The arguments' flag at 0xc sits in the tail padding of the base.
struct UnkActionArgs : UnkArgs_b257a {
    bool finished;  // 0xc
};

struct UnkTrackDef_l70da74 {
    u8 pad_0x0[0x14];
    s32 field_0x14;
    u8 pad_0x18[0x34 - 0x18];
    u32 flags;    // 0x34
    CStrId name;  // 0x38
};

struct UnkTrackInstance_l70da74 : UnkRefObj_b257a {
    UnkTrackDef_l70da74* def;  // 0x10
};

struct UnkTrackCall_l70da74 {
    void* action;
    UnkRefObj_b257a* instance;
    bool finished;
};

struct UnkTrackListener_l70da74 {
    virtual void vf_0x0(UnkTrackCall_l70da74* call);
    virtual void vf_0x8(UnkTrackCall_l70da74* call);
};

struct UnkTrackAction_l70da74 {
    void** vtable;
    u64 field_0x8;
    UnkTrackListener_l70da74* listener;  // 0x10
    u64 field_0x18;
    u64 field_0x20;
    UnkRefObj_b257a* player;  // 0x28
    CStrId name;              // 0x30
    u8 motion[0x70];          // 0x38
    f32 field_0xa8;
};

void fn_710070dc8c(UnkTrackAction_l70da74* self, const UnkFlags_71007142e8& mode, bool flag);

static inline void ResetMotion(void* motion, const UnkFlags_71007142e8& all) {
    UnkFlags_71007142e8 parts = all;
    fn_7100714eb4(motion, &parts.bits);
}

void fn_710070da74(void* owner, UnkArgs_b257a* base_args) {
    UnkTrackAction_l70da74* self = static_cast<UnkTrackAction_l70da74*>(owner);
    UnkActionArgs* args = static_cast<UnkActionArgs*>(base_args);
    const bool finished = args->finished;
    UnkTrackInstance_l70da74* instance = static_cast<UnkTrackInstance_l70da74*>(args->obj);
    UnkTrackDef_l70da74* def = instance->def;
    if ((!finished && (def->flags & 1)) || (def->flags & 2)) {
        if (args->value & 1) {
            ResetMotion(self->motion, UnkFlagsAll_71007142e8());
            self->field_0xa8 = fn_7100c95f34(reinterpret_cast<UnkPlayer_b42*>(args->obj));
        } else if (def->field_0x14 == 1 || !(def->flags & 2)) {
            self->field_0xa8 = fn_7100c95f34(reinterpret_cast<UnkPlayer_b42*>(instance));
        } else if (!(args->value & 2)) {
            fn_710070dc8c(self, UnkFlags_71007142e8(4), true);
        }
    }
    self->name = static_cast<UnkTrackInstance_l70da74*>(args->obj)->def->name;
    if (self->player) {
        self->player->Release();
        self->player = nullptr;
    }
    if (self->listener) {
        UnkTrackCall_l70da74 call = {self, args->obj, args->finished};
        self->listener->vf_0x8(&call);
    }
}
