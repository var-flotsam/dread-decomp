// CSabotoruAIComponent unit: starts the turn through a door. The door linked from the spawn point is turned
// toward the side the owner faces, and when the door's own track is the one named by the manager's id the
// track gets the AI's value; the enemy movement then gets its parameter blocks.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CBossAIComponent.h"
#include "game/CDoorShieldLifeComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU367.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::global::StringPool;
using base::global::StringPoolEntry;
using base::reflection::CClass;

// A copied string id whose destructor does not test for a null id.
struct UnkTrackId_l67a1f8 {
    StringPoolEntry* data;
    UnkTrackId_l67a1f8(const UnkTrackId_l67a1f8& other) : data(other.data) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    ~UnkTrackId_l67a1f8() {
        if (StringPool* pool = g_string_pool) {
            if (data != &pool->empty && --data->ref_count == 0)
                StringPool_Release(pool, data);
        }
    }
};

struct UnkObject_l67a1f8 {
    void** vtable;

    const CClass* GetClass() { return reinterpret_cast<const CClass* (*)(UnkObject_l67a1f8*)>(vtable[0])(this); }
};

template <const CClass* (*Class)()>
static inline bool IsKindOf(UnkObject_l67a1f8* object) {
    return fn_710009d50c(object->GetClass(), Class());
}

struct UnkSpawnPoint_l67a1f8 : UnkObject_l67a1f8 {
    u8 pad_0x8[0x3b0];
    u8 door_link[0x8];  // 0x3b8
};

struct UnkSpawnHolder_l67a1f8 {
    u8 pad_0x0[0x10];
    UnkSpawnPoint_l67a1f8* spawn_point;
};

struct UnkLinkTarget_l67a1f8 {
    u8 pad_0x0[0x10];
    UnkWeakTarget* door;
};

struct UnkMovement_l67a1f8 : UnkObject_l67a1f8 {
    u8 pad_0x8[0xf1];
    bool field_0xf9;

    void SetField_0xf9(bool value) {
        if (field_0xf9 != value) {
            field_0xf9 = value;
            reinterpret_cast<void (*)(UnkMovement_l67a1f8*)>(vtable[0x260 / 8])(this);
        }
    }
};

struct UnkOwner_l67a1f8 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x178];
    UnkMovement_l67a1f8* movement;  // 0x1f0
    u8 pad_0x1f8[0xa0];
    void* field_0x298;
    u8 pad_0x2a0[0xf8];
    UnkSpawnHolder_l67a1f8* spawn_point;  // 0x398
};
static_assert(__builtin_offsetof(UnkOwner_l67a1f8, movement) == 0x1f0, "layout");
static_assert(__builtin_offsetof(UnkOwner_l67a1f8, spawn_point) == 0x398, "layout");

struct UnkDoorOwner_l67a1f8 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;
};

struct UnkDoor_l67a1f8 {
    u8 pad_0x0[0x30];
    UnkDoorOwner_l67a1f8* owner;
};

struct UnkTuning_l67a1f8 {
    u8 pad_0x0[0x604];
    u32 field_0x604;
};

struct UnkSabotoruAI_l67a1f8 {
    u8 pad_0x0[0x30];
    UnkOwner_l67a1f8* owner;  // 0x30
    u8 pad_0x38[0x14738];
    UnkTuning_l67a1f8* tuning;  // 0x14770
};
static_assert(__builtin_offsetof(UnkSabotoruAI_l67a1f8, tuning) == 0x14770, "layout");

struct UnkTrackValue_l67a1f8 {
    u8 pad_0x0[0x164];
    u32 field_0x164;
    u8 field_0x168;
};

struct UnkMovementParams_l67a1f8 {
    void** vtable;
    u8 pad_0x8[4];
    u8 field_0xc;
    u8 pad_0xd[7];
    u8 field_0x14;
    u8 pad_0x15[3];
    base::math::CVector3D field_0x18;
    bool field_0x24;
    u8 pad_0x25[3];
    base::math::CVector3D field_0x28;
    bool field_0x34;
    u8 pad_0x35[3];
    u32 field_0x38;
    u8 field_0x3c;
    u8 field_0x3d;
};

// The door the spawn point's link holds, if any.
static inline UnkWeakTarget* LinkedDoor(UnkSpawnPoint_l67a1f8* spawn_point) {
    UnkLinkTarget_l67a1f8* target = *reinterpret_cast<UnkLinkTarget_l67a1f8**>(
        fn_71003b0c4c(reinterpret_cast<UnkZiplineLink_b49*>(spawn_point->door_link)));
    return target ? target->door : nullptr;
}

void fn_710067a1f8(UnkSabotoruAI_l67a1f8* self) {
    if (UnkSpawnHolder_l67a1f8* holder = self->owner->spawn_point) {
        UnkSpawnPoint_l67a1f8* spawn_point = holder->spawn_point;
        if (spawn_point && IsKindOf<fn_7100a1b7b4>(spawn_point) && LinkedDoor(spawn_point)) {
            if (UnkDoorLock* lock = fn_71002af860(LinkedDoor(spawn_point))) {
                if (fn_710002614c(&self->owner->transform).m[2] > 0.0f)
                    fn_71008db24c(lock, self->owner);
                else
                    fn_71008db440(lock, self->owner);
                fn_71008d498c(reinterpret_cast<UnkDoorLife_b44a2*>(lock), 0, 1, 0);
                UnkAnimationComponent* animation = reinterpret_cast<UnkDoor_l67a1f8*>(lock)->owner->animation;
                if (animation) {
                    const u64 track = 0xf4061ff25a2163d6;
                    UnkTrackId_l67a1f8 id(*reinterpret_cast<const UnkTrackId_l67a1f8*>(fn_7101177ae8(animation, track)));
                    u64 key = GameManagerIdTable().field_0xb08.data->Key();
                    if (id.data->Key() == key) {
                        UnkTrackValue_l67a1f8* value =
                            reinterpret_cast<UnkTrackValue_l67a1f8*>(CAnimationComponent_FindTrackByNameHash(animation, track));
                        value->field_0x164 = self->tuning->field_0x604;
                        value->field_0x168 = 1;
                    }
                }
            }
        }
    }

    UnkMovement_l67a1f8* movement = self->owner->movement;
    if (movement && IsKindOf<fn_71010c74e0>(movement)) {
        if (void* target = self->owner->field_0x298) {
            UnkParams params;
            params.field_0x1c = 0;
            __builtin_memset(params.field_0x20, 0, 16);
            params.field_0x30 = 0;
            params.vtable = g_unk_7101a25b10 + 2;
            __builtin_memset(params.field_0x8, 0, 13);
            params.field_0x39 = 0;
            params.field_0x3b = 0;
            params.field_0x3d = 0;
            params.field_0x34 = 5;
            fn_71006f4b0c(target, &params, 1);
        }
        UnkMovementParams_l67a1f8 params;
        params.field_0xc = 0;
        params.field_0x14 = 0;
        params.field_0x18 = {};
        params.field_0x24 = false;
        params.field_0x28 = {};
        params.field_0x34 = false;
        params.vtable = g_unk_7101a2e208 + 2;
        params.field_0x38 = 3;
        params.field_0x3c = 0;
        params.field_0x3d = 1;
        fn_71010c7e6c(reinterpret_cast<UnkEffectSink*>(movement), &params, 1);
        movement->SetField_0xf9(true);
    }
}
