// Unit 811 (CEmmyAIComponent): builds a tracking record for an actor, keeps it as the current one unless
// the search has not moved from the last position, and runs the virtual for the current record's state.
// Names and layouts are placeholders.
#include <float.h>

#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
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
};
static_assert(sizeof(UnkTrackRecord_l546a30) == 0x20, "UnkTrackRecord_l546a30 size");

// Takes over `from`: the weak handle of what it refers to, and its values.
static inline void Assign(UnkTrackRecord_l546a30& to, const UnkTrackRecord_l546a30& from) {
    if (&to.handle != &from.handle)
        CopyWeakRef(&to.handle, from.handle);
    to.stamp = from.stamp;
    to.pos = from.pos;
    to.place = from.place;
}

struct UnkTrackSlot_l546a30 {
    UnkTrackRecord_l546a30 current;  // 0x0
    u8 pad_0x20[0x10];
    base::math::CVector2D lastPosition;  // 0x30
};

struct UnkEmmyOwner_l546a30 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkEmmyAI_l546a30 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkEmmyOwner_l546a30* owner;  // 0x30
    u8 pad_0x38[0x14b40 - 0x38];
    UnkTrackSlot_l546a30 target;  // 0x14b40

    void vf_0x7c0() { reinterpret_cast<void (*)(UnkEmmyAI_l546a30*)>(vtable[0x7c0 / 8])(this); }
    void vf_0x7c8(bool flag) { reinterpret_cast<void (*)(UnkEmmyAI_l546a30*, bool)>(vtable[0x7c8 / 8])(this, flag); }
    void vf_0x7d0() { reinterpret_cast<void (*)(UnkEmmyAI_l546a30*)>(vtable[0x7d0 / 8])(this); }
};

// Whether `p` lies within 0.001 of `c` on both axes.
static inline bool IsNear(const base::math::CVector2D& c, const UnkTrackPos_l546a30& p) {
    return c.x + 0.001f >= p.x && c.x - 0.001f <= p.x && c.y - 0.001f <= p.y && c.y + 0.001f >= p.y;
}

void fn_7100546a30(UnkEmmyRelaxAI_b59* ai, u32 state, UnkActor* other, void* arg) {
    UnkEmmyAI_l546a30* self = reinterpret_cast<UnkEmmyAI_l546a30*>(ai);
    UnkTrackSlot_l546a30& slot = self->target;
    UnkTrackRecord_l546a30 record;
    fn_7100546d18(reinterpret_cast<UnkEmmyAI_l546d18*>(ai), reinterpret_cast<UnkTrackInfo_l546d18*>(&record), state,
                  other, static_cast<const UnkVec3*>(arg));
    bool searching = fn_710117b348(self->owner->animation, fn_7100c18138());
    if (record.stamp.id == 2 || !searching || !IsNear(slot.lastPosition, record.pos))
        Assign(slot.current, record);
    if (slot.current.stamp.id == 1)
        self->vf_0x7c8(false);
    else if (slot.current.stamp.id == 2)
        self->vf_0x7c0();
    else
        self->vf_0x7d0();
}
