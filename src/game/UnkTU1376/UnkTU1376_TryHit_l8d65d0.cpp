// CDoorLifeComponent's unit (tools/tu_map.py unit 1376; the name is a hint): whether a hit opens the door from one
// side: it must come from the left or the right, its damage must be one the side accepts (charge beam damage only
// with the charge beam), and the player must stand on that side.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CInventoryComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

struct UnkInventory;

struct UnkHitCharClass_l8d65d0 : ReflectedObject {
    u8 pad_0x8[0x98 - 0x8];
    CStrId field_0x98;
};

struct UnkHitEntity_l8d65d0 {
    u8 pad_0x0[0x28];
    ReflectedObject* char_class;  // 0x28
    u8 pad_0x30[0x44 - 0x30];
    f32 x;  // 0x44
    u8 pad_0x48[0x54 - 0x48];
    f32 y;  // 0x54
    u8 pad_0x58[0x64 - 0x58];
    f32 z;  // 0x64
};

struct UnkHitSource_l8d65d0 {
    u8 pad_0x0[0x10];
    UnkHitEntity_l8d65d0* entity;  // 0x10
};

struct UnkDoorHit_l8d65d0 {
    u8 pad_0x0[0x8];
    UnkHitSource_l8d65d0* source;  // 0x8
    u8 pad_0x10[0x84 - 0x10];
    CVector3D direction;  // 0x84
    u8 pad_0x90[0x94 - 0x90];
    u32 known;  // 0x94: what is known of the hit; 0x10 its direction
    u8 pad_0x98[0xb4 - 0x98];
    u32 damage;  // 0xb4: damage kind bits
};

// The hit as the test of its direction reads it: the known bits as a byte.
struct UnkHitDirection_l8d65d0 {
    u8 pad_0x0[0x84];
    CVector3D direction;  // 0x84
    u8 pad_0x90[0x4];
    u8 known;  // 0x94: 0x10 the direction
};

struct UnkDoorLifeState_l8d65d0 {
    u8 pad_0x0[0x10];
    u32 id;
};

struct UnkDoorLife_l8d65d0 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x41c - 0x38];
    bool field_0x41c;
    u8 pad_0x41d[0x430 - 0x41d];
    UnkDoorLifeState_l8d65d0* current;  // 0x430: the state machine's current state
    u8 pad_0x438[0x644 - 0x438];
    u32 left_damage;   // 0x644: the damage kinds that open it from the left
    u32 right_damage;  // 0x648: and from the right
    u8 pad_0x64c[0x698 - 0x64c];
    CVector3D position;  // 0x698
    f32 width;  // 0x6a4
};
static_assert(__builtin_offsetof(UnkDoorLife_l8d65d0, width) == 0x6a4, "layout");

bool fn_71008e22e4(char* p0, char* p1);
struct UnkDoorLife_l8d6a34;
bool fn_71008d6a34(UnkDoorLife_l8d6a34* self);

static inline bool IsNear_l8d65d0(f32 value, f32 target) {
    f32 low = value - 0.001f;
    f32 high = value + 0.001f;
    return low <= target && target <= high;
}

inline CVector3D Position_l8d65d0(const UnkHitEntity_l8d65d0* entity) {
    return CVector3D{entity->x, entity->y, entity->z};
}

inline CVector3D Position_l8d65d0(const UnkActor* actor) {
    return CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

static inline bool IsCharClass_l8d65d0(ReflectedObject* object) {
    return object && fn_710009d50c(object->refl_GetDynamicClass(), fn_71011abbd4());
}

// Whether the hit comes from the side: anything but straight up or down.
static inline bool FromSide_l8d65d0(const UnkHitDirection_l8d65d0* hit) {
    if (!(hit->known & 0x10))
        return true;
    f32 up = Dot(hit->direction, CVector3D{0.0f, 1.0f, 0.0f});
    return !IsNear_l8d65d0(up, 1.0f) && !IsNear_l8d65d0(up, -1.0f);
}

// Whether the player has the charge beam.
static inline bool HasChargeBeam_l8d65d0() {
    UnkInventory* inventory = static_cast<UnkInventory*>(fn_7100df55e4(g_unk_7101d47310));
    CGameBBPropID& qid = ItemQualifiedId(g_unk_717275a518);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(g_unk_717275a518), base::global::CStrId::Empty());
    return fn_71011428bc(inventory, qid);
}

// Whether damage of these kinds can be dealt: the charge beam's kind needs the charge beam.
static inline bool Usable_l8d65d0(u32 damage) {
    if (damage & 0x100)
        return HasChargeBeam_l8d65d0();
    return true;
}

bool fn_71008d65d0(UnkDoorLife_l8d65d0* self, UnkDoorHit_l8d65d0* hit) {
    bool hurt = fn_71008e22e4(reinterpret_cast<char*>(self), reinterpret_cast<char*>(hit));
    if (self->current && self->current->id == 3)
        return false;
    if (fn_71008d6a34(reinterpret_cast<UnkDoorLife_l8d6a34*>(self)) || !self->field_0x41c)
        return false;

    const bool from_side = hurt && FromSide_l8d65d0(reinterpret_cast<const UnkHitDirection_l8d65d0*>(hit));
    const bool special = hit->damage & 0x20;
    // A hit straight up or down only counts with damage of kind 0x20.
    const bool counts = from_side || special;
    if (!counts)
        return false;

    CVector3D from;
    if (hit->known & 0x10)
        from = hit->direction;
    else
        from = self->position - Position_l8d65d0(hit->source->entity);
    if (hit->source && hit->source->entity && IsCharClass_l8d65d0(hit->source->entity->char_class)) {
        ReflectedObject* object = hit->source->entity->char_class;
        auto* char_class = static_cast<UnkHitCharClass_l8d65d0*>(IsCharClass_l8d65d0(object) ? object : nullptr);
        if (char_class->field_0x98 == GameManagerIdTable().field_0x1c68) {
            // Of this class, only where the source stands across the door counts.
            f32 half = self->width * 0.5f;
            f32 source_x = hit->source->entity->x;
            if (source_x > half + self->position.x)
                from = CVector3D{1.0f, 0.0f, 0.0f};
            else if (source_x < self->position.x - half)
                from = CVector3D{-1.0f, 0.0f, 0.0f};
            else
                return false;
        }
    }

    f32 side = Dot(from, CVector3D{1.0f, 0.0f, 0.0f});
    bool left;
    if (side < -0.2f)
        left = true;
    else if (side > 0.2f)
        left = false;
    else
        return false;

    UnkActor* player = reinterpret_cast<UnkActor*>(fn_7100dec788(g_unk_7101d47310));
    const CVector3D to_player = Normalized(Position_l8d65d0(player) - Position_l8d65d0(self->owner));
    const u32 damage = hit->damage;
    if (left) {
        if (!(self->left_damage & damage))
            return false;
        const bool usable = Usable_l8d65d0(damage);
        const bool stands_left = signbit(to_player.x);
        return usable && stands_left;
    }
    if (!(self->right_damage & damage))
        return false;
    const bool usable = Usable_l8d65d0(damage);
    const bool stands_right = !signbit(to_player.x);
    return usable && stands_right;
}
