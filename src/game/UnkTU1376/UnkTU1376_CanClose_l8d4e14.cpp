// UnkTU1376 (CDoorLifeComponent's unit): whether the door may close, that is, nobody stands in or near it and
// its collision shape touches nothing.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/UnkActor.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkDoorLifeTunable.h"
#include "game/UnkGameManager.h"
#include "game/UnkRecord.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU39.h"
#include "game/UnkTU811.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkDoorConfig_l8d4e14 {
    u8 pad_0x0[0x124];
    f32 min_half_size;   // 0x124
    bool ignore_radius;  // 0x128
};

struct UnkDoorOwner_l8d4e14 {
    u8 pad_0x0[0x2a0];
    UnkCollisionContainer* collision;  // 0x2a0
};

struct UnkDoor_l8d4e14 {
    u8 pad_0x0[0x30];
    UnkDoorOwner_l8d4e14* owner;  // 0x30
    u8 pad_0x38[0x644 - 0x38];
    s32 field_0x644;
    s32 field_0x648;
    u8 pad_0x64c[0x698 - 0x64c];
    CVector3D position;  // 0x698
    f32 width;           // 0x6a4
    f32 height;          // 0x6a8
    u8 pad_0x6ac[0x9f8 - 0x6ac];
    UnkDoorConfig_l8d4e14* config;  // 0x9f8
    u8 pad_0xa00[0xaf8 - 0xa00];
    u8 timer[0x8];  // 0xaf8

    // Whether exactly one of the two is set.
    bool OneFlagSet() const {
        return (field_0x644 != 0 && field_0x648 == 0) || (field_0x644 == 0 && field_0x648 != 0);
    }
};
static_assert(__builtin_offsetof(UnkDoor_l8d4e14, timer) == 0xaf8, "layout");

struct UnkDoorLife_l8da2e4;
struct UnkDoorActor_l8da2e4;

static inline bool MayCloseFor(UnkDoor_l8d4e14* self, UnkActor* actor) {
    return fn_71008da2e4(reinterpret_cast<UnkDoorLife_l8da2e4*>(self), reinterpret_cast<UnkDoorActor_l8da2e4*>(actor));
}

struct UnkListedLink_l8d4e14 {
    u8 pad_0x0[0x30];
    UnkActor* actor;  // 0x30
};

struct UnkListedItem {
    u8 pad_0x0[0x10];
    base::reflection::ReflectedObject* field_0x10;
};

// The actor of a listed item.
static inline UnkActor* ActorOf_l8d4e14(const UnkListedItem* item) {
    return reinterpret_cast<UnkListedLink_l8d4e14*>(item->field_0x10)->actor;
}

// The query's hit list; its destructor is also out of line as fn_71008da4f0.
struct __attribute__((packed, aligned(8))) UnkDoorHits_l8d4e14 {
    void** vtable;
    u32 count;
    UnkRecord hits[1];

    UnkDoorHits_l8d4e14() {
        vtable = g_unk_7101a7eae0 + 2;
        count = 0;
    }
    ~UnkDoorHits_l8d4e14() {
        vtable = g_unk_7101a7eae0 + 2;
        for (u64 i = 0; i < count; i++) {
            Release(hits[i].field_0x8);
            Release(hits[i].field_0x0);
        }
        count = 0;
    }
    static void Release(UnkRefObject* p) {
        if (p && --p->ref_count == 0)
            p->vf_0x10();
    }
};

// Whether the shape touches anything of the given kinds; `hits` takes what it touches.
static inline bool Touches(UnkTree* tree, u32 mask, UnkCollisionObject* object, UnkDoorHits_l8d4e14&& hits) {
    return fn_7100d5bfbc(tree, mask, reinterpret_cast<UnkBvhCollider*>(object), &hits, 0);
}

static inline CVector3D Position(const UnkActor* actor) {
    CVector3D position = {actor->field_0x44, actor->field_0x54, actor->field_0x64};
    return position;
}

static inline f32 Square(f32 v) { return v * v; }

inline f32 DistanceSq_l8d4e14(const UnkActor* actor, const CVector3D& p) {
    const CVector3D position = Position(actor);
    return Square(position.x - p.x) + Square(position.y - p.y) + Square(position.z - p.z);
}

static inline f32 Max(f32 a, f32 b) {
    return a < b ? b : a;
}

bool fn_71008d4e14(UnkDoorLife_b44a2* door) {
    UnkDoor_l8d4e14* self = reinterpret_cast<UnkDoor_l8d4e14*>(door);
    CVector2D center;
    CVector2D at;
    UnkActor* player = reinterpret_cast<UnkActor*>(fn_7100dec788(g_unk_7101d47310));
    if (player) {
        fn_710007b430(&center, &self->position);
        {
            const CVector3D position = Position(player);
            fn_710007b430(&at, &position);
        }
        f32 dx = fabsf(center.x - at.x);
        f32 dy = fabsf(center.y - at.y);
        f32 half_w = self->width * 0.5f;
        f32 half_h = self->height * 0.5f;
        f32 min = self->config->min_half_size;
        half_w = Max(min, half_w);
        half_h = Max(min, half_h);
        if ((dx < half_w) & (dy < half_h))
            return false;
        if (fn_710002fb70(self->timer))
            return false;
        if (!MayCloseFor(self, player))
            return false;
        if (!self->config->ignore_radius && self->OneFlagSet()) {
            f32 radius = g_tunable_door_life_component.fOneWayDoorCloseDistance;
            if (radius > 0.0f) {
                f32 radius_sq = radius * radius;
                if (DistanceSq_l8d4e14(player, self->position) <= radius_sq)
                    return false;
                base::global::CRntVector<UnkListedItem*>* list = fn_7100552d7c();
                for (UnkListedItem **it = list->data, **end = list->data + list->count; it != end; ++it) {
                    if (*it && (*it)->field_0x10 &&
                        DistanceSq_l8d4e14(ActorOf_l8d4e14(*it), self->position) <= radius_sq)
                        return false;
                }
            }
        }
    }

    base::global::CRntVector<UnkListedItem*>* list = fn_7100552d7c();
    for (UnkListedItem **it = list->data, **end = list->data + list->count; it != end; ++it) {
        if (*it && (*it)->field_0x10 && !MayCloseFor(self, ActorOf_l8d4e14(*it)))
            return false;
    }

    if (UnkCollisionContainer* collision = self->owner->collision) {
        if (UnkCollisionObject* object = fn_71008640a4(collision, &g_unk_7172731720)) {
            UnkTree* tree = reinterpret_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
            if (Touches(tree, 0x10000000, object, UnkDoorHits_l8d4e14()))
                return false;
            if (Touches(tree, 0x2000, object, UnkDoorHits_l8d4e14()))
                return false;
        }
    }
    return true;
}
