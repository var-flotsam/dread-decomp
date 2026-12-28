// CCharClassBaseTriggerComponent's unit (tools/tu_map.py unit 1562): lists, up to 64, the live shots
// (g_unk_71726af0b0) that touch the trigger's shape: each shot's position is tested and, when it moved since the
// last frame, so is the path it swept (a circle at its last position).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkZeroVector3.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityGhostAura.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/UnkShapeHit_A5_b68.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/CCollider.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// Where a contact is: three floats, passed as words.
struct UnkTriggerPoint_la486d8 {
    u32 x;
    u32 y;
    u32 z;
};

// The contact a shape test reports (vtable g_unk_7101a22c60).
struct UnkTriggerContact_la486d8 {
    void** vtable;
    s32 field_0x8;
    UnkTriggerPoint_la486d8 point;  // 0xc
    u32 field_0x18;
    u32 field_0x1c;
    u32 field_0x20;
    u32 field_0x24;
    u32 field_0x28;
    u32 field_0x2c;
    u32 field_0x30;
    u32 field_0x34;

    UnkTriggerContact_la486d8()
        : vtable(g_unk_7101a22c60 + 2), field_0x8(-1), point{}, field_0x18(0), field_0x1c(0), field_0x20(0),
          field_0x24(0), field_0x28(0), field_0x2c(0), field_0x30(0), field_0x34(0) {}
};

// A direction, copied member by member.
struct UnkTriggerMove_la486d8 : CVector2D {
    UnkTriggerMove_la486d8() {}
    UnkTriggerMove_la486d8(const UnkTriggerMove_la486d8& other) {
        x = other.x;
        y = other.y;
    }
};

struct UnkTriggerShot_la486d8 {
    u8 pad_0x0[0xd0];
    CVector3D pos;   // 0xd0
    CVector3D prev;  // 0xdc: the position last frame
    u8 pad_0xe8[0x62];
    bool alive;  // 0x14a
};

struct UnkTriggerShots_la486d8 {
    u8 pad_0x0[0x58];
    UnkTriggerShot_la486d8** items;  // 0x58
    u32 count;                       // 0x60

    UnkTriggerShot_la486d8** begin() { return items; }
    UnkTriggerShot_la486d8** end() { return items + count; }
};

// A shot inside the trigger and where it touches.
struct UnkTriggerFound_la486d8 {
    UnkTriggerShot_la486d8* shot;
    UnkTriggerPoint_la486d8 point;  // 0x8
};

// The list to fill: its count and room for 64 (4-byte aligned).
struct UnkTriggerFoundList_la486d8 {
    u32 count;
    u8 storage[64 * sizeof(UnkTriggerFound_la486d8)];  // 0x4

    UnkTriggerFound_la486d8* items() { return reinterpret_cast<UnkTriggerFound_la486d8*>(storage); }
    static UnkTriggerFound_la486d8 Make(UnkTriggerShot_la486d8* shot, UnkTriggerPoint_la486d8 point) {
        return {shot, point};
    }
    void Add(UnkTriggerShot_la486d8* shot, const UnkTriggerPoint_la486d8& point) {
        if (count < 64) {
            items()[count] = Make(shot, point);
            ++count;
        }
    }
};

struct UnkTriggerShape_la486d8 {
    u8 pad_0x0[0x158];
    void* owner;  // 0x158
};

struct UnkTriggerComponent_la486d8 {
    u8 pad_0x0[0x88];
    UnkTriggerShape_la486d8* shape;  // 0x88
    u8 pad_0x90[0x9bd - 0x90];
    bool active;  // 0x9bd
};

static inline UnkShapeTester_A5_b68* Tester_la486d8() {
    if (!g_unk_71726a47a0) {
        UnkShapeTester_A5_b68* t = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(t);
        g_unk_71726a47a0 = t;
    }
    return g_unk_71726a47a0;
}

static inline base::math::Matrix44 Transform_la486d8(UnkTriggerShape_la486d8* shape) {
    return fn_7100d36a2c(reinterpret_cast<UnkShape*>(shape));
}

static inline void Flatten_la486d8(CVector2D* out, const CVector3D& v) {
    fn_710007b430(out, &v);
}

// Tests where `shot` is against the trigger's shape; bit 0 is the hit.
static inline UnkColliderResult TestPoint_la486d8(UnkTriggerComponent_la486d8* self, UnkTriggerShot_la486d8* const& shot,
                            UnkTriggerContact_la486d8* contact) {
    CVector2D at;
    UnkShapeTester_A5_b68* tester = Tester_la486d8();
    void* owner = self->shape->owner;
    Flatten_la486d8(&at, shot->pos);
    return fn_7100d572f8(tester, owner, &at, &g_unk_710164779c, reinterpret_cast<u64>(contact)).flags;
}

// The shape test of `other` moving along `move`.
static inline UnkColliderResult TestSwept_la486d8(UnkShapeTester_A5_b68* tester, void* owner,
                                          const base::math::Matrix44& transform, UnkLavaDropsShape_A2_b71* other,
                                          UnkTriggerMove_la486d8 move, UnkTriggerContact_la486d8* contact) {
    return fn_7100d541c0(tester, static_cast<UnkShape*>(owner), const_cast<base::math::Matrix44*>(&transform),
                         reinterpret_cast<UnkShape*>(other), other->body, &move, contact, false);
}

void fn_7100a486d8(UnkTriggerComponent_la486d8* self, UnkTriggerFoundList_la486d8* out) {
    if (!self->active)
        return;
    UnkTriggerShots_la486d8* shots = static_cast<UnkTriggerShots_la486d8*>(g_unk_71726af0b0);
    UnkTriggerShot_la486d8** end = shots->end();
    for (UnkTriggerShot_la486d8** it = shots->begin(); it != end; ++it) {
        if (!*it || !(*it)->alive)
            continue;
        UnkTriggerMove_la486d8 move;
        {
            // How far the shot moved since the last frame.
            const CVector3D& pos = (*it)->pos;
            const CVector3D& prev = (*it)->prev;
            f32 x = pos.x - prev.x, y = pos.y - prev.y, z = pos.z - prev.z;
            Flatten_la486d8(&move, CVector3D{x, y, z});
        }
        UnkTriggerContact_la486d8 contact;
        UnkColliderResult hit;
        if (move.x * move.x + move.y * move.y < 0.1f) {
            hit = TestPoint_la486d8(self, *it, &contact);
        } else {
            hit = TestPoint_la486d8(self, *it, &contact);
            if (!(hit.bits & 1)) {
                UnkLavaDropsShape_A2_b71 circle(&(*it)->prev, 10.0f);
                UnkShapeTester_A5_b68* tester = Tester_la486d8();
                hit = TestSwept_la486d8(tester, self->shape->owner, Transform_la486d8(self->shape), &circle, move, &contact);
            }
        }
        if (hit.bits & 1)
            out->Add(*it, contact.point);
    }
}
