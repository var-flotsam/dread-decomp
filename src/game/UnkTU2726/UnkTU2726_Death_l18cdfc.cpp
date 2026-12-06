// Unit 2726 (gui/scripts/msemenu_ingame.lua): the player's death as the in-game menu handles it. It fades the
// music out, plays a sound, stops the rumble, asks the script for the death overrides and tells the player's
// animation and timeline about the death. Names and layouts are placeholders.
#include <algorithm>

#include "../../game_s7/UnkIter.h"
#include "../../game_s7/PropertyBagS7.h"
#include "base/snd/CSoundSystem.h"
#include "game/UnkMask.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/input/UnkRumbleManager.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CBossAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU56.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

// Calls the script function `name`, collecting what it returns in `results`.
bool CallScriptFunctionByName(PropertyBag* results, const char* name, const char* fmt, ...);
void fn_710010825c(UnkSoundMgr* manager, const u32* id, f32 time);

struct UnkIngameMenu_l18cdfc {
    u8 pad_0x0[0x260];
    u32 field_0x260;
    f32 field_0x264;
};

struct UnkPlayer_l18cdfc {
    u8 pad_0x0[0x220];
    void* animation;  // 0x220
};

struct UnkGameManagerView_l18cdfc {
    u8 pad_0x0[0x29a0];
    WeakHandle* player;  // 0x29a0
};

struct UnkZero_l18cdfc {
    u32 value;
    UnkZero_l18cdfc() : value(0) {}
};

// Every music channel: the complement of a zero, limited to nine bits.
inline const UnkZero_l18cdfc& MusicChannelsNone_l18cdfc() {
    static UnkZero_l18cdfc s_value;
    return s_value;
}
// Every rumble channel: the complement of a zero, limited to five bits.
inline const UnkZero_l18cdfc& RumbleChannelsNone_l18cdfc() {
    static UnkZero_l18cdfc s_value;
    return s_value;
}
inline u32 RumbleChannelsAll_l18cdfc() {
    static u32 s_mask = ~RumbleChannelsNone_l18cdfc().value & 0x1f;
    return s_mask;
}

// The record of the value named `id`, or the end of the records when there is none.
static inline PropertyRecord* FindRecord_l18cdfc(PropertyBag& results, const CStrId& id) {
    PropertyRecord* records = results.records.data;
    u64 key = id.data->Key();
    UnkIter<PropertyRecord> first{records};
    UnkIter<PropertyRecord> last{&records[results.records.count]};
    return std::find_if(first, last, [key](const PropertyRecord& r) { return r.key == key; }).p;
}

void fn_710118cdfc(UnkIngameMenu_l18cdfc* self) {
    self->field_0x260 = 7;
    self->field_0x264 = 0.4f;

    void* music = g_unk_71726bc560;
    if (!music) {
        music = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(music);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(music);
    }
    fn_7100fd7b44(static_cast<UnkMusicMgr_b0019*>(music), UnkMask(2), UnkMaskOf<UnkMusicMaskTag>::All(), 0.4f);

    fn_7100108b1c(g_unk_7101d4d820);
    alignas(8) u32 sound = 0xef;
    fn_710010825c(g_unk_7101d4d820, &sound, 0.2f);

    base::input::UnkRumbleManager* rumble = g_unk_7101d47348;
    if (!rumble) {
        rumble = static_cast<base::input::UnkRumbleManager*>(AllocateObject(0x2210, 0x3f));
        fn_71000733e4(rumble);
        g_unk_7101d47348 = rumble;
    }
    alignas(8) u32 channels = RumbleChannelsAll_l18cdfc();
    fn_7100074f94(rumble, &channels);

    bool overrides = true;
    PropertyBag results;
    if (CallScriptFunctionByName(&results, "CurrentScenario.GetOnDeathOverrides", g_empty_text)) {
        PropertyRecord* it = FindRecord_l18cdfc(results, BagKey(0x1218));
        if (it != &results.records.data[results.records.count] && it->kind == 'b') {
            CRntFile_Seek(&results.stream, it->position, 0);
            fn_710007c70c(&results.stream, &overrides, 1);
        }
    }

    UnkGameManagerView_l18cdfc* manager = reinterpret_cast<UnkGameManagerView_l18cdfc*>(g_unk_7101d47310);
    UnkPlayer_l18cdfc* player = reinterpret_cast<UnkPlayer_l18cdfc*>(manager->player->target);
    void* animation = player->animation;
    u64 hash = BagKey(0x1d78).data->Key();
    base::reflection::UnkReflTypeIdArg mode;
    mode.id = 2;
    base::reflection::UnkReflTypeIdArg type;
    type.id = base::reflection::UnkReflTypeId<base::reflection::UnkReflTypeIdTag>::id();
    CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6, &mode, &g_action_blend_time_zero, &g_anim_time_ref_start, &type);
    u64 death = StringCrc64("death", 5);
    fn_7100d7c94c(reinterpret_cast<UnkActor*>(player), &death);
}
