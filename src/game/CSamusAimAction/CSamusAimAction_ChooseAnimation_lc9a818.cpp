// CSamusAimAction's unit (tools/tu_map.py unit 2209): chooses the aim animation (aiming while firing,
// the other aim pose while the aim component holds, else the default one) and the blend time into it
// from the CCharClass*BlendTimeOverrideTrack tracks playing.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAtExit.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/AnimTime.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU1730.h"
#include "game/UnkId64.h"
#include "reflected/CCharClassFromRecoilBlendTimeOverrideTrack.h"
#include "reflected/CCharClassIgnoreRecoilTopBoneMaskTrack.h"
#include "reflected/CCharClassToAimBlendTimeOverrideTrack.h"
#include "reflected/CCharClassToDefaultBlendTimeOverrideTrack.h"
#include "types.h"

using base::global::CStrId;

struct UnkAimUpdate_b49;
void fn_710034a7b4(UnkAimUpdate_b49* self, f32 value);
u32 fn_710034f544(char* p0);

// An aim animation entry (0x120 bytes): its name first.
struct UnkAimEntry_c9a818 {
    CStrId name;
    u8 pad_0x8[0x118];

    u64 Key() const { return name.data->Key(); }
};

// The action's animations, by name hash.
struct UnkAimEntries_c9a818 {
    u8 pad_0x0[0x80];
    UnkAimEntry_c9a818* entries;  // 0x80
    u64* keys;                    // 0x88
    u32 count;                    // 0x90

    UnkAimEntry_c9a818* End() { return &entries[count]; }
    UnkAimEntry_c9a818* Find(u64 key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &entries[i];
        return End();
    }
    UnkAimEntry_c9a818* Get(u64 key) {
        UnkAimEntry_c9a818* entry = Find(key);
        return entry == End() ? nullptr : entry;
    }
};

// CSamusAnimationComponent as read here.
struct UnkSamusAnimation_c9a818 {
    virtual const base::reflection::CType* GetClass();
    u8 pad_0x8[0x528];
    u32 aim_state;    // 0x530
    bool was_aiming;  // 0x534
    bool aiming;      // 0x535

    void SetAiming(u32 state, bool now) {
        aim_state = state;
        was_aiming = aiming;
        aiming = now;
    }
};

struct UnkAimInput_c9a818 {
    u8 pad_0x0[0x12a];
    bool fire;        // 0x12a
    f32 fire_amount;  // 0x12c

    bool IsFiring() const { return fire || fire_amount > 0.0f; }
};

struct UnkAimMode_c9a818 {
    u8 pad_0x0[0x10];
    s32 mode;
};

// The aim component (CAimComponent) as read here.
struct UnkAimComponent_c9a818 {
    u8 pad_0x0[0x50];
    UnkAimMode_c9a818* mode;  // 0x50
    u8 pad_0x58[0x910];
    bool holding;  // 0x968
};

struct UnkAimOwner_c9a818 {
    u8 pad_0x0[0x220];
    UnkSamusAnimation_c9a818* animation;  // 0x220
    u8 pad_0x228[0x80];
    UnkAimInput_c9a818* input;    // 0x2a8
    UnkAimComponent_c9a818* aim;  // 0x2b0
};

struct UnkSamusAimAction_c9a818 {
    u8 pad_0x0[0x10];
    UnkAimEntries_c9a818* animations;  // 0x10
    UnkAimOwner_c9a818* owner;         // 0x18
    u8 pad_0x20[0x90];
    UnkAimEntry_c9a818* current;  // 0xb0

    UnkSamusAnimation_c9a818* Animation() {
        if (!owner)
            return nullptr;
        UnkSamusAnimation_c9a818* animation = owner->animation;
        return animation && fn_710009d50c(animation->GetClass(), fn_7100713bb0()) ? animation : nullptr;
    }
    UnkAimComponent_c9a818* Aim() { return !owner ? nullptr : owner->aim; }
    UnkAimInput_c9a818* Input() { return !owner ? nullptr : owner->input; }

    void FindPlaying(UnkTrackQuery* query) {
        fn_710117b08c(reinterpret_cast<UnkAnimationComponent*>(owner->animation), query);
    }
};

// The value of the track of class `Track` that a query found.
template <class Track>
static inline const f32& PlayingValue(const UnkTrackQuery& query) {
    return static_cast<const Track*>(query.result)->fValue;
}

static inline ActionBlendTime BlendInSeconds(s64 mask, f32 seconds) {
    return {mask, {seconds, kAnimTimeSeconds}};
}

