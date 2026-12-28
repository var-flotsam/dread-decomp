// CCharClassLogicSoundEvent's unit: fires the sound event of this logic for an actor, at the position of
// the actor, moved to the transform of the node its second id names when there is one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU101.h"
#include "types.h"

using base::global::CStrId;

struct UnkSoundEvent_lcc6788 {
    virtual ~UnkSoundEvent_lcc6788();
    u8 pad_0x8[0x28];
    s32 ref_count;  // 0x30
    u8 pad_0x34[0x14];
};

// A counted reference to an event.
struct UnkSoundEventRef_lcc6788 {
    UnkSoundEvent_lcc6788* ptr;

    UnkSoundEventRef_lcc6788() : ptr(nullptr) {}
    explicit UnkSoundEventRef_lcc6788(UnkSoundEvent_lcc6788* p) : ptr(p) {
        if (ptr)
            ++ptr->ref_count;
    }
    UnkSoundEventRef_lcc6788& operator=(const UnkSoundEventRef_lcc6788& other) {
        if (UnkSoundEvent_lcc6788* p = other.ptr) {
            UnkSoundEvent_lcc6788* old = ptr;
            ptr = p;
            ++p->ref_count;
            if (old && --old->ref_count == 0)
                delete old;
        }
        return *this;
    }
    ~UnkSoundEventRef_lcc6788() {
        if (ptr && --ptr->ref_count == 0)
            delete ptr;
    }
};

struct UnkSoundEventLogic_lcc6788;
struct UnkSoundEventArg_lcc6788;

UnkSoundEventRef_lcc6788 fn_7100cc6788(UnkSoundEventLogic_lcc6788* self, const CStrId* name, void* owner,
                                       const u64* arg, const UnkSoundEventArg_lcc6788* arg2);

struct UnkSoundPosition_lcc6320 {
    f32 x;
    f32 y;
    f32 z;
};

struct UnkSoundActor_lcc6320 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x1c0];
    UnkEntity* shape;  // 0x228
};
static_assert(__builtin_offsetof(UnkSoundActor_lcc6320, shape) == 0x228, "layout");

struct UnkLogicSoundEventFire {
    u8 pad_0x0[0x10];
    CStrId name;  // 0x10
    CStrId node;  // 0x18
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100cc6320(UnkLogicSoundEventFire* self, UnkSoundActor_lcc6320** actor_ref) {
    UnkSoundActor_lcc6320* actor = *actor_ref;
    f32 x = actor->x;
    f32 y = actor->y;
    f32 z = actor->z;
    UnkSoundPosition_lcc6320 pos = {x, y, z};
    base::math::Matrix44 m;
    if (self->node.data != &g_string_pool->empty) {
        m = {};
        m.m[15] = 1.0f;
        m.m[10] = 1.0f;
        m.m[5] = 1.0f;
        m.m[0] = 1.0f;
        if (actor->shape) {
            u64 key = self->node.data->Key();
            if (fn_71011735e8(actor->shape, &key, &m, 0)) {
                pos.x = m.m[3];
                pos.y = m.m[7];
                pos.z = m.m[11];
            }
        }
    }
    // The sound event list of the game manager sits at +0x1b00.
    fn_7100cc6788(
        reinterpret_cast<UnkSoundEventLogic_lcc6788*>(g_unk_7101d47310->pad_0x1b00), &self->name, &pos, reinterpret_cast<const u64*>(actor_ref),
        reinterpret_cast<const UnkSoundEventArg_lcc6788*>(&g_unk_7108b6c460));
}
