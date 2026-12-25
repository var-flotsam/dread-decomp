// CSamusAction's unit (tools/tu_map.py unit 2208): chooses the animation for the direction Samus aims in
// (its firing form while firing, else the plain one, else the default one) and the blend time into it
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
#include "game/UnkTU437.h"
#include "game/UnkId64.h"
#include "reflected/CCharClassFromRecoilBlendTimeOverrideTrack.h"
#include "reflected/CCharClassToAimBlendTimeOverrideTrack.h"
#include "reflected/CCharClassToDefaultBlendTimeOverrideTrack.h"
#include "types.h"

using base::global::CStrId;

bool fn_7100c99be8(const CStrId* id);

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
struct UnkSamusAnimation_c98b04 {
    virtual const base::reflection::CType* GetClass();
    u8 pad_0x8[0x528];
    u32 aim_state;    // 0x530
    bool was_aiming;  // 0x534
    bool aiming;      // 0x535

    void SetAiming(bool now) {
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
struct UnkAimComponent_c98b04 {
    u8 pad_0x0[0x50];
    UnkAimMode_c9a818* mode;  // 0x50
    u8 pad_0x58[0x910];
    bool holding;  // 0x968

    bool IsInMode(s32 value) const { return mode && mode->mode == value; }
};

struct UnkAimOwner_c98b04 {
    u8 pad_0x0[0x220];
    UnkSamusAnimation_c98b04* animation;  // 0x220
    u8 pad_0x228[0x80];
    UnkAimInput_c9a818* input;    // 0x2a8
    UnkAimComponent_c98b04* aim;  // 0x2b0
};

struct UnkSamusAction_c98b04 {
    u8 pad_0x0[0x10];
    UnkAimEntries_c9a818* animations;  // 0x10
    UnkAimOwner_c98b04* owner;         // 0x18
    u8 pad_0x20[0x90];
    UnkAimEntry_c9a818* current;  // 0xb0

    UnkSamusAnimation_c98b04* Animation() {
        UnkSamusAnimation_c98b04* animation = owner->animation;
        return animation && fn_710009d50c(animation->GetClass(), fn_7100713bb0()) ? animation : nullptr;
    }
    UnkAimComponent_c98b04* Aim() { return !owner ? nullptr : owner->aim; }
    UnkAimEntry_c9a818* Find(const CStrId& name) { return animations->Get(name.data->Key()); }

    void FindPlaying(UnkTrackQuery* query) {
        fn_710117b08c(reinterpret_cast<UnkAnimationComponent*>(owner->animation), query);
    }
};

// The names in the game manager's id table of the aim animations without firing.
struct UnkAimIds_c98b04 {
    u8 pad_0x0[0xe68];
    CStrId field_0xe68;
    u8 pad_0xe70[0x1098 - 0xe70];
    CStrId field_0x1098;
    CStrId field_0x10a0;
    CStrId field_0x10a8;
    u8 pad_0x10b0[0x2448 - 0x10b0];
    CStrId field_0x2448;
};

static inline UnkAimIds_c98b04& AimIds() {
    return reinterpret_cast<UnkAimIds_c98b04&>(GameManagerIdTable());
}

// The value of the track of class `Track` that a query found.
template <class Track>
static inline const f32& PlayingValue(const UnkTrackQuery& query) {
    return static_cast<const Track*>(query.result)->fValue;
}

static inline ActionBlendTime BlendInSeconds(s64 mask, f32 seconds) {
    return {mask, {seconds, kAnimTimeSeconds}};
}

// What the action is asked for, and what it answers.
struct UnkAimRequest_c98b04 {
    bool field_0x0;
    bool keep_blend;               // 0x1
    UnkAimEntry_c9a818* previous;  // 0x8
    UnkAimEntry_c9a818* entry;     // 0x10
    ActionBlendTime blend;         // 0x18

    void SetBlend(f32 seconds) { blend = BlendInSeconds(-1, seconds); }
};

// The default blend times.
struct UnkAimBlendTimes_c9a818 {
    u8 pad_0x0[0x24];
    f32 aim;          // 0x24
    f32 from_recoil;  // 0x28
    f32 to_aim;       // 0x2c
    f32 to_default;   // 0x30
};
extern UnkAimBlendTimes_c9a818 g_tunable_samus_animation_component;

void fn_7100c98b04(UnkSamusAction_c98b04* self, UnkAimRequest_c98b04* request) {
    UnkSamusAnimation_c98b04* animation = self->Animation();

    bool aiming = false;
    u32 state = 0;
    UnkAimEntry_c9a818* entry = self->current;
    UnkAimInput_c9a818* input = self->owner->input;
    bool firing = false;
    if (input) {
        firing = input->fire;
        if (!firing)
            firing = input->fire_amount > 0.0f;
    }
    if (self->animations->count != 0) {
        entry = nullptr;
        UnkAimComponent_c98b04* aim = self->Aim();
        if (aim) {
            fn_710034a7b4(reinterpret_cast<UnkAimUpdate_b49*>(aim), 0.0f);
            state = fn_710034f544(reinterpret_cast<char*>(aim));
            if (aim->IsInMode(1) || !firing) {
                switch (state) {
                case 1:
                    if (firing) {
                        entry = self->animations->Get(GameManagerIdTable().field_0x1d70.data->Key());
                        aiming = entry != nullptr;
                    }
                    if (!entry)
                        entry = self->animations->Get(AimIds().field_0x2448.data->Key());
                    break;
                case 2:
                    if (firing) {
                        entry = self->animations->Get(GameManagerIdTable().field_0x1d68.data->Key());
                        aiming = entry != nullptr;
                    }
                    if (!entry)
                        entry = self->animations->Get(AimIds().field_0x10a8.data->Key());
                    break;
                case 3:
                    if (firing) {
                        entry = self->animations->Get(GameManagerIdTable().field_0x1d58.data->Key());
                        aiming = entry != nullptr;
                    }
                    if (!entry)
                        entry = self->animations->Get(AimIds().field_0x1098.data->Key());
                    break;
                case 4:
                    if (firing) {
                        entry = self->animations->Get(GameManagerIdTable().field_0x1d60.data->Key());
                        aiming = entry != nullptr;
                    }
                    if (!entry)
                        entry = self->animations->Get(AimIds().field_0x10a0.data->Key());
                    break;
                case 5:
                    if (firing) {
                        entry = self->animations->Get(GameManagerIdTable().field_0x1d50.data->Key());
                        aiming = entry != nullptr;
                    }
                    if (!entry)
                        entry = self->animations->Get(AimIds().field_0xe68.data->Key());
                    break;
                default:
                    if (firing) {
                        entry = self->animations->Get(GameManagerIdTable().field_0x1d48.data->Key());
                        aiming = entry != nullptr;
                    }
                    break;
                }
            } else {
                entry = self->animations->Get(GameManagerIdTable().field_0x1d48.data->Key());
                aiming = entry != nullptr;
            }
        }
    }
    if (animation)
        animation->aim_state = entry ? state : 0;

    if (!entry) {
        if (firing) {
            entry = self->animations->Get(GameManagerIdTable().field_0x1d48.data->Key());
            aiming = entry != nullptr;
        }
        if (!entry)
            entry = self->animations->Get(GameManagerIdTable().field_0xd88.data->Key());
    }
    if (animation)
        animation->SetAiming(aiming);

    UnkAimComponent_c98b04* aim = self->owner->aim;
    if (aim && aim->holding) {
        request->blend = g_action_blend_time_zero;
    } else if (entry && !request->keep_blend) {
        if (fn_7100c99be8(&entry->name)) {
            request->SetBlend(g_tunable_samus_animation_component.aim);
        } else {
            bool to_default = entry->name == GameManagerIdTable().field_0xd88;
            bool from_aim = fn_7100c99be8(&request->previous->name);
            if (to_default) {
                if (!from_aim) {
                    UnkTrackQuery query = {CCharClassToDefaultBlendTimeOverrideTrack::refl_GetClass(), nullptr, -1.0f};
                    self->FindPlaying(&query);
                    request->SetBlend(query.result ? PlayingValue<CCharClassToDefaultBlendTimeOverrideTrack>(query)
                                                   : g_tunable_samus_animation_component.to_default);
                }
            } else if (!from_aim) {
                UnkTrackQuery query = {CCharClassToAimBlendTimeOverrideTrack::refl_GetClass(), nullptr, -1.0f};
                self->FindPlaying(&query);
                request->SetBlend(query.result ? PlayingValue<CCharClassToAimBlendTimeOverrideTrack>(query)
                                               : g_tunable_samus_animation_component.to_aim);
            }
            if (from_aim) {
                UnkTrackQuery query = {CCharClassFromRecoilBlendTimeOverrideTrack::refl_GetClass(), nullptr, -1.0f};
                self->FindPlaying(&query);
                request->SetBlend(query.result ? PlayingValue<CCharClassFromRecoilBlendTimeOverrideTrack>(query)
                                               : g_tunable_samus_animation_component.from_recoil);
            }
        }
    }
    request->entry = entry;
}
