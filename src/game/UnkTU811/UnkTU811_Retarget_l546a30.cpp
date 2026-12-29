// Unit 811 (CEmmyAIComponent): builds a tracking record for an actor, keeps it as the current one unless
// the search has not moved from the last position, and runs the virtual for the current record's state.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <float.h>

#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CBlackboard.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU55.h"
#include "game/UnkTU811.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkEmmyAI_l546d18;
struct UnkTrackInfo_l546d18;

void fn_7100546d18(UnkEmmyAI_l546d18* self, UnkTrackInfo_l546d18* info, u32 id, UnkActor* actor,
                   const UnkVec3* pos);

struct UnkTrackPos_l546a30 {
    f32 x = 0.0f;
    f32 y = 0.0f;

    UnkTrackPos_l546a30& operator=(const UnkTrackPos_l546a30& other) {
        x = other.x;
        y = other.y;
        return *this;
    }
};

struct UnkTrackStamp_l546a30 {
    u32 id;
    f32 time;
};

struct UnkTrackPlace_l546a30 {
    u16 cell;
    u8 field_0x1a;
    u8 field_0x1b = 1;
    u32 kind = 0;
};

struct UnkTrackRecord_l546a30 {
    WeakHandle* handle = nullptr;
    UnkTrackStamp_l546a30 stamp;
    UnkTrackPos_l546a30 pos;
    UnkTrackPlace_l546a30 place;

    UnkTrackRecord_l546a30() { Reset(); }

    ~UnkTrackRecord_l546a30() {
        if (handle && --handle->ref_count == 0)
            handle->vf_0x10();
    }

    void Reset() {
        ResetRef(&handle);
        stamp.id = 0;
        stamp.time = -FLT_MAX;
        fn_710007b444(&pos, &g_unk_7101649ed8);
        place.cell = 0xffff;
        place.field_0x1a = 0;
        place.field_0x1b = 0;
        place.kind = 0;
    }

    // Takes over everything but what `other` refers to.
    void CopyValues(const UnkTrackRecord_l546a30& other) {
        stamp = other.stamp;
        pos = other.pos;
        place = other.place;
    }
};
static_assert(sizeof(UnkTrackRecord_l546a30) == 0x20, "UnkTrackRecord_l546a30 size");

struct UnkTrackSlot_l546a30 {
    UnkTrackRecord_l546a30 current;  // 0x0
    u8 pad_0x20[0x10];
    base::math::CVector2D lastPosition;  // 0x30
};

struct UnkActorTarget;

struct UnkEmmyRelaxOwner_b59 {
    u8 pad_0x0[0x220];
    UnkActorTarget* field_0x220;
};

struct UnkEmmyRelaxRecord_b59 {
    char* field_0x0;
    u8 pad_0x8[0x4];
    u32 field_0xc;
    u32 field_0x10;
    u32 field_0x14;
    u8 pad_0x18[0x2];
    bool field_0x1a;
    u8 pad_0x1b[0x40 - 0x1b];
    u8 field_0x40;
    u8 pad_0x41[0x3];
    u32 field_0x44;
    u32 field_0x48;
    u32 field_0x4c;
    u32 field_0x50;
    u32 field_0x54;
    u32 field_0x58;
};

struct UnkEmmyRelaxAI_b59 {
    u8 pad_0x0[0x30];
    UnkEmmyRelaxOwner_b59* owner;
    u8 pad_0x38[0x1260 - 0x38];
    CBlackboard blackboard;
    u8 pad_after[0x14b40 - 0x1260 - sizeof(CBlackboard)];
    UnkEmmyRelaxRecord_b59 field_0x14b40;
};

// The virtuals the function runs on the component.
struct UnkEmmyVirtuals_l546a30 {
    void** vtable;

    void vf_0x7c0() { reinterpret_cast<void (*)(UnkEmmyVirtuals_l546a30*)>(vtable[0x7c0 / 8])(this); }
    void vf_0x7c8(bool flag) {
        reinterpret_cast<void (*)(UnkEmmyVirtuals_l546a30*, bool)>(vtable[0x7c8 / 8])(this, flag);
    }
    void vf_0x7d0() { reinterpret_cast<void (*)(UnkEmmyVirtuals_l546a30*)>(vtable[0x7d0 / 8])(this); }
};

// Whether `value` lies within 0.001 of `center`.
inline bool IsNear_l546a30(f32 center, f32 value) {
    return center - 0.001f <= value && center + 0.001f >= value;
}

inline bool IsNear_l546a30(const base::math::CVector2D& center, const UnkTrackPos_l546a30& pos) {
    if (!IsNear_l546a30(center.x, pos.x))
        return false;
    return center.y + 0.001f >= pos.y && center.y - 0.001f <= pos.y;
}

void fn_7100546a30(UnkEmmyRelaxAI_b59* self, u32 state, UnkActor* other, void* arg) {
    UnkTrackSlot_l546a30& slot = reinterpret_cast<UnkTrackSlot_l546a30&>(self->field_0x14b40);
    UnkTrackRecord_l546a30 record;
    fn_7100546d18(reinterpret_cast<UnkEmmyAI_l546d18*>(self), reinterpret_cast<UnkTrackInfo_l546d18*>(&record), state,
                  other, static_cast<const UnkVec3*>(arg));
    bool searching =
        fn_710117b348(reinterpret_cast<UnkAnimationComponent*>(self->owner->field_0x220), fn_7100c18138());
    if (record.stamp.id == 2 || !searching || !IsNear_l546a30(slot.lastPosition, record.pos)) {
        if (static_cast<void*>(&slot.current) != &record)
            CopyWeakRef(&slot.current.handle, record.handle);
        slot.current.CopyValues(record);
    }
    UnkEmmyVirtuals_l546a30* virtuals = reinterpret_cast<UnkEmmyVirtuals_l546a30*>(self);
    if (slot.current.stamp.id == 2)
        virtuals->vf_0x7c0();
    else if (slot.current.stamp.id == 1)
        virtuals->vf_0x7c8(false);
    else
        virtuals->vf_0x7d0();
}
