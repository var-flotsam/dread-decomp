// CFlockingSwarmControllerComponent's unit (tools/tu_map.py 1158): the update step. Counts down the
// lifetimes of the recorded positions, dropping each one that runs out, advances the clocks, then
// refreshes every member's position and target before steering them (fn_710074124c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/UnkZeroVector3.h"
#include "game/CFlockingSwarmControllerComponent.h"
#include "game/UnkFlockingSwarmController.h"
#include "game/UnkTU1161.h"
#include "game/UnkTU83.h"
#include "game/UnkVec3Result.h"
#include "game/UnkVec3_cs.h"
#include "types.h"

using base::math::CVector3D;

struct UnkSwarmMember {
    u8 pad_0x0[0x148];
};

struct UnkSwarmClassData {
    u8 pad_0x0[0x50];
    UnkSwarmMember* members;  // 0x50
    u8 pad_0x58[0xb8];
    s32 member_count;  // 0x110
};

struct UnkSwarmClassHolder {
    u8 pad_0x0[0x10];
    UnkSwarmClassData* data;  // 0x10
};

void fn_710074124c(UnkFlockingSwarmController* self, base::global::CRntVector<UnkVec3_cs>* positions,
                   base::global::CRntVector<UnkVec3_cs>* targets);

// The controller's own step (vf_0x250).
static inline void Step(UnkFlockingSwarmController* self, f32 dt) {
    reinterpret_cast<void (*)(UnkFlockingSwarmController*, f32)>(self->vtable[0x250 / 8])(self, dt);
}

// Moves the later positions down one over the one at `index`.
static inline void ErasePosition(base::global::CRntVector<CVector3D>* v, u32 index) {
    if (index < v->count) {
        for (u64 i = index; i < v->count - 1; ++i)
            v->data[i] = v->data[i + 1];
        v->count = v->count - 1;
    }
}

static inline f32& LifetimeAt(UnkFlockingSwarmController* self, u32 i) {
    return *fn_71000d4a50(reinterpret_cast<UnkFrameVector<f32>*>(&self->lifetimes), i);
}

void fn_7100741aa8(UnkFlockingSwarmController* self, f32 dt) {
    s32 member_count = self->klass->data->member_count;

    // From the last recorded position down to the first.
    u32 i = self->positions.count;
    while ((s32)--i >= 0) {
        LifetimeAt(self, i) -= dt;
        if (!(LifetimeAt(self, i) <= 0.0f))
            continue;
        ErasePosition(&self->positions, i);
        self->lifetimes.EraseAt(i);
    }

    self->time += dt;
    Step(self, dt);
    if (self->cooldown > 0.0f)
        self->cooldown -= dt;

    for (s32 i = 0; i < member_count; ++i) {
        UnkSwarmClassData* data = self->klass->data;
        if (i < data->member_count && data->members) {
            UnkVec3Result position = fn_7100745e24(reinterpret_cast<UnkParent_71007455dc*>(&data->members[i]));
            UnkVec3_cs* p = fn_71000cc374(&self->member_positions, i);
            p->x = position.x;
            p->y = position.y;
            p->z = position.z;
            UnkVec3_cs* t = fn_71000cc374(&self->member_targets, i);
            t->x = g_unk_710164779c.x;
            t->y = g_unk_710164779c.y;
            t->z = g_unk_710164779c.z;
        }
    }

    fn_710074124c(self, &self->member_positions, &self->member_targets);
}
