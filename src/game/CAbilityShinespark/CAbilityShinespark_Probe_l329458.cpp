// CAbilityShinespark's unit (tools/tu_map.py unit 433): casts a segment from the actor to the point at +0x458
// through the collision tree (mask 0x10000) and keeps a weak handle (+0x468) to the collision component it hits,
// releasing the one it held when the hit changes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "game/UnkDoorLifeOwner_b56.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::Vector3;

struct UnkAbilityShinespark_l328f58;
struct UnkDoorLifeShield_b56;
struct UnkForcedAreaEmmy_ovb0124;
struct UnkAreaMap_A5_b65;
struct UnkAreaKeyed_A5_b65;
void fn_71007ebd0c(UnkDoorLifeShield_b56* shield);
void fn_71007ec21c(UnkForcedAreaEmmy_ovb0124* self);
bool CForcedMovementAreaComponent_HasNonEmptyEntryForKey(UnkAreaMap_A5_b65* self, const UnkAreaKeyed_A5_b65* collider);

struct UnkPoint_l329458 {
    f32 x;
    f32 y;

    UnkPoint_l329458(const f32& x_, const f32& y_) : x(x_), y(y_) {}
    UnkPoint_l329458(const UnkPoint_l329458& o) : x(o.x), y(o.y) {}
};

struct UnkShinesparkActor_l329458 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64

    Vector3 Position() const { return Vector3(x, y, z); }
};

struct UnkShinesparkLink_l329458 {
    u8 pad_0x0[0x30];
    UnkShinesparkActor_l329458* actor;
};

struct UnkShinesparkCollision_l329458 {
    u8 pad_0x0[0x30];
    UnkDoorLifeOwner_b56* owner;
};

struct UnkShinespark_l329458 {
    u8 pad_0x0[0xc0];
    UnkShinesparkLink_l329458* link;
    u8 pad_0xc8[0x458 - 0xc8];
    UnkPoint_l329458 target;  // 0x458
    u8 pad_0x460[0x8];
    WeakHandle* field_0x468;
};

struct UnkShinesparkHolder_l329458 {
    u8 pad_0x0[0x10];
    base::reflection::ReflectedObject* component;
};

struct UnkHitRef_l329458 {
    WeakHandle* ptr;

    UnkHitRef_l329458() : ptr(nullptr) {}
    ~UnkHitRef_l329458() {
        if (WeakHandle* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

struct UnkHitVec_l329458 {
    f32 x, y, z;
    UnkHitVec_l329458(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkCollisionHit_l329458 {
    UnkHitRef_l329458 object;
    UnkHitRef_l329458 field_0x8;
    s32 id;
    UnkHitVec_l329458 point;
    UnkHitVec_l329458 field_0x20;
    UnkHitVec_l329458 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l329458()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};

struct UnkSegmentHitQuery_l329458 {
    void** vtable;
    UnkCollisionHit_l329458 hit;
    bool field_0x50;
    u32 field_0x54;
    Vector3 origin;
    u64 field_0x68;

    explicit UnkSegmentHitQuery_l329458(const Vector3& from) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin = from;
        field_0x68 = 0;
    }
    ~UnkSegmentHitQuery_l329458() { vtable = g_unk_7101a20ed8 + 2; }
};

struct UnkHitSegment_l329458 {
    UnkPoint_l329458 start;
    UnkPoint_l329458 end;
    UnkPoint_l329458 delta;

    UnkHitSegment_l329458(const UnkPoint_l329458& s, const UnkPoint_l329458& e)
        : start(s), end(e), delta(e.x - s.x, e.y - s.y) {}
};

static inline UnkShinesparkCollision_l329458* AsCollision_l329458(UnkWeakTarget* target) {
    base::reflection::ReflectedObject* obj = reinterpret_cast<UnkShinesparkHolder_l329458*>(target)->component;
    if (fn_710009d50c(obj->refl_GetDynamicClass(), fn_710085fc44()))
        return reinterpret_cast<UnkShinesparkCollision_l329458*>(obj);
    return nullptr;
}

void fn_7100329458(UnkAbilityShinespark_l328f58* ability) {
    UnkShinespark_l329458* self = reinterpret_cast<UnkShinespark_l329458*>(ability);
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    Vector3 pos = self->link->actor->Position();
    UnkHitSegment_l329458 segment(UnkPoint_l329458(pos.x, pos.y), self->target);
    UnkSegmentHitQuery_l329458 query(pos);
    bool hit = fn_7100d5c518(tree, 0x10000, reinterpret_cast<const UnkBox*>(&segment), &query, 2);

    WeakHandle* held = self->field_0x468;
    if (held && held->target) {
        WeakHandle* found = query.hit.object.ptr;
        if (!hit || (found ? found->target : nullptr) != held->target) {
            fn_71007ebd0c(fn_710030a820(AsCollision_l329458(held->target)->owner));
            ResetRef(&self->field_0x468);
        }
    }

    if (!hit)
        return;
    WeakHandle* found = query.hit.object.ptr;
    if (!found)
        return;
    UnkWeakTarget* target = found->target;
    if (!target)
        return;
    held = self->field_0x468;
    if (held && held->target)
        return;
    base::reflection::ReflectedObject* obj = reinterpret_cast<UnkShinesparkHolder_l329458*>(target)->component;
    if (!obj || !fn_710009d50c(obj->refl_GetDynamicClass(), fn_710085fc44()))
        return;
    UnkDoorLifeOwner_b56* owner = reinterpret_cast<UnkShinesparkCollision_l329458*>(obj)->owner;
    if (!owner)
        return;
    UnkDoorLifeShield_b56* shield = fn_710030a820(owner);
    if (!shield)
        return;
    if (CForcedMovementAreaComponent_HasNonEmptyEntryForKey(reinterpret_cast<UnkAreaMap_A5_b65*>(shield),
                                                            reinterpret_cast<const UnkAreaKeyed_A5_b65*>(self->link->actor)))
        return;
    fn_71007ec21c(reinterpret_cast<UnkForcedAreaEmmy_ovb0124*>(shield));
    AssignRef(&self->field_0x468, GetWeakHandle(target));
}
