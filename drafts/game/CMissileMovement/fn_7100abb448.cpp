// CMissileMovement unit (tools/tu_map.py unit 1618): handles a missile's contact against one collider. With no
// sound player object it defers to fn_7100ac4fcc; otherwise it builds one hit record (where the missile meets
// the object's sphere) and hands it to fn_7100ac5b8c.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/global/CStrId.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CDroppableComponent.h"
#include "game/CMeleeComponent.h"
#include "game/CShotManager/CTunableShotManager.h"
#include "game/UnkAnimationComponent.h"
#include "game/logic/collision/CCollider.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharClassAutoexplodeProjectile3DTrack.h"
#include "types.h"

#include <math.h>
#include <new>

extern void* g_unk_7101a96350[];

struct UnkVec3_labb448 {
    f32 x;
    f32 y;
    f32 z;

    UnkVec3_labb448() = default;
    UnkVec3_labb448(f32 x, f32 y, f32 z) : x(x), y(y), z(z) {}
    UnkVec3_labb448(const UnkVec3_labb448& o) : x(o.x), y(o.y), z(o.z) {}
    UnkVec3_labb448& operator=(const UnkVec3_labb448& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

// A counted reference to a weak handle, handed over by value.
struct UnkWeakRef_lab73c0 {
    WeakHandle* handle;

    explicit UnkWeakRef_lab73c0(WeakHandle* p) : handle(nullptr) {
        if (p) {
            ++p->ref_count;
            handle = p;
        }
    }
    ~UnkWeakRef_lab73c0() {
        WeakHandle* p = handle;
        if (p && --p->ref_count == 0)
            p->vf_0x10();
    }
};

// The object the sound player hands out: a sphere between two heights.
struct UnkSoundObject_labb448 : UnkWeakTarget {
    u8 pad_0x8[0x40 - 0x8];
    f32 bottom;  // 0x40
    u8 pad_0x44[0x48 - 0x44];
    f32 top;  // 0x48
    u8 pad_0x4c[0x60 - 0x4c];
    bool dirty;  // 0x60
};

static inline void Refresh(UnkSoundObject_labb448* obj) {
    reinterpret_cast<void (*)(UnkSoundObject_labb448*)>((*reinterpret_cast<void***>(obj))[0x98 / 8])(obj);
}

struct UnkCharActor_labb448 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* char_class;  // 0x220
};

struct UnkActorHandle_labb448 {
    u8 pad_0x0[0x10];
    UnkCharActor_labb448* actor;  // 0x10
};

struct UnkNamed_labb448 {
    u8 pad_0x0[0x108];
    base::global::StringPoolEntry* name;  // 0x108
};

struct UnkMissileMovement_labb448 {
    u8 pad_0x0[0x40];
    UnkVec3_labb448 dir;  // 0x40
    u8 pad_0x4c[0x230 - 0x4c];
    UnkActorHandle_labb448* owner;  // 0x230
    u8 pad_0x238[0x4a8 - 0x238];
    UnkWeakRef own_collider;  // 0x4a8
    u8 pad_0x4b0[0x5f0 - 0x4b0];
    UnkNamed_labb448* named;  // 0x5f0
};

// A counted reference kept in a hit record.
struct UnkHitRef_labb448 {
    WeakHandle* handle;

    ~UnkHitRef_labb448() {
        WeakHandle* p = handle;
        if (p && --p->ref_count == 0)
            p->vf_0x10();
    }
};

#pragma pack(push, 4)
struct UnkHit_labb448 {
    UnkHitRef_labb448 object;  // 0x0
    UnkHitRef_labb448 target;  // 0x8
    s32 part;                  // 0x10
    UnkVec3_labb448 pos;       // 0x14
    u64 field_0x20;            // 0x20
    u32 field_0x28;            // 0x28
    UnkVec3_labb448 normal;    // 0x2c
    u64 field_0x38;            // 0x38
    u32 field_0x40;            // 0x40
    u32 field_0x44;            // 0x44
};
static_assert(sizeof(UnkHit_labb448) == 0x48, "hit");

// Up to 32 hit records, sorted nearest first from `order`.
struct UnkHitList_labb448 {
    void* vtable;
    u32 count;
    u8 storage[32 * sizeof(UnkHit_labb448)];
    UnkVec3_labb448 order;  // 0x90c

    UnkHit_labb448* begin() { return reinterpret_cast<UnkHit_labb448*>(storage); }
    UnkHit_labb448* end() { return begin() + count; }

