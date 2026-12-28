// behaviortree::CSetAnimAction's unit (tools/tu_map.py, unit 450): the node's start. Builds the animation name,
// sends it to the owner's animation component, then sets and clears the two timeline ids.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_aca57c/UnkBufferString.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU57.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "game/behaviortree/CBehavior.h"
#include "types.h"

using base::global::CStrId;

extern "C" int rand();

// A name built from a string id (fn_710007eb6c).
struct UnkAnimName_l36cf68 : UnkBufferString<0x100, g_inline_string_256_allocator_vtable> {
    explicit UnkAnimName_l36cf68(const CStrId* id) { CRntString_AssignStrId(Str(), id); }
};

struct UnkSetAnimOwner_l36cf68 {
    u8 pad_0x0[0x220];
    void* animation;  // 0x220
    u8 pad_0x228[0x2e8 - 0x228];
    UnkTimelineComponent* timeline;  // 0x2e8
};

struct UnkSetAnimAction_l36cf68 {
    u8 pad_0x0[0x18];
    UnkSetAnimOwner_l36cf68* owner;  // 0x18
    u8 pad_0x20[0x30 - 0x20];
    CStrId sAnim;           // 0x30
    CStrId sAnimProp;  // 0x38
    bool bForce;           // 0x40
    bool bUpdateModel;        // 0x41
    u8 pad_0x42[2];
    s32 iMinRandSuffix;         // 0x44
    s32 iMaxRandSuffix;         // 0x48
    s32 anim_suffix;            // 0x4c
    CStrId sTimelineStart;   // 0x50
    CStrId sTimelineEnd; // 0x58
    bool anim_started;          // 0x60
    bool bSyncWithCurrent;    // 0x61
};

// Signatures as other files declare them.
struct UnkStringEqualsCondition_A2_b72;
struct UnkInlineString_A2_b72;

// A random number in [min, max].
static inline s32 RollBetween(s32 min, s32 max) {
    s32 end = max + 1;
    if (end == min)
        return min;
    return (rand() & 0x7fff) % (end - min) + min;
}

// Whether there is a timeline and an id to send it.
static inline bool CanSend(bool has_timeline, bool has_id) {
    return has_timeline && has_id;
}

// Sets the timeline's value for an id, now.
static inline void SetValue(UnkTimelineComponent* timeline, const u64* id, u32 value) {
    base::reflection::UnkReflTypeIdArg copy;
    copy.id = value;
    fn_7100a2cb7c(timeline, id, &copy.id, false, -1.0f);
}

void fn_710036cf68(UnkSetAnimAction_l36cf68* self) {
    fn_7100394bd0(reinterpret_cast<UnkStruct_0x68*>(self));
    self->anim_started = false;
    UnkAnimName_l36cf68 name(&self->sAnim);
    if (self->sAnimProp.data != &g_string_pool->empty)
        CBehavior_ReadStringProperty(reinterpret_cast<UnkStringEqualsCondition_A2_b72*>(self), &self->sAnimProp,
                                     reinterpret_cast<UnkInlineString_A2_b72*>(&name));

    // Function scope: none of these stack slots is shared.
    base::reflection::UnkReflTypeIdArg mode, mask;
    u64 key;
    if (name.Str()->data && name.Str()->data[0] && self->owner) {
        if (void* animation = self->owner->animation) {
            if (self->iMinRandSuffix >= 0 && self->iMaxRandSuffix >= 0) {
                self->anim_suffix = RollBetween(self->iMinRandSuffix, self->iMaxRandSuffix);
                fn_710007f634(name.Str(), self->anim_suffix);
            }
            u32 flags = self->bForce;
            mode.id = self->bUpdateModel ? flags | 0x80 : flags;
            u64 action = name.Str()->key;
            const void* start = self->bSyncWithCurrent ? static_cast<const void*>(&g_anim_time_ref_from_playing_fraction)
                                                    : static_cast<const void*>(&g_anim_time_ref_start);
            mask.id = base::global::timeline::AllLayers().bits;
            if (CAnimationComponent_SendActionToTrack(animation, action, 0xf4061ff25a2163d6, &mode,
                                                      &g_action_blend_time_default, start, &mask))
                self->anim_started = true;
        }
    }

    UnkTimelineComponent* timeline = self->owner ? self->owner->timeline : nullptr;
    if (CanSend(timeline != nullptr, self->sTimelineStart.data != &g_string_pool->empty)) {
        key = self->sTimelineStart.data->Key();
        SetValue(timeline, &key, base::global::timeline::AllLayers().bits);
    }
    if (CanSend(timeline != nullptr, self->sTimelineEnd.data != &g_string_pool->empty)) {
        key = self->sTimelineEnd.data->Key();
        fn_7100a2b7b8(timeline, &key);
    }
}
