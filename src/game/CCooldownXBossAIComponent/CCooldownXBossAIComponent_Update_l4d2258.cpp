// CCooldownXBossAIComponent unit: places each attached actor at its node's transform, advances the
// timers and, when a timer runs out (and no lock-on missile is flying), asks for the next state.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCooldownXBossAIComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkActor.h"
#include "game/UnkCooldownXTunable.h"
#include "game/UnkFanBombList_ovb0122.h"
#include "types.h"

using base::math::Matrix44;
using base::math::Vector3;
using base::reflection::CType;

struct UnkCooldownXBossTimeline_b60a2;
void fn_71004d3f44(UnkCooldownXBossTimeline_b60a2* self);

struct UnkReflObject_l4d2258 {
    void** vtable;
    const CType* vf_0x0() { return reinterpret_cast<const CType* (*)(UnkReflObject_l4d2258*)>(vtable[0])(this); }
};

// A counted reference to a projectile.
struct UnkProjectileRef : base::RefCounted {
    UnkReflObject_l4d2258* field_0x10;
};

struct UnkProjectileList {
    UnkProjectileRef** data;
    u32 count;
};

struct UnkBossTunables {
    u8 pad_0x0[0xc70];
    f32 field_0xc70;  // time before the next state
};

struct UnkNodeKey {
    u8 pad_0x0[0x30];
    u64 field_0x30;
};

struct UnkActorHandle {
    u8 pad_0x0[0x10];
    UnkActor* field_0x10;
};

// An actor attached to a node of the boss (0x40 bytes).
struct UnkAttached_l4d2258 {
    u8 pad_0x0[0x8];
    UnkNodeKey* field_0x8;
    u8 pad_0x10[0x20];
    UnkActorHandle* field_0x30;
    u8 pad_0x38[0x8];

    UnkActor* Actor() const { return field_0x30 ? field_0x30->field_0x10 : nullptr; }
};

struct UnkCooldownXBoss_l4d2258 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkActor* field_0x30;
    u8 pad_0x38[0x14968];
    UnkBossTunables* field_0x149a0;
    u8 pad_0x149a8[0x800];
    void* field_0x151a8;  // the current state
    u8 pad_0x151b0[0x180];
    u8 field_0x15330[0x70];
    u8 field_0x153a0[0x2b0];
    f32 field_0x15650;
    u8 pad_0x15654[0x4];
    UnkAttached_l4d2258* field_0x15658;
    u8 pad_0x15660[0x8];
    u32 field_0x15668;
    u8 pad_0x1566c[0x14];
    u32 field_0x15680;  // phase
    u8 pad_0x15684[0x198];
    f32 field_0x1581c;  // timer

    void vf_0x208(s32 state, bool flag) {
        reinterpret_cast<void (*)(UnkCooldownXBoss_l4d2258*, s32, bool)>(vtable[0x208 / 8])(this, state, flag);
    }
};
static_assert(__builtin_offsetof(UnkCooldownXBoss_l4d2258, field_0x151a8) == 0x151a8, "layout");
static_assert(__builtin_offsetof(UnkCooldownXBoss_l4d2258, field_0x15650) == 0x15650, "layout");
static_assert(__builtin_offsetof(UnkCooldownXBoss_l4d2258, field_0x15680) == 0x15680, "layout");
static_assert(__builtin_offsetof(UnkCooldownXBoss_l4d2258, field_0x1581c) == 0x1581c, "layout");

static inline bool FindNode(UnkEntity* entity, u64 key, Matrix44* out) {
    return fn_71011735e8(entity, &key, out, 0);
}

static inline bool AnyLockOnMissile() {
    UnkProjectileList* list = reinterpret_cast<UnkProjectileList*>(fn_7100aba0a8());
    UnkProjectileRef** end = list->data + list->count;
    for (UnkProjectileRef** it = list->data; it != end; ++it) {
        UnkProjectileRef* ref = *it;
        if (!ref)
            continue;
        ++ref->ref_count;
        UnkReflObject_l4d2258* object = ref->field_0x10;
        UnkReflObject_l4d2258* missile =
            object && fn_710009d50c(object->vf_0x0(), fn_7100ab5d80()) ? object : nullptr;
        if (--ref->ref_count == 0)
            ref->Delete();
        if (missile)
            return true;
    }
    return false;
}

void fn_71004d2258(UnkCooldownXBoss_l4d2258* self, f32 dt) {
    u32 attached = 0;
    UnkAttached_l4d2258* end = self->field_0x15658 + self->field_0x15668;
    for (UnkAttached_l4d2258* e = self->field_0x15658; e != end; ++e) {
        if (!e->Actor())
            continue;
        ++attached;
        UnkEntity* shapes = static_cast<UnkEntity*>(self->field_0x30->field_0x228);
        if (!shapes)
            continue;
        Matrix44 m = {};
        m.m[15] = 1.0f;
        m.m[10] = 1.0f;
        m.m[5] = 1.0f;
        m.m[0] = 1.0f;
        if (FindNode(shapes, e->field_0x8->field_0x30, &m)) {
            UnkActor* actor = e->Actor();
            Vector3 pos(m.m[3], m.m[7], m.m[11]);
            actor->vf_0xd0(&pos, true);
        }
    }

    if (self->field_0x15680 > 3) {
        self->field_0x1581c += dt;
        fn_71004d3f44(reinterpret_cast<UnkCooldownXBossTimeline_b60a2*>(self));
    }

    f32 timer = self->field_0x1581c;
    f32 limit = self->field_0x149a0->field_0xc70;
    if (attached != 0 && (self->field_0x15650 += dt) >= g_tunable_char_class_cooldown_x_boss_ai_component.duration) {
        if (self->field_0x151a8 == self->field_0x153a0 || self->field_0x151a8 == self->field_0x15330)
            return;
        if (AnyLockOnMissile())
            return;
    } else if (!(timer >= limit)) {
        return;
    }
    self->vf_0x208(2, true);
}
