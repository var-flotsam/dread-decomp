// CAreaFXComponent unit (tools/tu_map.py unit 1263): loads the effect actor the definition names, keeps a
// weak handle to it, scales its model to the rectangle and places it at the rectangle's centre, then starts
// its timeline.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkBox2D.h"
#include "game/UnkPowerUpLifeType_b52.h"
#include "game/UnkTU127.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU344.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::math::Vector3;

extern const u64 g_unk_710164abd8;

// Counters raised through accesses that may alias anything: the original reloads the pointers it
// reached them through.
typedef u32 __attribute__((may_alias)) UnkAliasU32_l7ff358;

struct UnkAreaFXName_l7ff358 {
    u8 unk_0x0[0x10];
    char text[0x34];
    u32 field_0x44;
};

struct UnkAreaFXRect_l7ff358;  // a UnkBox2D

// The model's size before scaling.
struct UnkAreaFXModelSize_l7ff358 {
    u8 pad_0x0[0x388];
    Vector3 size;  // 0x388
};

struct UnkAreaFXModel_l7ff358 {
    u8 pad_0x0[0x30];
    UnkAreaFXModelSize_l7ff358* size;  // 0x30
    u8 pad_0x38[0x18];
    UnkModel* scale_target;  // 0x50
};

struct alignas(8) UnkAreaFXFlags_l7ff358 {
    u32 bits;

    UnkAreaFXFlags_l7ff358() : bits(0) {}
    void Add(u32 flag) { bits |= flag; }
};

struct UnkAreaFXActor_l7ff358 {
    void** vtable;
    u8 pad_0x8[0x30];
    Transform xform;  // 0x38
    u8 pad_0x94[0x228 - 0x94];
    UnkAreaFXModel_l7ff358* model;  // 0x228
    u8 pad_0x230[0x180];
    bool transform_set;  // 0x3b0

    void SendTransform(const UnkAreaFXFlags_l7ff358& flags) {
        reinterpret_cast<void (*)(UnkAreaFXActor_l7ff358*, Transform*, const UnkAreaFXFlags_l7ff358&)>(
            vtable[0x118 / 8])(this, &xform, flags);
        transform_set = true;
    }
};
static_assert(__builtin_offsetof(UnkAreaFXActor_l7ff358, transform_set) == 0x3b0, "UnkAreaFXActor layout");

struct UnkAreaFXDef_l7ff358 {
    u8 pad_0x0[0x100];
    f32 depth;  // 0x100
    u8 pad_0x104[0x4];
    CStrId actor;  // 0x108
};

struct UnkAreaFXSelf_l7ff358 {
    u8 pad_0x0[0x3b0];
    WeakHandle* effect;  // 0x3b0
    Vector3 center;      // 0x3b8
    u8 pad_0x3c4[0x34];
    UnkAreaFXDef_l7ff358* def;  // 0x3f8
};
static_assert(__builtin_offsetof(UnkAreaFXSelf_l7ff358, def) == 0x3f8, "UnkAreaFXSelf layout");

static inline UnkAreaFXActor_l7ff358* ActorOf(WeakHandle* handle) {
    return reinterpret_cast<UnkAreaFXActor_l7ff358*>(handle->target);
}

void fn_71007ff358(UnkAreaFXSelf_l7ff358* self, const UnkAreaFXRect_l7ff358* area) {
    auto* rect = reinterpret_cast<const UnkBox2D*>(area);
    UnkAreaFXDef_l7ff358* def = self->def;
    UnkActorDefFactory* factory = g_unk_71726a0220;
    u32 type = g_unk_7172a0ba48;
    ++*reinterpret_cast<UnkAliasU32_l7ff358*>(&reinterpret_cast<UnkAreaFXName_l7ff358*>(def->actor.data)->field_0x44);
    UnkPowerUpLifeEntry_b52* entry =
        fn_710119438c(factory, reinterpret_cast<UnkAreaFXName_l7ff358*>(def->actor.data)->text, &def->actor,
                      UnkPowerUpLifeType_b52{type}, nullptr);
    WeakHandle* handle = nullptr;
    if (entry) {
        base::reflection::ReflectedObject* object = reinterpret_cast<base::reflection::ReflectedObject*>(entry);
        if (fn_710009d50c(object->refl_GetDynamicClass(), fn_7100d70c20()))
            handle = fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(entry));
    }
    AssignRef(&self->effect, handle);
    if (!handle || !handle->target)
        return;

    UnkAreaFXFlags_l7ff358 flags;
    UnkAreaFXModel_l7ff358* model = ActorOf(handle)->model;
    const Vector3 size = model->size->size;
    const f32 x1 = rect->x1;
    const f32 y1 = rect->y1;
    const Vector3 scale((x1 - rect->x0) / size.x, (y1 - rect->y0) / size.y, self->def->depth / size.z);
    fn_71001435f0(model->scale_target, &scale);

    self->center = Vector3((rect->x0 + rect->x1) * 0.5f, (rect->y0 + rect->y1) * 0.5f, 0.0f);
    UnkAreaFXActor_l7ff358* actor = ActorOf(self->effect);
    actor->xform.SetTranslation(self->center);
    flags.Add(1);
    actor->SendTransform(flags);

    WeakHandle* effect = self->effect;
    fn_7100d7c828(reinterpret_cast<UnkActor*>(effect ? effect->target : nullptr), &g_unk_710164abd8, false);
}
