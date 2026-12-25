// CFrozenAsFrostbiteComponent's unit: breaks the ice. Replaces the ice objects with the parts' broken ones, each
// turned by how far across the actor it is, keeps every other one, and plays an effect at each of the two marks
// on the actor.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CAIManager/CTunableAIManager.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CCollisionComponent.h"
#include "game/CFXComponent.h"
#include "game/CFrozenAsFrostbiteComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkActor.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkEntityBox.h"
#include "game/UnkFxObjectVtable_ovb0041.h"
#include "game/UnkFxObject_ovb0041.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkModelManager.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU133.h"
#include "game/UnkTU134.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2739.h"
#include "game/UnkTU284.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CStrId;
using base::math::Matrix44;
using base::math::Vector3;

struct UnkSlotOwner_b0025;

extern const u8 g_unk_7172720e28[] __attribute__((visibility("hidden")));  // the effect's path

void fn_71007f7620(UnkSwitchObject** first, UnkSwitchObject** last);

// The bounds of the actor's collision, returned in memory.
struct UnkSonarBounds_la0fbd8 {
    f32 min_x, min_y;
    f32 max_x, max_y;

    UnkSonarBounds_la0fbd8(const UnkSonarBounds_la0fbd8& o)
        : min_x(o.min_x), min_y(o.min_y), max_x(o.max_x), max_y(o.max_y) {}
};

struct UnkFrostbiteName_l7f513c {
    u8 pad_0x0[0x30];
    u64 key;
};

struct UnkFrostbitePart_l7f513c {
    u8 pad_0x0[0x8];
    UnkFrostbiteName_l7f513c* object;  // 0x8: the ice object
    UnkFrostbiteName_l7f513c* node;    // 0x10: the model's node it is placed at
};

struct UnkFrostbiteDef_l7f513c {
    u8 pad_0x0[0xc8];
    UnkFrostbitePart_l7f513c** parts;  // 0xc8
    u32 partCount;                     // 0xd0
};

// The actor's component at +0x1b8 as this function reads it.
struct UnkFrostbiteLayer_l7f513c {
    u8 pad_0x0[0x70];
    u32 kind;  // 0x70
    u8 pad_0x74[0x9c];
    u32 flags;  // 0x110
};

// An ice object as far as its transform.
struct UnkFrostbiteIce_l7f513c {
    u8 pad_0x0[0x40];
    Transform transform;  // 0x40
};

// A mark on the actor: a part that gives a position.
struct UnkFrostbiteMark_l7f513c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual Vector3 GetPosition();  // 0x28
    u8 pad_0x8[0x3];
    u8 field_0xb;
};
static_assert(sizeof(UnkFrostbiteMark_l7f513c) == 0x10, "layout");

struct UnkFrozenAsFrostbite_l7f513c {
    u8 pad_0x0[0x30];
    UnkActor* actor;  // 0x30
    u8 pad_0x38[0x3b0 - 0x38];
    UnkFrostbiteDef_l7f513c* def;  // 0x3b0
    u8 pad_0x3b8[0x3c4 - 0x3b8];
    f32 field_0x3c4;
    u8 pad_0x3c8[0x3e0 - 0x3c8];
    f32 field_0x3e0;
    u8 pad_0x3e4[0x4];
    base::global::CRntVector<UnkSwitchObject*> objects;  // 0x3e8
};
static_assert(__builtin_offsetof(UnkFrozenAsFrostbite_l7f513c, objects) == 0x3e8, "layout");

// The manager, created on first use.
static inline UnkManager_71726af468* Manager() {
    if (!g_unk_71726af468) {
        UnkManager_71726af468* m = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(m);
        g_unk_71726af468 = m;
    }
    return g_unk_71726af468;
}

static inline UnkModelManager* ModelManager() {
    if (!g_unk_71726b0cd8) {
        UnkModelManager* m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return g_unk_71726b0cd8;
}

// Hands every object back to the manager and empties the list.
static inline void ReleaseObjects(UnkFrozenAsFrostbite_l7f513c* self) {
    for (UnkSwitchObject** it = self->objects.data, **end = it + self->objects.count; it != end; ++it) {
        if (UnkSwitchObject* object = *it)
            fn_7100da8f00(reinterpret_cast<UnkSlotOwner_b0025*>(Manager()), object);
    }
    self->objects.count = 0;
}

static inline f32 HalfWidth(UnkActor* actor) {
    UnkEntityBox box = fn_7100d7bc70(reinterpret_cast<const UnkEntityBounds*>(actor));
    return (box.max.x - box.min.x) * 0.5f;
}

static inline f32 Clamp01(f32 v) {
    return !(v <= 0.0f) ? (!(v >= 1.0f) ? v : 1.0f) : 0.0f;
}

static inline f32 Lerp(f32 from, f32 to, f32 t) {
    if (t >= 1.0f)
        return to;
    if (t < 0.0f)
        return from;
    return (1.0f - t) * from + t * to;
}

static inline void SpawnFx(UnkModelManager* manager, const void* path, Vector3 position, Vector3 rotation,
                           Vector3 scale) {
    if (UnkFxObject_ovb0041* fx = fn_71003b7db0(manager, path, false, true)) {
        fx->vtable->set_position(fx, &position);
        fx->vtable->set_rotation(fx, &rotation);
        fx->vtable->set_scale(fx, &scale);
        fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(fx), true);
        fx->vtable->set_loop(fx, true);
        fx->vtable->set_speed(fx, -1.0f);
        fn_71011a9bb4(manager, fx);
    }
}

