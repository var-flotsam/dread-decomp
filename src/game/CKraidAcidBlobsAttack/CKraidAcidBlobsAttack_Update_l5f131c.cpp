// CKraidAcidBlobsAttack's unit (tools/tu_map.py unit 911): the attack's update. While active it advances its
// timers and, when the pattern's next entry is due, spawns an acid blob (big or small) and launches it on the
// arc that lands at the entry's distance; once the attack has run its length it plays the closing action on
// Kraid's animation.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CKraidAttack.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU344.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPoolEntry;
using base::math::CVector2D;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkAcidBlobsPattern_b45a2;

// One entry of the launch pattern: how far out the blob lands (negative: at the target), whether it is a big
// one, and when it is due.
struct UnkAcidBlobsEntry_l5f131c {
    u8 pad_0x0[0x8];
    s32 distance;  // 0x8
    bool big;      // 0xc
    u8 pad_0xd[0x3];
    f32 time;  // 0x10
};

struct UnkAcidBlobsAction_l5f131c {
    u8 pad_0x0[0x30];
    u64 hash;  // 0x30
};

struct UnkAcidBlobsDef_l5f131c {
    u8 pad_0x0[0xf0];
    UnkAcidBlobsAction_l5f131c* end_action;  // 0xf0
    f32 duration;                            // 0xf8
    f32 small_gravity;                       // 0xfc
    f32 big_gravity;                         // 0x100
    f32 near_angle;                          // 0x104
    f32 far_angle;                           // 0x108
};

struct UnkAcidBlobsAttack_l5f131c {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x20];
    UnkAcidBlobsDef_l5f131c* def;  // 0x30
    bool active;                   // 0x38
    u8 pad_0x39[0x3];
    f32 timer;   // 0x3c
    f32 total;   // 0x40
    u32 row;     // 0x44
    u32 column;  // 0x48
};

struct UnkKraidAI_l5f131c {
    u8 pad_0x0[0x14ce4];
    f32 floor;  // 0x14ce4: the y the blobs land at
    f32 edge;   // 0x14ce8: the x the pattern's distances are counted from
};

struct UnkAcidBlobMovement_l5f131c {
    void** vtable;
    u8 pad_0x8[0x8];
    ReflectedObject* charclass;  // 0x10
    u8 pad_0x18[0x28];
    Vector3 direction;  // 0x40
    u8 pad_0x4c[0x30];
    f32 speed;  // 0x7c
    u8 pad_0x80[0x88];
    f32 gravity;  // 0x108
    u8 pad_0x10c[0x464];
    bool field_0x570;
    u8 pad_0x571[0x77];
    s32 distance;  // 0x5e8

