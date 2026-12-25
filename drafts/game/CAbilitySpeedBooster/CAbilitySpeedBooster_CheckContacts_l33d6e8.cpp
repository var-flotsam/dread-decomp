// CAbilitySpeedBooster's unit: checks the contacts the owner has this frame against the boost. In mode 1 a
// contact along the boost's axis that holds no smart object is handed to fn_710033c350. In modes 2 and 3 the
// first contact that faces the boost ends it, unless the owner is still allowed to drop. Tile groups that
// answer the contact's query and frozen collisions are skipped.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilitySpeedBooster.h"
#include "game/CAnimationComponent.h"
#include "game/CBreakableTileGroup.h"
#include "game/CCharacterMovement.h"
#include "game/CFrozenComponent.h"
#include "game/CMovementComponent.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::Vector3;
using base::reflection::CClass;
using base::reflection::ReflectedObject;

struct UnkLinked_l0dcab0;
struct UnkMoverGround_l33d6e8;
struct UnkPlatformSm_b61;
UnkFrostbiteComponent* fn_710032bc90(UnkLinked_l0dcab0* linked);
bool fn_71009ecd58(UnkMoverGround_l33d6e8* mover);
UnkPlatformSm_b61* fn_710033dc00(void* object);
extern const UnkMovementVec_71010d08d4 g_unk_7101649038 __attribute__((visibility("hidden")));

// A collision object a contact refers to: its link at +0x18 and component at +0x30.
struct UnkContactObject_l33d6e8 : ReflectedObject {
    u8 pad_0x8[0x10];
    UnkLinked_l0dcab0* link;  // 0x18
    u8 pad_0x20[0x10];
    void* other;  // 0x30
};

struct UnkContactInner_l33d6e8 {
    u8 pad_0x0[0x10];
    UnkContactObject_l33d6e8* object;  // 0x10
};

struct UnkContactHolder_l33d6e8 {
    u8 pad_0x0[0x10];
    UnkContactInner_l33d6e8* inner;  // 0x10
};

#pragma pack(push, 4)
struct UnkContact_l33d6e8 {
    UnkContactHolder_l33d6e8* holder;  // 0x0
    u8 pad_0x8[0xc];
    u8 query[0xc];  // 0x14
    Vector3 up;      // 0x20
    Vector3 facing;  // 0x2c
    u8 pad_0x38[0x10];
};
#pragma pack(pop)
static_assert(sizeof(UnkContact_l33d6e8) == 0x48, "contact layout");

struct UnkContactList_l33d6e8 {
    u8 pad_0x0[0x58];
    u32 count;  // 0x58
    u8 storage[0x48];  // 0x5c, `count` contacts

    const UnkContact_l33d6e8* begin() const { return reinterpret_cast<const UnkContact_l33d6e8*>(storage); }
    const UnkContact_l33d6e8* end() const { return begin() + count; }
};

struct UnkBoostState_l33d6e8 {
    u8 pad_0x0[0x10];
    s32 mode;  // 0x10
};

struct UnkMoverGround_l33d6e8 {
    u8 pad_0x0[0xf9];
    bool field_0xf9;
    u8 pad_0xfa[0x1e];
    f32 field_0x118;
    u8 pad_0x11c[0x5094];
    bool blocked;  // 0x51b0
};

struct UnkHoldObject_l33d6e8 {
    u8 pad_0x0[0xf9];
    bool field_0xf9;
};

struct UnkBoostActor_l33d6e8 {
    u8 pad_0x0[0x54];
    f32 height;  // 0x54
    u8 pad_0x58[0x198];
    UnkHoldObject_l33d6e8* hold;  // 0x1f0
    u8 pad_0x1f8[0x10];
    UnkMoverGround_l33d6e8* mover;  // 0x208
    u8 pad_0x210[0x10];
    void* animation;  // 0x220
};

struct UnkBoostOwner_l33d6e8 {
    u8 pad_0x0[0x30];
    UnkBoostActor_l33d6e8* actor;  // 0x30
};

struct UnkSpeedBoosterContacts_l33d6e8 {
    u8 pad_0x0[0xc0];
    UnkBoostOwner_l33d6e8* owner;  // 0xc0
    u8 pad_0xc8[0x2d8];
    bool facing_back;  // 0x3a0
    u8 pad_0x3a1[2];
    bool tracking;  // 0x3a3
    f32 start_height;  // 0x3a4
    u8 pad_0x3a8[0x10];
    UnkBoostState_l33d6e8* boost;  // 0x3b8
};
static_assert(__builtin_offsetof(UnkMoverGround_l33d6e8, blocked) == 0x51b0, "layout");
static_assert(__builtin_offsetof(UnkSpeedBoosterContacts_l33d6e8, boost) == 0x3b8, "layout");

struct UnkSpeedBoosterTunable_l33d6e8 {
    u8 pad_0x0[0x3c];
    f32 field_0x3c;
};

template <const CClass* (*GetClass)()>
static inline bool IsA(ReflectedObject* object) {
    return fn_710009d50c(object->refl_GetDynamicClass(), GetClass());
}

