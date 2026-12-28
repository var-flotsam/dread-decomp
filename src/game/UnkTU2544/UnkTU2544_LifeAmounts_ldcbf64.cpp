// Unit 2544 (CBossRushSurvivalConfiguration's): the max-life amount of a stage's entry list, and the damage
// that amount allows over the stage's ramp start, eased by the player's value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU2553.h"
#include "types.h"

#include "../../game_s7/UnkIter.h"

struct UnkEntryObject_ldcbf64 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual const UnkPropertyName& vf_0x28();
};

struct UnkEntry_ldcbf64 {
    UnkEntryObject_ldcbf64* object;  // 0x0
    f32 value;                       // 0x8

    // Writes the entry's value to `out` when it is for `property`.
    void Read(const UnkPropertyEx<>& property, f32* out) const {
        if (object->vf_0x28().data == property.name.data)
            *out = value;
    }
};

struct UnkEntryList_ldcbf64 {
    UnkEntry_ldcbf64* entries;  // 0x0
    u32 count;                  // 0x8

    UnkIter<const UnkEntry_ldcbf64> begin() const { return UnkIter<const UnkEntry_ldcbf64>{entries}; }
    UnkIter<const UnkEntry_ldcbf64> end() const { return UnkIter<const UnkEntry_ldcbf64>{entries + count}; }
};

struct UnkStage_ldcbf64 {
    u8 pad_0x0[0x58];
    UnkEntryList_ldcbf64 list;  // 0x58
    u8 pad_0x68[0x40];
};
static_assert(sizeof(UnkStage_ldcbf64) == 0xa8, "layout");

struct UnkRamp_ldcbf64 {
    f32 start;  // 0x0
    f32 pad_0x4[2];
};

struct UnkPlayerState_ldcbf64 {
    u8 pad_0x0[0x54];
    f32 value;  // 0x54
};

struct UnkPlayerView_ldcbf64 {
    u8 pad_0x0[0x1b8];
    UnkPlayerState_ldcbf64* state;  // 0x1b8
};

struct UnkSurvivalConfiguration_ldcbf64 {
    u8 pad_0x0[0xba];
    bool field_0xba;
    bool shared;  // 0xbb
    u8 pad_0xbc[0x14];
    u32 field_0xd0;
    u8 pad_0xd4[0x4];
    UnkEntryList_ldcbf64 shared_list;  // 0xd8
    u8 pad_0xe8[0x18];
    s32 stage;  // 0x100
    u8 pad_0x104[0x34];
    UnkStage_ldcbf64 stages[12];  // 0x138
    u8 pad_0x918[0x84];
    UnkRamp_ldcbf64 ramps[13];  // 0x99c, by stage

    // The ramp of the stage before `index`; the last one's for the first.
    const UnkRamp_ldcbf64& RampBefore(u32 index) const {
        s32 previous = index - 1;
        return ramps[previous < 1 ? 12 : previous];
    }
};

void fn_7100dcbf64(UnkSurvivalConfiguration_ldcbf64* self, u32 stage, f32* damage, f32* life) {
    *damage = -1.0f;
    *life = -1.0f;
    const UnkEntryList_ldcbf64& list = self->shared ? self->shared_list : self->stages[stage].list;
    for (const UnkEntry_ldcbf64& entry : list)
        entry.Read(g_unk_717275a058, life);
    if (self->field_0xba) {
        *damage = *life;
        return;
    }
    const s32 index = stage;
    if (self->shared) {
        if (self->field_0xd0 == 0) {
            *damage = *life;
            return;
        }
    } else if (index > 0 ? index <= 1 : self->stage <= 1) {
        *damage = *life;
        return;
    }
    const UnkRamp_ldcbf64& ramp = self->RampBefore(stage);
    f32 current = ramp.start;
    UnkPlayerView_ldcbf64* player = reinterpret_cast<UnkPlayerView_ldcbf64*>(fn_7100dec788(g_unk_7101d47310));
    if (player && player->state)
        current = player->state->value;
    f32 lost = ramp.start - current;
    f32 left = *life - lost;
    *damage = left > 1.0f ? left : 1.0f;
}
