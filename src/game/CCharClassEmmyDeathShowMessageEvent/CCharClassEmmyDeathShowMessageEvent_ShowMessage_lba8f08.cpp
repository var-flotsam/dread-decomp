// CCharClassEmmyDeathShowMessageEvent's unit: picks the scenario id of the E.M.M.I. area the owner's AI component
// belongs to, calls the script's ShowMessage with it, then mutes the sound group, plays the power-up vibration
// and starts the power-up jingle.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/input/UnkRumbleManager.h"
#include "base/math/UnkZeroVector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/snd/CSoundSystem.h"
#include "game/CBossAIComponent.h"
#include "game/UnkHandle.h"
#include "game/UnkMask.h"
#include "game/UnkMusicMode.h"
#include "game/UnkTU0.h"
#include "game/UnkTU23.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;
using base::global::StringPool;
using base::global::StringPoolEntry;
using base::input::UnkRumbleManager;

struct UnkRumbleParams;
__attribute__((visibility("hidden"))) void fn_7100ba96e4();

extern CStrId g_unk_717276d700 __attribute__((visibility("hidden")));
extern CStrId g_unk_717276d708 __attribute__((visibility("hidden")));
extern CStrId g_unk_717276d710 __attribute__((visibility("hidden")));
extern CStrId g_unk_717276d718 __attribute__((visibility("hidden")));
extern CStrId g_unk_717276d720 __attribute__((visibility("hidden")));
extern CStrId g_unk_717276d728 __attribute__((visibility("hidden")));

static inline UnkRumbleManager* RumbleManager() {
    if (!g_unk_7101d47348) {
        UnkRumbleManager* m = static_cast<UnkRumbleManager*>(AllocateObject(sizeof(UnkRumbleManager), 0x3f));
        fn_71000733e4(m);
        g_unk_7101d47348 = m;
    }
    return g_unk_7101d47348;
}

static inline void* MusicManager() {
    void* manager = g_unk_71726bc560;
    if (!manager) {
        manager = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(manager);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(manager);
    }
    return manager;
}

struct UnkRumbleWords_lba8f08 {
    u32 x, y, z;
};

// What a rumble is played from (0x48 bytes), with its defaults.
struct UnkRumbleParams_lba8f08 {
    CFilePathStrId path;
    u64 field_0x8;
    s32 field_0x10;
    UnkRumbleWords_lba8f08 field_0x14;
    u64 field_0x20;
    f32 field_0x28;
    f32 field_0x2c;
    f32 field_0x30;
    f32 field_0x34;
    f32 field_0x38;
    f32 field_0x3c;
    u16 field_0x40;

    UnkRumbleParams_lba8f08()
        : path(g_empty_file_path_id), field_0x8(0), field_0x10(0x7fffffff),
          field_0x14(reinterpret_cast<const UnkRumbleWords_lba8f08&>(g_unk_710164779c)), field_0x20(0),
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

struct UnkReflObj_lba8f08 {
    virtual const base::reflection::CType* vf_0x0();
};

struct UnkEmmyAI_lba8f08 : UnkReflObj_lba8f08 {
    u8 pad_0x8[8];
    UnkReflObj_lba8f08* field_0x10;
};

struct UnkCharClassEmmyAI_lba8f08 : UnkReflObj_lba8f08 {
    u8 pad_0x8[0x600];
    CStrId field_0x608;
};

struct UnkOwner_lba8f08 {
    u8 pad_0x0[0x240];
    UnkReflObj_lba8f08* component;  // 0x240
};

struct UnkEventArg_lba8f08 {
    UnkOwner_lba8f08* owner;
};

struct UnkEvent_lba8f08 {
    void* vtable;
    u8 pad_0x8[8];
    CStrId field_0x10;
};

template <const base::reflection::CClass* (*Getter)()>
static inline bool ComponentIs(UnkEventArg_lba8f08* arg) {
    UnkReflObj_lba8f08* c = arg->owner->component;
    return c && fn_710009d50c(c->vf_0x0(), reinterpret_cast<const base::reflection::CType*>(Getter()));
}

template <const base::reflection::CClass* (*Getter)()>
static inline bool ObjIs(UnkReflObj_lba8f08* o) {
    return fn_710009d50c(o->vf_0x0(), reinterpret_cast<const base::reflection::CType*>(Getter()));
}

void fn_7100ba8f08(UnkEvent_lba8f08* self, UnkEventArg_lba8f08* arg) {
    CStrId owner_id;
    const CStrId* area = nullptr;
    bool last = false;
    if (ComponentIs<fn_71004f00b4>(arg)) {
        area = &g_unk_717276d700;
    } else if (ComponentIs<fn_71004f904c>(arg)) {
        area = &g_unk_717276d708;
    } else if (ComponentIs<fn_71004f6ddc>(arg)) {
        area = &g_unk_717276d710;
    } else if (ComponentIs<fn_71004f275c>(arg)) {
        area = &g_unk_717276d718;
    } else if (ComponentIs<fn_71004fe8ec>(arg)) {
        area = &g_unk_717276d720;
    } else if (ComponentIs<fn_710050418c>(arg)) {
        area = &g_unk_717276d728;
        last = true;
    } else if (ComponentIs<fn_71004fa488>(arg)) {
        fn_7100000790("Scenario.EmmyAbilityObtained_ShowMessageOmegaCannonTurnOff", g_empty_text);
    }
    if (UnkReflObj_lba8f08* c = arg->owner->component) {
        if (ObjIs<fn_710053b934>(c)) {
            if (UnkReflObj_lba8f08* ai = static_cast<UnkEmmyAI_lba8f08*>(c)->field_0x10) {
                if (ObjIs<fn_710051e010>(ai))
                    owner_id = static_cast<UnkCharClassEmmyAI_lba8f08*>(ai)->field_0x608;
            }
        }
    }
    if (area) {
        fn_7100000790("Scenario.EmmyAbilityObtained_ShowMessage", "sssb", area->Text(), self->field_0x10.Text(),
                      owner_id.Text(), last);
        void* music = MusicManager();
        fn_7100fd7b44(static_cast<UnkMusicMgr_b0019*>(music), UnkMask(4), UnkMaskOf<UnkMusicMaskTag>::All(), 1.0f);
        fn_7100108b34(g_unk_7101d4d820, 5, true, 0.2f);
        alignas(8) u32 mask = 0x20;
        fn_7100108464(reinterpret_cast<UnkSoundSystemMasks_ovb0074*>(g_unk_7101d4d820), true, &mask);
        static CFilePathStrId s_path("streams/music/s_jingle_powerupget.bnvib", true);
        UnkRumbleParams_lba8f08 params;
        params.SetPath(s_path);
        params.field_0x10 = 4;
        params.field_0x28 = 1.0f;
        params.field_0x34 = 0.1f;
        fn_7100074354(RumbleManager(), reinterpret_cast<const UnkRumbleParams*>(&params));
        static CRntString s_name("powerup_jingle");
        void* jingle_music = MusicManager();
        UnkMusicMode mode;
        mode.kind = 0x62;
        fn_7100fd90d8(-1.0f, -1.0f, jingle_music, &s_name, 4, &mode, 0, 0, reinterpret_cast<void*>(fn_7100ba96e4));
    }
}