void fn_71007f513c(UnkFrozenAsFrostbite_l7f513c* self) {
    self->field_0x3c4 = 0.9f;
    self->field_0x3e0 = 0.8f;
    UnkCollisionContainer* container = self->actor->field_0x2a0;
    void* model = self->actor->field_0x228;
    void* control = self->actor->field_0x280;
    if (!container || !model || !control)
        return;

    if (self->objects.count != 0) {
        ReleaseObjects(self);
        UnkActor* actor = self->actor;
        const auto* layer = static_cast<const UnkFrostbiteLayer_l7f513c*>(actor->field_0x1b8);
        const bool large = layer->kind == 2 && (layer->flags & 0x2048000) != 0;

        // Where the actor is and how far it reaches to either side, by its collision where that has a size.
        f32 center = actor->field_0x44;
        f32 half = HalfWidth(actor);
        UnkSonarBounds_la0fbd8 bounds = fn_71008653c0(container, 0x100, 0);
        if (bounds.max_x >= bounds.min_x && bounds.max_y >= bounds.min_y) {
            center = (bounds.max_x + bounds.min_x) * 0.5f;
            half = (bounds.max_x - bounds.min_x) * 0.5f;
        }

        UnkFrostbiteDef_l7f513c* def = self->def;
        for (UnkFrostbitePart_l7f513c **part = def->parts, **end = part + def->partCount; part != end; ++part) {
            Matrix44 m;
            base::math::CopyMatrix(&m, fn_710002614c(reinterpret_cast<const Matrix44*>(self->actor->field_0x38)));
            {
                u64 node = (*part)->node->key;
                fn_71011735e8(static_cast<UnkEntity*>(model), &node, &m, 0);
            }
            u64 key = (*part)->object->key;
            UnkSwitchObject* object = fn_7100daaf3c(Manager(), &key, large);
            if (!object)
                continue;
            self->objects.PushBack(object);
            {
                Vector3 position(m.m[3], m.m[7], m.m[11]);
                fn_7100145f28(object, &position);
            }
            {
                f32 scale = large ? 1.2f : 1.0f;
                Vector3 size(scale, scale, scale);
                fn_7100207be8(reinterpret_cast<UnkXformNode*>(object->field_0x28), &size);
            }
            {
                f32 x = reinterpret_cast<const UnkFrostbiteIce_l7f513c*>(object)->transform.m[0][3];
                f32 across = Clamp01((x - center + half) / (half * 2.0f));
                Vector3 angles(0.0f, Lerp(-3.1415927f, 0.0f, across), 0.0f);
                fn_7100145f3c(object, &angles);
            }
        }

        fn_71007f7620(self->objects.data, self->objects.data + self->objects.count);
        for (u32 i = 0; i < self->objects.count; ++i) {
            UnkSwitchObject* object = fn_71007f4d8c(&self->objects, i);
            if (!object)
                continue;
            if (i & 1)
                fn_7100da8f00(reinterpret_cast<UnkSlotOwner_b0025*>(Manager()), object);
            else
                fn_7100146380(object);
        }
    }

    const CStrId* const names[] = {&g_unk_7172720e40, &g_unk_7172720e48};
    for (const CStrId* name : names) {
        auto* mark = reinterpret_cast<UnkFrostbiteMark_l7f513c*>(
            fn_7101152b90(static_cast<UnkWorld*>(control), name->data->string.key));
        if (!mark || !fn_710114e668(static_cast<UnkObject*>(control), mark->field_0xb))
            continue;
        Vector3 position = mark->GetPosition();
        fn_7101153c6c(self->actor->field_0x280, mark);
        SpawnFx(ModelManager(), g_unk_7172720e28, position, Vector3(0.0f, 0.0f, 0.0f), Vector3(1.0f, 1.0f, 1.0f));
    }
}
