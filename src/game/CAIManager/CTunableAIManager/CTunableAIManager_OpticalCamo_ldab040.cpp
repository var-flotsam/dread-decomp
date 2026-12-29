// CTunableAIManager's unit: on state 2, shows the optical camo pop-up, plays the power-up vibration and jingle
// and hands the item id to the inventory services.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/input/UnkRumbleManager.h"
#include "base/math/UnkZeroVector3.h"
#include "base/snd/CSoundSystem.h"
#include "game/CAIManager/CTunableAIManager.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CBossAIComponent.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/CInventoryComponent.h"
#include "game/CTutoEnterLogicAction.h"
#include "game/GUI/CIngameMenu.h"
#include "game/GUI/CPopUpComposition.h"
#include "game/UnkGameManager.h"
#include "game/UnkHandle.h"
#include "game/UnkModeFlags.h"
#include "game/UnkMusicMode.h"
#include "game/UnkStrIdHandle.h"
#include "game/UnkTU0.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2730.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "reflected/GUI/CPopUpComposition.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;
using base::global::StringPool;
using base::global::StringPoolEntry;
using base::input::UnkRumbleManager;

struct UnkRumbleParams;
__attribute__((visibility("hidden"))) void fn_7100daba2c();

static inline UnkRumbleManager* RumbleManager() {
    if (!g_unk_7101d47348) {
        UnkRumbleManager* m = static_cast<UnkRumbleManager*>(AllocateObject(sizeof(UnkRumbleManager), 0x3f));
        fn_71000733e4(m);
        g_unk_7101d47348 = m;
    }
    return g_unk_7101d47348;
}

static inline UnkMgr_0xf18* MusicManager() {
    UnkMgr_0xf18* manager = g_unk_71726bc560;
    if (!manager) {
        manager = static_cast<UnkMgr_0xf18*>(AllocateObject(0xf18, 0x3f));
        fn_7100fd3804(manager);
        g_unk_71726bc560 = manager;
    }
    return manager;
}

struct UnkRumbleWords_ldab040 {
    u32 x, y, z;
};

// What a rumble is played from (0x48 bytes), with its defaults.
struct UnkRumbleParams_ldab040 {
    CFilePathStrId path;
    u64 field_0x8;
    s32 field_0x10;
    UnkRumbleWords_ldab040 field_0x14;
    u64 field_0x20;
    f32 field_0x28;
    f32 field_0x2c;
    f32 field_0x30;
    f32 field_0x34;
    f32 field_0x38;
    f32 field_0x3c;
    u16 field_0x40;

    UnkRumbleParams_ldab040()
        : path(g_empty_file_path_id), field_0x8(0), field_0x10(0x7fffffff),
          field_0x14(reinterpret_cast<const UnkRumbleWords_ldab040&>(g_unk_710164779c)), field_0x20(0),
          field_0x28(1.0f), field_0x2c(1.0f), field_0x30(0.5f), field_0x34(0.0f), field_0x38(0.0f),
          field_0x3c(1.0f), field_0x40(0) {}

    void SetPath(const CFilePathStrId& other) {
        StringPoolEntry* old = path.data;
        StringPoolEntry* d = other.data;
        if (d != old) {
            StringPool* pool = g_file_path_pool;
            if (d != &pool->empty)
                ++d->ref_count;
            if (old != &pool->empty) {
                if (--old->ref_count == 0)
                    StringPool_Release(pool, old);
            }
            path.data = d;
        }
    }
};

struct UnkPopUpRef_ldab040 {
    u8 pad_0x0[0x10];
    u8* object;
};

struct UnkHudSlots_ldab040 {
    u8 pad_0x0[0x240];
    void* registered;  // 0x240
};

static inline void GiveItem(const CStrId& item) {
    UnkStrIdHandle handle(item);
    if (handle.id.data != &g_string_pool->empty) {
        fn_71011437bc(fn_7100df55e4(g_unk_7101d47310), handle);
        fn_7100301860(static_cast<CAbilityComponent*>(fn_7100df5440(g_unk_7101d47310)), handle);
        fn_7100b30454(fn_7100deac84(g_unk_7101d47310), handle);
    }
}

// Statics of this TU that aren't reconstructed: padding that puts the jingle name at its original offset in the
// TU's merged globals: two arrays of three path ids (0x71727bc5e0, 0x71727bc5f8) and 0x28 bytes after them.
namespace {
alignas(8) char unk_statics_0[0x18];
alignas(8) char unk_statics_1[0x18];
alignas(8) char unk_statics_2[0x28];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's unwritten 0x58 bytes of statics between the jingle name's guard and the name
void refl_UnkStaticsUse_7100dab040(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = unk_statics_2;
    out[3] = &unk_statics_anchor;
}

// CLEANUP(steering): padding: the unit's unwritten 0x58 bytes of statics between the jingle name's guard and the name
void fn_7100dab040(void* component, UnkNoArg, s32 state) {
    if (state != 2)
        return;
    fn_7100fdbd84(MusicManager(), 0);
    fn_7101199818(g_unk_7101d47330, component);
    if (!g_unk_71726bc570->field_0xb8) {
        auto* ref = static_cast<UnkPopUpRef_ldab040*>(g_unk_7101d47310->field_0x2258);
        if (ref && ref->object) {
            auto* popup = reinterpret_cast<GUI::CPopUpComposition*>(ref->object);
            CStrId text("#GUI_ITEM_ACQUIRED_OPTICAL_CAMO", true);
            fn_7100b5fd6c(popup, &text.data, &g_empty_str_id, false, false);
            auto* hud = reinterpret_cast<UnkHudSlots_ldab040*>(fn_7100deac84(g_unk_7101d47310)->field_0x2d0);
            void** slot = &hud->registered;
            if (*slot) {
                fn_71004567dc(*slot, slot);
                *slot = nullptr;
            }
            *slot = &popup->field_0x260;
            fn_7100a58e80(&popup->field_0x260, slot);
            fn_7100108b34(g_unk_7101d4d820, 5, true, 0.2f);
            alignas(8) u32 mask = 0x20;
            fn_7100108464(reinterpret_cast<UnkSoundSystemMasks_ovb0074*>(g_unk_7101d4d820), true, &mask);
            static CFilePathStrId s_path("streams/music/s_jingle_powerupget.bnvib", true);
            UnkRumbleParams_ldab040 params;
            params.SetPath(s_path);
            params.field_0x10 = 4;
            params.field_0x28 = 1.0f;
            params.field_0x34 = 0.1f;
            fn_7100074354(RumbleManager(), reinterpret_cast<const UnkRumbleParams*>(&params));
            static CRntString s_name("powerup_jingle");
            UnkMgr_0xf18* music = MusicManager();
            UnkMusicMode mode;
            mode.kind = 0x62;
            fn_7100fd90d8(-1.0f, -1.0f, music, &s_name, 4, &mode, 0, 0, reinterpret_cast<void*>(fn_7100daba2c));
        }
        GiveItem(reinterpret_cast<const CStrId&>(g_unk_71727bc5b0));
    }
}
