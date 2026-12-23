// CEmmyGrabSamusAttack's unit: looks for the place of the grab, the player's own position first and,
// where that is not possible, the E.M.M.I.'s. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CCharacterMovement.h"
#include "game/UnkActor.h"
#include "game/UnkBreakableTarget.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU365.h"
#include "game/UnkVec3Bits.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkNameHolder_50816c;
u32 fn_710050816c(UnkNameHolder_50816c* self);
f32 fn_7100977c88(void*, char* owner);
extern base::global::CStrId g_unk_71726de5b0 __attribute__((visibility("hidden")));

struct UnkGrabSide_l50747c {
    f32 values[6];
};

struct UnkGrabSpotHead_l50747c {
    bool found;         // 0x0
    UnkVec3Bits point;  // 0x4
    f32 field_0x10[9];
    UnkGrabSide_l50747c side_a;  // 0x34
    UnkGrabSide_l50747c side_b;  // 0x4c
    u32 field_0x64;
};

struct UnkGrabSpot_l50747c {
    UnkGrabSpotHead_l50747c head = UnkGrabSpotHead_l50747c();
    f32 field_0x68 = 1.0f;
    f32 field_0x6c[7] = {};
};
static_assert(sizeof(UnkGrabSpot_l50747c) == 0x88, "layout");

void fn_71005084dc(UnkActor* owner, UnkGrabSpot_l50747c* spot, UnkGrabSide_l50747c* first,
                   UnkGrabSide_l50747c* second, f32 speed, f32 other_speed, f32 a, f32 b, f32 c,
                   f32 range, bool flag, void* extra);

struct UnkGrabOwner_l50747c {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
};

struct UnkMovement_l50747c {
    void** vtable;

    char* GetBody() { return reinterpret_cast<char* (*)(UnkMovement_l50747c*)>(vtable[0x2a8 / 8])(this); }
};

struct UnkAI_l50747c {
    void** vtable;

    const base::reflection::CType* GetClass() {
        return reinterpret_cast<const base::reflection::CType* (*)(UnkAI_l50747c*)>(vtable[0])(this);
    }
};

struct UnkShapeTest_l50747c {
    void** vtable;

    bool Contains(const CVector2D* point) {
        return reinterpret_cast<bool (*)(UnkShapeTest_l50747c*, const CVector2D*)>(vtable[0x50 / 8])(this, point);
    }
};

struct UnkTrackerShape_l50747c {
    u8 pad_0x0[0x30];
    UnkShapeTest_l50747c* shape;  // 0x30
};

struct UnkSpotActor_l50747c {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x1b4 - 0x68];
    bool usable;  // 0x1b4
};

struct UnkGrabSpotEntry_l50747c {
    u8 pad_0x0[0x8];
    u8 spot_ref[0x40];  // 0x8: the actor at the spot
    u8 area_ref[0x8];   // 0x48: the area that leads to it
};

struct UnkGrabSpotList_l50747c {
    UnkGrabSpotEntry_l50747c** data;
    u32 count;

    UnkGrabSpotEntry_l50747c** begin() const { return data; }
    UnkGrabSpotEntry_l50747c** end() const { return data + count; }
};

struct UnkEmmyAIState_l50747c {
    u8 pad_0x0[0x2a610];
    UnkGrabSpotList_l50747c spots;  // 0x2a610
};

static inline UnkBreakableTarget* Target(u8* ref) {
    return *fn_71002a76a4(reinterpret_cast<UnkBreakablePart*>(ref));
}

static inline bool HasActor(u8* ref) {
    UnkBreakableTarget* target = Target(ref);
    return target && target->field_0x10;
}

static inline CVector3D Pos(const UnkActor* actor) {
    return CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

// Moves `spot` to the first spot whose area holds the owner; false when one was found, else `allow`.
static inline bool TakeListedSpot(UnkGrabOwner_l50747c* self, UnkEmmyAIState_l50747c* state, UnkGrabSpot_l50747c& spot,
                                  s32 allow) {
    for (UnkGrabSpotEntry_l50747c*& entry : state->spots) {
        if (!HasActor(entry->area_ref) || !HasActor(entry->spot_ref) ||
            !static_cast<UnkSpotActor_l50747c*>(Target(entry->area_ref)->field_0x10)->usable)
            continue;
        UnkBreakableTarget* target = Target(entry->area_ref);
        auto* tracker = reinterpret_cast<UnkTrackerShape_l50747c*>(fn_710028aca8(target ? target->field_0x10 : nullptr));
        if (!tracker)
            continue;
        UnkShapeTest_l50747c* shape = tracker->shape;
        if (!shape)
            continue;
        const CVector3D position = Pos(self->owner);
        CVector2D flat;
        fn_710007b430(&flat, &position);
        if (shape->Contains(&flat)) {
            auto* actor = static_cast<UnkSpotActor_l50747c*>(Target(entry->spot_ref)->field_0x10);
            allow = 0;
            spot.head.point = UnkVec3Bits::CopyBits(actor->x, actor->y, actor->z);
            break;
        }
    }
    return allow != 0;
}

UnkGrabSpot_l50747c fn_710050747c(UnkGrabOwner_l50747c* self, f32 a, f32 b, f32 c, bool allow) {
    UnkActor* player = fn_7100d7c990(self->owner);
    void* player_movement = player->field_0x200;
    UnkMovement_l50747c* movement = static_cast<UnkMovement_l50747c*>(self->owner->field_0x218);
    UnkAI_l50747c* ai = static_cast<UnkAI_l50747c*>(self->owner->field_0x240);
    UnkEmmyAIState_l50747c* state =
        reinterpret_cast<UnkEmmyAIState_l50747c*>(ai && fn_710009d50c(ai->GetClass(), fn_710053b934()) ? ai : nullptr);
    fn_7100977bec(static_cast<UnkFlagged*>(player_movement));
    fn_7100977c88(movement, reinterpret_cast<char*>(fn_71008640a4(self->owner->field_0x2a0, &g_unk_71726de5b0)));

    UnkGrabSpot_l50747c spot;
    u32 kind = fn_710050816c(reinterpret_cast<UnkNameHolder_50816c*>(
        static_cast<char*>(fn_7101177d2c(static_cast<UnkAnimationComponent*>(self->owner->field_0x220),
                                         0xf4061ff25a2163d6)) +
        0x40));
    UnkMovement_l50747c* current = reinterpret_cast<UnkMovement_l50747c*>(
        reinterpret_cast<UnkActor*>(fn_7100defcd4(g_unk_7101d47310))->field_0x200);
    f32 player_speed = fn_7100977c88(current, current->GetBody());
    f32 speed = fn_7100977c88(movement, movement->GetBody());

    if (kind != 10) {
        {
            const UnkVec3Bits at = fn_7100979a60(static_cast<UnkPlace*>(player_movement));
            spot.head.point.x = at.x;
            spot.head.point.y = at.y;
            spot.head.point.z = at.z;
        }
        if (state)
            allow = TakeListedSpot(self, state, spot, allow);
        fn_71005084dc(self->owner, &spot, &spot.head.side_a, &spot.head.side_b, player_speed, speed, a, b, c,
                      3000.0f, allow, nullptr);
        if (spot.head.found)
            return spot;
    }

    UnkActor* owner = self->owner;
    spot.head.point = UnkVec3Bits(owner->field_0x44, owner->field_0x54, owner->field_0x64);
    fn_71005084dc(self->owner, &spot, &spot.head.side_b, &spot.head.side_a, speed, player_speed, a + c, b - c, -c,
                  3000.0f, false, nullptr);
    return spot;
}
