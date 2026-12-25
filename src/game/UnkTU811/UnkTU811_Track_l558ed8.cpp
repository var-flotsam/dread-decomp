// Unit 811 (CEmmyAIComponent): when the target stands where the EMMI could see it and close enough for
// its current state, records a sighting of the player against the stored tracking record.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU811.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkActor;
struct UnkVec3;
struct UnkStepper;
struct UnkEmmyAI_l546d18;
struct UnkTrackInfo_l546d18;

using base::math::CVector2D;

void fn_7100546d18(UnkEmmyAI_l546d18* self, UnkTrackInfo_l546d18* info, u32 id, UnkActor* actor,
                   const UnkVec3* pos);
char* fn_7100547fe4(char* p0, char* p1, u32 p2);

struct UnkFrameClock_l558ed8 {
    u8 pad_0x0[0x2c];
    f32 time;
};

// The owner of a component: whether it is active, and its transform's translation.
struct UnkOwner_l558ed8 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x1a8 - 0x68];
    void* field_0x1a8;
    u8 field_0x1b0;
    u8 pad_0x1b1[3];
    u8 field_0x1b4;

    base::math::CVector3D Position() const {
        base::math::CVector3D pos;
        pos.x = x;
        pos.y = y;
        pos.z = z;
        return pos;
    }
};
static_assert(__builtin_offsetof(UnkOwner_l558ed8, field_0x1b4) == 0x1b4, "UnkOwner_l558ed8 layout");

struct UnkTarget_l558ed8 {
    u8 pad_0x0[0x30];
    UnkOwner_l558ed8* owner;
};

// A detection radius with an alternative one that a flag selects.
struct UnkRange_l558ed8 {
    f32 near;
    u8 pad_0x4[8];
    bool use_far;
    u8 pad_0xd[3];
    f32 far;

    const f32& Radius() const { return use_far ? far : near; }
};
static_assert(sizeof(UnkRange_l558ed8) == 0x14, "UnkRange_l558ed8 layout");

// A counted reference to a weak handle.
struct UnkHandleRef_l558ed8 {
    WeakHandle* handle;

    UnkHandleRef_l558ed8(const UnkHandleRef_l558ed8& other) : handle(nullptr) {
        if (WeakHandle* h = other.handle) {
            ++h->ref_count;
            handle = h;
        }
    }
    ~UnkHandleRef_l558ed8() {
        if (handle && --handle->ref_count == 0)
            handle->vf_0x10();
    }
};

// A 2D position that copies itself component by component.
struct UnkPoint_l558ed8 {
    f32 x;
    f32 y;

    UnkPoint_l558ed8(const UnkPoint_l558ed8& other) : x(other.x), y(other.y) {}
};

struct UnkTrack_l558ed8 {
    UnkHandleRef_l558ed8 handle;
    u32 id;
    f32 time;
    UnkPoint_l558ed8 pos;
    u16 cell;
    u8 field_0x1a;
    u8 field_0x1b;
    u32 kind;
};
static_assert(sizeof(UnkTrack_l558ed8) == 0x20, "UnkTrack_l558ed8 layout");

struct UnkEmmyAI_l558ed8 {
    u8 pad_0x0[0x30];
    UnkOwner_l558ed8* owner;
    u8 pad_0x38[0x149d8 - 0x38];
    UnkRange_l558ed8 range_0;  // 0x149d8
    u8 pad_0x149ec[0x14a48 - 0x149ec];
    UnkRange_l558ed8 range_1;  // 0x14a48
    u8 pad_0x14a5c[0x14ab8 - 0x14a5c];
    UnkRange_l558ed8 range_2;  // 0x14ab8
    u8 pad_0x14acc[0x14b28 - 0x14acc];
    UnkRange_l558ed8 range_3;  // 0x14b28
    u8 pad_0x14b3c[0x14b40 - 0x14b3c];
    UnkTrack_l558ed8 track;  // 0x14b40
    u8 pad_0x14b60[0x14b90 - 0x14b60];
    f32 last_time;  // 0x14b90
};
static_assert(__builtin_offsetof(UnkEmmyAI_l558ed8, last_time) == 0x14b90, "UnkEmmyAI_l558ed8 layout");

void fn_7100558ed8(UnkEmmyAI_l558ed8* self, UnkTarget_l558ed8* target) {
    UnkOwner_l558ed8* owner = self->owner;
    if (!owner->field_0x1b4)
        return;
    if (owner->field_0x1b0 && !owner->field_0x1a8)
        return;

    base::math::CVector2D flat;
    {
        base::math::CVector3D pos = target->owner->Position();
        fn_710007b430(&flat, &pos);
    }
    if (!fn_71005528fc(reinterpret_cast<UnkStepper*>(self), &flat))
        return;

    if (self->track.id != 0) {
        if (self->track.id != 1)
            return;
        f32 now = reinterpret_cast<UnkFrameClock_l558ed8*>(g_unk_7101d47328)->time;
        if (!(now - self->last_time >= 2.0f))
            return;
    }

    base::math::CVector3D pos = target->owner->Position();
    const f32* radius;
    if (fn_710054ad2c(reinterpret_cast<UnkEmmyAIView*>(self)))
        radius = &self->range_0.Radius();
    else if (fn_710054aecc(reinterpret_cast<UnkEmmyAI2_b62a3*>(self)))
        radius = &self->range_1.Radius();
    else if (fn_7100543b30(reinterpret_cast<UnkEmmyAIView*>(self)))
        radius = &self->range_2.Radius();
    else
        radius = &self->range_3.Radius();

    f32 limit = *radius * *radius;
    if (!(DistanceSq(pos, self->owner->Position()) < limit))
        return;

    UnkActor* player = reinterpret_cast<UnkActor*>(fn_7100dec788(g_unk_7101d47310));
    UnkTrack_l558ed8 track = self->track;
    fn_7100546d18(reinterpret_cast<UnkEmmyAI_l546d18*>(self), reinterpret_cast<UnkTrackInfo_l546d18*>(&track), 1,
                  player, reinterpret_cast<const UnkVec3*>(&pos));
    fn_7100547fe4(reinterpret_cast<char*>(self), reinterpret_cast<char*>(&track), 0);
}