    UnkHitList_labb448() : vtable(&g_unk_7101a96350[2]), count(0) {}
    ~UnkHitList_labb448() {
        vtable = &g_unk_7101a70eb0[2];
        for (u32 i = 0; i < count; ++i)
            begin()[i].~UnkHit_labb448();
    }
};
#pragma pack(pop)
static_assert(__builtin_offsetof(UnkHitList_labb448, order) == 0x90c, "order");

struct UnkEntry_7100abbd40;
struct UnkCmp_7100abbd40;
void fn_7100abbd40(UnkEntry_7100abbd40*, UnkEntry_7100abbd40*, UnkCmp_7100abbd40&);

struct UnkWeakTargetSlot_A5_b63;

bool fn_7100ac4fcc(UnkMissileMovement_labb448* self, const UnkVec3_labb448* from, const UnkVec3_labb448* to,
                   bool flag, bool check, UnkWeakRef_lab73c0 collider);
bool fn_7100ac5b8c(UnkMissileMovement_labb448* self, UnkHitList_labb448* hits, bool flag,
                   const UnkVec3_labb448* dir, const UnkVec3_labb448* from, const UnkVec3_labb448* delta);

static inline f32 DistSq(const UnkVec3_labb448& a, const UnkVec3_labb448& b) {
    f32 x = a.x - b.x;
    f32 y = a.y - b.y;
    f32 z = a.z - b.z;
    return x * x + y * y + z * z;
}

static inline bool IsLive(WeakHandle* handle) {
    return handle && handle->target;
}

static inline WeakHandle* HandleOf(UnkWeakTarget* target) {
    return target ? GetWeakHandle(target) : nullptr;
}

bool fn_7100abb448(UnkMissileMovement_labb448* self, const UnkVec3_labb448* from_p, const UnkVec3_labb448* to_p,
                   bool flag, bool check, UnkWeakRef_lab73c0 collider) {
    UnkSoundObject_labb448* obj = static_cast<UnkSoundObject_labb448*>(fn_7100ed77a0(g_unk_71726af0b0));
    if (obj) {
        UnkVec3_labb448 from = *from_p;
        UnkVec3_labb448 to = *to_p;
        UnkVec3_labb448 delta(to.x - from.x, to.y - from.y, to.z - from.z);
        f32 inv = 1.0f / (sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z) + 0.0001f);
        UnkVec3_labb448 dir(delta.x * inv, delta.y * inv, delta.z * inv);

        if (obj->dirty)
            Refresh(obj);
        f32 radius = (obj->top - obj->bottom) * 0.5f;
        f32 radius_sq = radius * radius;
        base::math::Matrix44 m = fn_7100d36a2c(reinterpret_cast<UnkShape*>(obj));
        UnkVec3_labb448 center(m.m[3], m.m[7], m.m[11]);
        UnkWeakRef_lab73c0 handle(HandleOf(obj));

        UnkVec3_labb448 n = self->dir;
        UnkVec3_labb448 at = to;
        if (DistSq(from, center) <= radius_sq) {
            at = from;
        } else if (DistSq(to, center) <= radius_sq) {
        } else if ((center.x - to.x) * n.x + (center.y - to.y) * n.y + (center.z - to.z) * n.z < 0.0f) {
            at.x = from.x + (to.x - from.x) * 0.5f;
            at.y = from.y + (to.y - from.y) * 0.5f;
            at.z = from.z + (to.z - from.z) * 0.5f;
        } else {
            UnkActorHandle_labb448* owner = self->owner;
            if (!owner || !owner->actor)
                return false;
            UnkAnimationComponent* char_class = owner->actor->char_class;
            if (!char_class)
                return false;
            if (!fn_710117b348(char_class, CCharClassAutoexplodeProjectile3DTrack::refl_GetClass()))
                return false;
            UnkVec3_labb448 e(center.x - from.x, center.y - from.y, center.z - from.z);
            f32 e_inv = 1.0f / (sqrtf(e.x * e.x + e.y * e.y + e.z * e.z) + 0.0001f);
            f32 back = radius + 25.0f;
            at.x = center.x - back * (e.x * e_inv);
            at.y = center.y - back * (e.y * e_inv);
            at.z = center.z - back * (e.z * e_inv);
        }

        UnkHitList_labb448 hits;
        hits.order = from;
        UnkHit_labb448* hit = &hits.begin()[hits.count];
        hit->object.handle = nullptr;
        AssignRef(&hit->object.handle, handle.handle);
        hit->target.handle = nullptr;
        hit->part = -1;
        hit->pos = at;
        hit->field_0x20 = 0;
        hit->field_0x28 = 0;
        hit->normal.x = -n.x;
        hit->normal.y = -n.y;
        hit->normal.z = -n.z;
        hit->field_0x38 = 0x1800000000;
        hit->field_0x40 = 0;
        ++hits.count;
        UnkVec3_labb448 order = hits.order;
        fn_7100abbd40(reinterpret_cast<UnkEntry_7100abbd40*>(hits.begin()),
                      reinterpret_cast<UnkEntry_7100abbd40*>(hits.end()), reinterpret_cast<UnkCmp_7100abbd40&>(order));

        UnkWeakTarget* target = nullptr;
        if (check) {
            bool use_own = self->named->name != &g_string_pool->empty && IsLive(self->own_collider.handle);
            WeakHandle** ref = &collider.handle;
            if (!IsLive(*ref)) {
                if (use_own)
                    ref = &self->own_collider.handle;
            }
            target = *ref ? (*ref)->target : nullptr;
        }
        for (UnkHit_labb448& h : hits)
            fn_710092f0b4(reinterpret_cast<UnkWeakTargetSlot_A5_b63*>(&h), target);

        return fn_7100ac5b8c(self, &hits, true, &dir, &from, &delta);
    }
    return fn_7100ac4fcc(self, from_p, to_p, flag, check, UnkWeakRef_lab73c0(collider.handle));
}