    void vf_0x290(UnkActor* owner) {
        reinterpret_cast<void (*)(UnkAcidBlobMovement_l5f131c*, UnkActor*)>(vtable[0x290 / 8])(this, owner);
    }
    void vf_0x2c0() { reinterpret_cast<void (*)(UnkAcidBlobMovement_l5f131c*)>(vtable[0x2c0 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkAcidBlobMovement_l5f131c, distance) == 0x5e8, "layout");

// The type an actor is made as, copied by its own constructor, so it travels in memory.
struct UnkBlobType_l5f131c {
    u32 id;
    UnkBlobType_l5f131c(u32 v) : id(v) {}
    UnkBlobType_l5f131c(const UnkBlobType_l5f131c& o) : id(o.id) {}
};

u64 CCharClassKraidAcidBlobsAttack_GetLaunchPattern(UnkAcidBlobsPattern_b45a2* self, u32 row, u32 column);
UnkAcidBlobMovement_l5f131c* fn_71005f190c(UnkActor* actor);  // the blob's movement component
void fn_7100604cb8(UnkAcidBlobMovement_l5f131c* movement);

extern u64 g_unk_710164a130;                                               // the model point the blobs leave from
extern __attribute__((visibility("hidden"))) const Vector3 g_unk_710164a138;  // a big blob's turn
extern __attribute__((visibility("hidden"))) CStrId g_unk_71726f2788;         // the small blob's actor
extern __attribute__((visibility("hidden"))) CStrId g_unk_71726f2790;         // the big blob's actor

// The pattern's entry at (row, column), or null past its end.
static inline UnkAcidBlobsEntry_l5f131c* EntryAt(UnkAcidBlobsDef_l5f131c* def, u32 row, u32 column) {
    return reinterpret_cast<UnkAcidBlobsEntry_l5f131c*>(
        CCharClassKraidAcidBlobsAttack_GetLaunchPattern(reinterpret_cast<UnkAcidBlobsPattern_b45a2*>(def), row, column));
}

static inline const char* Text(const CStrId& id) {
    StringPoolEntry* name = id.data;
    ++name->reads;
    return reinterpret_cast<const char*>(&name->String());
}

static inline UnkActor* SpawnActor(UnkActorDefFactory* factory, const char* path, CStrId* id,
                                   UnkBlobType_l5f131c type) {
    return reinterpret_cast<UnkActor*>(
        fn_710119438c(factory, path, id, reinterpret_cast<const UnkPowerUpLifeType_b52&>(type), nullptr));
}

static inline void SetAngles(UnkActor* actor, const Vector3* angles, bool flag) {
    reinterpret_cast<void (*)(UnkActor*, const Vector3*, bool)>(actor->vtable[0xd8 / 8])(actor, angles, flag);
}

// The value `t` of the way down from `high` to `low`.
static inline f32 Between(f32 high, f32 low, f32 t) {
    return high - t * (high - low);
}

static inline f32 Radians(f32 degrees) {
    return degrees * 3.141592653589793 / 180.0;
}

static inline bool IsKraidBlob(ReflectedObject* charclass) {
    return charclass && fn_710009d50c(charclass->refl_GetDynamicClass(), fn_71006023c0());
}

// CLEANUP(steering): barrier: keeps the branch around a big blob's extra gravity
void fn_71005f131c(UnkAcidBlobsAttack_l5f131c* self, f32 dt) {
    fn_71005f201c(reinterpret_cast<UnkKraidAttack*>(self), dt);
    if (ReflectedObject* ai = static_cast<ReflectedObject*>(self->owner->field_0x240)) {
        UnkKraidAI_l5f131c* kraid = fn_710009d50c(ai->refl_GetDynamicClass(), fn_71005fac74())
                                        ? reinterpret_cast<UnkKraidAI_l5f131c*>(ai)
                                        : nullptr;
        if (kraid && self->active) {
            self->total += dt;
            if (self->timer >= 0.0f)
                self->timer += dt;

            UnkAcidBlobsEntry_l5f131c* entry = EntryAt(self->def, self->row, self->column);
            if (!entry) {
                self->column = 0;
                entry = EntryAt(self->def, self->row, 0);
            }
            if (entry && !(self->timer >= 0.0f && self->timer < entry->time)) {
                UnkActor* blob;
                f32 gravity;
                if (entry->big) {
                    blob = SpawnActor(g_unk_71726a0220, Text(g_unk_71726f2790), &g_unk_71726f2790, g_unk_7172a0ba48);
                    gravity = self->def->big_gravity;
                } else {
                    blob = SpawnActor(g_unk_71726a0220, Text(g_unk_71726f2788), &g_unk_71726f2788, g_unk_7172a0ba48);
                    gravity = self->def->small_gravity;
                }
                UnkAcidBlobMovement_l5f131c* movement = blob ? fn_71005f190c(blob) : nullptr;
                if (movement && IsKraidBlob(movement->charclass)) {
                    // Where the blob leaves from: the model's point when it has one, else the owner's position.
                    UnkActor* owner = self->owner;
                    Vector3 position(owner->field_0x44, owner->field_0x54, owner->field_0x64);
                    base::math::Matrix44 node = {};
                    node.m[15] = 1.0f;
                    node.m[10] = 1.0f;
                    node.m[5] = 1.0f;
                    node.m[0] = 1.0f;
                    if (fn_71011735e8(static_cast<UnkEntity*>(owner->field_0x228), &g_unk_710164a130, &node, 0))
                        position = Vector3(node.m[3], node.m[7], node.m[11]);

                    // Where it lands: a step of 100 per pattern distance, or at the target.
                    const f32 land_y = kraid->floor;
                    const f32 edge = kraid->edge;
                    f32 land_x;
                    s32 steps;
                    if (entry->distance >= 0) {
                        steps = entry->distance;
                        land_x = edge + steps * -100.0f - 50.0f;
                    } else {
                        land_x = fn_7100d7c990(self->owner)->field_0x44 - 50.0f;
                        steps = static_cast<s32>(fabsf(edge - land_x) / 100.0f);
                    }
                    const f32 angle =
                        Radians(Between(self->def->near_angle, self->def->far_angle, steps / 13.0f));
                    if (entry->big) {
                        gravity += gravity * (1.0f - steps / 13.0f) * 0.7f;
#if defined(__aarch64__)
                        // Keeps the branch: without it the compiler turns the sum into a conditional select.
                        asm volatile("" : "+w"(gravity));
#endif
                    }

                    // The speed of a parabola that leaves at `angle` under `gravity` and passes through the
                    // landing point.
                    f32 speed;
                    {
                        CVector2D from;
                        fn_710007b430(&from, reinterpret_cast<const base::math::CVector3D*>(&position));
                        const f32 dx = fabsf(land_x - from.x);
                        f32 dy = land_y - from.y;
                        const f32 fall = dx * (gravity * dx);
                        dy -= dx * tanf(angle);
                        const f32 c = cosf(angle);
                        speed = sqrtf(fabsf(fall / (c * (c * (dy * -2.0f)))));
                    }

                    Vector3 direction = RotateVec3AboutZ(Vector3(1.0f, 0.0f, 0.0f), angle);
                    if (fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38)).m[2] <
                        0.0f)
                        direction.x = -direction.x;
                    const f32 length =
                        sqrtf(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);
                    const f32 inverse = 1.0f / (length + 0.0001f);
                    direction.x = direction.x * inverse;
                    direction.y = inverse * direction.y;
                    direction.z = inverse * direction.z;

                    blob->vf_0xd0(&position, true);
                    {
                        // fn_710007a7f0 reads the direction in place (UnkTU54.h declares it by value).
                        const Vector3 angles =
                            reinterpret_cast<Vector3 (*)(const Vector3&)>(fn_710007a7f0)(direction);
                        SetAngles(blob, &angles, true);
                    }
                    movement->field_0x570 = false;
                    if (entry->big) {
                        SetAngles(blob, &g_unk_710164a138, true);
                        fn_7100604cb8(movement);
                    }
                    movement->distance = entry->distance;
                    movement->speed = speed;
                    movement->gravity = gravity;
                    movement->direction = direction;
                    movement->vf_0x290(self->owner);
                    movement->vf_0x2c0();
                    self->timer = 0.0f;
                    ++self->column;
                }
            }
        }
    }
    if (self->total >= self->def->duration) {
        UnkSendAction(self->owner->field_0x220, self->def->end_action->hash, 0xf4061ff25a2163d6, 0,
                      base::global::timeline::AllLayers().bits);
        self->active = false;
        self->total = 0.0f;
    }
}
