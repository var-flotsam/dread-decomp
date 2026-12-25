// CAbilityShinespark's unit: when the ability's check passes, tests the segment from the owner's position along
// its direction (scaled by a tunable) against the collision tree and returns whether it hits.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "base/math/CVector.h"
#include "game/CAbilityShinespark.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::math::CVector2D;

struct UnkHitRef_l32ec84 {
    base::RefCounted* ptr;

    UnkHitRef_l32ec84() : ptr(nullptr) {}
    ~UnkHitRef_l32ec84() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkHitVec_l32ec84 {
    f32 x, y, z;
    UnkHitVec_l32ec84(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkCollisionHit_l32ec84 {
    UnkHitRef_l32ec84 object;
    UnkHitRef_l32ec84 field_0x8;
    s32 id;
    UnkHitVec_l32ec84 point;
    UnkHitVec_l32ec84 field_0x20;
    UnkHitVec_l32ec84 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l32ec84()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};

// The hit query the segment test fills.
struct UnkSegmentQuery_l32ec84 {
    void** vtable;
    UnkCollisionHit_l32ec84 hit;
    bool field_0x50;

    UnkSegmentQuery_l32ec84() {
        vtable = g_unk_7101a23590 + 2;
        field_0x50 = false;
    }
    ~UnkSegmentQuery_l32ec84() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkSegment_l32ec84 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkSegment_l32ec84(const CVector2D& s, const CVector2D& e) : start(s), end(e) {
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

struct UnkShinesparkTunable_l32ec84 {
    u8 pad_0x0[0x7c];
    f32 probe_length;
};

struct UnkShinesparkMove_l32ec84 {
    u8 pad_0x0[0x58];
    CVector2D dir;
    u8 pad_0x60[0x368];
    u32 collision_mask;  // 0x3c8
};
static_assert(__builtin_offsetof(UnkShinesparkMove_l32ec84, collision_mask) == 0x3c8, "layout");

struct UnkShinesparkActor_l32ec84 {
    u8 pad_0x0[0x44];
    f32 x;
    u8 pad_0x48[0xc];
    f32 y;
    u8 pad_0x58[0x1a0];
    UnkShinesparkMove_l32ec84* move;  // 0x1f8
};
static_assert(__builtin_offsetof(UnkShinesparkActor_l32ec84, move) == 0x1f8, "layout");

struct UnkShinesparkOwner_l32ec84 {
    u8 pad_0x0[0x30];
    UnkShinesparkActor_l32ec84* actor;
};

struct UnkShinespark_l32ec84 {
    u8 pad_0x0[0xc0];
    UnkShinesparkOwner_l32ec84* owner;
    u8 pad_0xc8[0x388];
    f32 field_0x450;
    f32 field_0x454;
};
static_assert(__builtin_offsetof(UnkShinespark_l32ec84, field_0x450) == 0x450, "layout");

bool fn_710032edd0(UnkShinespark_l32ec84* self, f32* a, f32* b);

bool fn_710032ec84(UnkShinespark_l32ec84* self) {
    if (!fn_710032edd0(self, &self->field_0x450, &self->field_0x454))
        return false;

    UnkShinesparkActor_l32ec84* actor = self->owner->actor;
    UnkShinesparkMove_l32ec84* move = actor->move;
    f32 length = reinterpret_cast<const UnkShinesparkTunable_l32ec84*>(&g_tunable_ability_shinespark)->probe_length;
    CVector2D pos{actor->x, actor->y};
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    UnkSegment_l32ec84 segment(pos, CVector2D{length * move->dir.x + pos.x, length * move->dir.y + pos.y});
    UnkSegmentQuery_l32ec84 query;
    return fn_7100d5c518(tree, move->collision_mask, reinterpret_cast<const UnkBox*>(&segment), &query, 1);
}