// What the action is asked for, and what it answers.
struct UnkAimRequest_c9a818 {
    bool field_0x0;
    bool keep_blend;               // 0x1
    UnkAimEntry_c9a818* previous;  // 0x8
    UnkAimEntry_c9a818* entry;     // 0x10
    ActionBlendTime blend;         // 0x18

    void SetBlend(f32 seconds, const UnkId64& mask) {
        blend = BlendInSeconds(static_cast<s64>(mask.value), seconds);
    }
};

static const UnkId64 kNoMask = {~0ull};

// The default blend times.
struct UnkAimBlendTimes_c9a818 {
    u8 pad_0x0[0x24];
    f32 aim;          // 0x24
    f32 from_recoil;  // 0x28
    f32 to_aim;       // 0x2c
    f32 to_default;   // 0x30
};
extern UnkAimBlendTimes_c9a818 g_tunable_samus_animation_component;
extern UnkId64 g_unk_7101647910 __attribute__((visibility("hidden")));  // the default bone mask

static const u64 kAimHash = 0x56FFAA4887B8E2E8;
static const u64 kHoldHash = 0x46CB3337BFED7326;

void fn_7100c9a818(UnkSamusAimAction_c9a818* self, UnkAimRequest_c9a818* request) {
    UnkSamusAnimation_c9a818* animation = self->Animation();
    UnkAimComponent_c9a818* aim = self->Aim();

    bool aiming = false;
    u32 state = 0;
    UnkAimEntry_c9a818* entry = nullptr;
    if (self->animations->count == 0) {
        entry = self->current;
    } else {
        UnkAimInput_c9a818* input = self->Input();
        if (aim) {
            bool firing = input && input->IsFiring();
            fn_710034a7b4(reinterpret_cast<UnkAimUpdate_b49*>(aim), 0.0f);
            u32 aim_state = fn_710034f544(reinterpret_cast<char*>(aim));
            if (firing || aim_state != 0 || (aim->mode && aim->mode->mode == 3) || aim->holding) {
                state = aim_state;
                aiming = firing;
                if (firing)
                    entry = self->animations->Get(kAimHash);
                else
                    entry = self->animations->Get(kHoldHash);
            }
        }
    }
    if (animation)
        animation->SetAiming(entry ? state : 0, aiming);

    if (!entry)
        entry = self->animations->Get(GameManagerIdTable().field_0xd88.data->Key());

    if (aim && aim->holding) {
        request->blend = g_action_blend_time_zero;
    } else if (entry) {
        UnkId64 recoil_mask = {0x424D34332A067652};
        bool masked = animation && !fn_710117b348(reinterpret_cast<UnkAnimationComponent*>(animation),
                                                 CCharClassIgnoreRecoilTopBoneMaskTrack::refl_GetClass());
        if (!request->keep_blend) {
            if (entry->Key() == kAimHash) {
                request->SetBlend(g_tunable_samus_animation_component.aim, masked ? recoil_mask : g_unk_7101647910);
            } else {
                bool from_recoil = false;
                if (entry->name == GameManagerIdTable().field_0xd88) {
                    from_recoil = request->previous && request->previous->Key() == kAimHash;
                    if (!from_recoil) {
                        UnkTrackQuery query = {CCharClassToDefaultBlendTimeOverrideTrack::refl_GetClass(), nullptr,
                                               -1.0f};
                        self->FindPlaying(&query);
                        request->SetBlend(query.result ? PlayingValue<CCharClassToDefaultBlendTimeOverrideTrack>(query)
                                                       : g_tunable_samus_animation_component.to_default,
                                          kNoMask);
                    }
                } else if (entry->Key() == kHoldHash) {
                    from_recoil = request->previous && request->previous->Key() == kAimHash;
                    if (!from_recoil) {
                        UnkTrackQuery query = {CCharClassToAimBlendTimeOverrideTrack::refl_GetClass(), nullptr, -1.0f};
                        self->FindPlaying(&query);
                        request->SetBlend(query.result ? PlayingValue<CCharClassToAimBlendTimeOverrideTrack>(query)
                                                       : g_tunable_samus_animation_component.to_aim,
                                          kNoMask);
                    }
                }
                if (from_recoil) {
                    UnkTrackQuery query = {CCharClassFromRecoilBlendTimeOverrideTrack::refl_GetClass(), nullptr, -1.0f};
                    self->FindPlaying(&query);
                    if (query.result) {
                        request->SetBlend(PlayingValue<CCharClassFromRecoilBlendTimeOverrideTrack>(query), kNoMask);
                    } else {
                        UnkId64 mask = masked ? recoil_mask : g_unk_7101647910;
                        request->SetBlend(g_tunable_samus_animation_component.from_recoil, mask);
                    }
                }
            }
        }
    }
    request->entry = entry;
}