static inline f32 Along(const UnkContact_l33d6e8& contact) { return Dot(contact.facing, Vector3(1.0f, 0.0f, 0.0f)); }

static inline f32 Below(const UnkContact_l33d6e8& contact) { return Dot(contact.up, Vector3(0.0f, -1.0f, 0.0f)); }

static inline bool IsNearZero(f32 value) { return value - 0.001f <= 0.0f && value + 0.001f >= 0.0f; }

static inline bool IsNegative(f32 value) {
    bool near_zero = IsNearZero(value);
    return value < 0.0f && !near_zero;
}

static inline bool IsPositive(f32 value) {
    bool near_zero = IsNearZero(value);
    return value > 0.0f && !near_zero;
}

static inline UnkContactObject_l33d6e8* ObjectOf(const UnkContact_l33d6e8& contact) {
    return contact.holder->inner->object;
}

// Whether the object is a collision whose other side has a smart object.
static inline bool HoldsSmartObject(UnkContactObject_l33d6e8* object) {
    return IsA<fn_710085fc44>(object) && object->other && fn_710033dc00(object->other);
}

// Whether the contact is against something that is not nearly level and holds no smart object.
static inline bool IsObstacle(const UnkContact_l33d6e8& contact) {
    if (Below(contact) < 0.99f && contact.holder && contact.holder->inner) {
        if (UnkContactObject_l33d6e8* object = ObjectOf(contact))
            return !HoldsSmartObject(object);
    }
    return false;
}

static inline bool IsPassedThrough(const UnkContact_l33d6e8& contact) {
    UnkContactObject_l33d6e8* tiles = ObjectOf(contact);
    if (tiles && IsA<fn_7100ca0484>(tiles) && !fn_7100ca2048(tiles, const_cast<u8*>(contact.query), 1))
        return true;
    UnkContactObject_l33d6e8* object = ObjectOf(contact);
    if (object && IsA<fn_710085fc44>(object) && object->link) {
        UnkFrostbiteComponent* frostbite = fn_710032bc90(object->link);
        if (frostbite && fn_71007f9f20(frostbite) && !fn_71007f9fd0(frostbite))
            return true;
    }
    return false;
}

static inline const UnkSpeedBoosterTunable_l33d6e8& Tunable() {
    return reinterpret_cast<const UnkSpeedBoosterTunable_l33d6e8&>(g_tunable_ability_speed_booster);
}

void fn_710033d6e8(UnkSpeedBoosterContacts_l33d6e8* self, UnkContactList_l33d6e8* list) {
    s32 mode = self->boost ? self->boost->mode : 4;
    if (mode == 1) {
        for (const UnkContact_l33d6e8 *it = list->begin(), *end = list->end(); it != end; ++it) {
            f32 along = Along(*it);
            if ((along < -0.9f || along > 0.9f) && IsObstacle(*it))
                fn_710033c350(reinterpret_cast<UnkSpeedBoosterAbility_ovb0088*>(self));
        }
        return;
    }

    UnkBoostActor_l33d6e8* actor = self->owner->actor;
    UnkMoverGround_l33d6e8* mover = actor->mover;
    if (mover && mover->blocked)
        return;

    bool ends = false;
    for (const UnkContact_l33d6e8 *it = list->begin(), *end = list->end(); it != end; ++it) {
        if (IsPassedThrough(*it))
            continue;
        if (mode == 2) {
            f32 along = Along(*it);
            if ((self->facing_back && along < -0.85f) || (!self->facing_back && along > 0.85f)) {
                if (IsObstacle(*it))
                    ends = true;
                break;
            }
            if (mover && fn_71010d1598(reinterpret_cast<UnkGroundPlayer_b52*>(mover)) &&
                IsNearZero(mover->field_0x118)) {
                UnkStruct_7101176ea8* animation = reinterpret_cast<UnkStruct_7101176ea8*>(actor->animation);
                ActionInsertRequest request = fn_71009767f4(reinterpret_cast<UnkTrackMovement_ovb0021*>(mover), true);
                CAnimationComponent_SendActionRequestRecordToTrack(
                    animation, reinterpret_cast<const UnkRequest_7101176ea8*>(&request), 0xf4061ff25a2163d6);
                break;
            }
        }
        if ((mode == 2 && mover && mover->field_0xf9) || mode == 3) {
            f32 along = Along(*it);
            bool hit = self->facing_back ? IsNegative(along) : IsPositive(along);
            if (hit && mover)
                fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(mover), &g_unk_7101649038, true);
            ends |= hit;
            if (hit)
                break;
        }
    }

    if (!ends) {
        self->tracking = false;
        return;
    }
    // While nothing holds the owner, the boost lasts until it has dropped further than the tunable allows.
    if ((actor->hold && !actor->hold->field_0xf9) || Tunable().field_0x3c <= 0.0f) {
        if (mover && fn_71009ecd58(mover))
            return;
    } else if (self->tracking) {
        if (!(actor->height < self->start_height && self->start_height - actor->height > Tunable().field_0x3c))
            return;
    } else {
        self->tracking = true;
        self->start_height = actor->height;
        return;
    }
    fn_710033cd50(reinterpret_cast<UnkUnit435Self*>(self), 1);
}
