// CPlayerInfo's unit (tools/tu_map.py unit 2592): fn_7100f0c248 ends the pending state: it mutes and fades the
// sound groups and, when it has a position, plays the mode's effects and sound there, sized by the player's
// vertical speed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "base/global/CFilePathStrId.h"
#include "base/math/CVector.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "base/snd/CSoundSystem.h"
#include "base/snd/SoundHandle.h"
#include "game/CAnimationComponent.h"
#include "game/CAudioComponent.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CHyperBeamGun.h"
#include "game/CPlayerInfo.h"
#include "game/UnkActorPosition.h"
#include "game/UnkFlags_7101176ea8.h"
#include "game/UnkFxObjectVtable_ovb0041.h"
#include "game/UnkFxObject_ovb0041.h"
#include "game/UnkGameManager.h"
#include "game/UnkKraidCreatureVec.h"
#include "game/UnkModelManager.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU0.h"
#include "game/UnkTU134.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2739.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

using base::color::CColor4F;
using base::global::CFilePathStrId;
using base::global::StringPoolEntry;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkSlots;
void fn_7100108be8(UnkSoundMgr* self, const u32* mask, f32 time);
bool fn_71001c2c70(UnkSlots* self, f32 duration, u32 id, u32 kind, const CColor4F* from, const CColor4F* to, u32 mode);

extern const u64 g_unk_710164bf28;
extern const u64 g_unk_710164bf30;
extern u32 g_unk_71729db954 __attribute__((visibility("hidden")));             // the sound groups to fade
extern const CFilePathStrId g_unk_71729db980 __attribute__((visibility("hidden")));  // the ordinary effect
extern const CFilePathStrId g_unk_71729db9a0 __attribute__((visibility("hidden")));  // mode 2's effect
extern const CFilePathStrId g_unk_71729db9a8 __attribute__((visibility("hidden")));  // mode 2's glow

struct UnkAudio_lf0c248 {
    u8 pad_0x0[0x158];
    u32 field_0x158;
};

struct UnkMovement_lf0c248 {
    u8 pad_0x0[0x10c];
    f32 field_0x10c;
};

// The player, and the second actor that the game manager tracks.
struct UnkActor_lf0c248 {
    u8 pad_0x0[0x1f0];
    UnkMovement_lf0c248* movement;  // 0x1f0
    u8 pad_0x1f8[0x28];
    UnkActorTarget* target;  // 0x220
    u8 pad_0x228[0x90];
    UnkAudio_lf0c248* audio;  // 0x2b8
};
static_assert(__builtin_offsetof(UnkActor_lf0c248, audio) == 0x2b8, "layout");

struct UnkActorLink_lf0c248 {
    u8 pad_0x0[0x10];
    UnkPlayer* actor;
};

struct UnkGameManagerView_lf0c248 {
    u8 pad_0x0[0x29a0];
    UnkActorLink_lf0c248* other;
};

// The glow effect (fn_7100846678's object).
struct UnkGlowFx_lf0c248 {
    UnkFxObjectVtable_ovb0041* vtable;
    u8 pad_0x8[0x11d];
    bool field_0x125;
    u8 pad_0x126[0x12];
    f32 field_0x138;
    u8 pad_0x13c[0x24];
    UnkSlots* slots;  // 0x160
};
static_assert(__builtin_offsetof(UnkGlowFx_lf0c248, slots) == 0x160, "layout");

// A loaded model's node in the model manager's map.
struct UnkModelNode_lf0c248 {
    const StringPoolEntry* key;
    u8 pad_0x8[0x18];
    UnkModelNode_lf0c248* next;
};

struct UnkSoundRecord_lf0c248 {
    u8 pad_0x0[0x30];
};

struct UnkPlayerInfo_lf0c248 {
    u8 pad_0x0[0x84];
    u32 field_0x84;
    u32 mode;  // 0x88
    bool field_0x8c;
    bool field_0x8d;
    bool field_0x8e;
    u8 pad_0x8f[0x189];
    UnkSoundRecord_lf0c248 sound1;  // 0x218
    UnkSoundRecord_lf0c248 sound2;  // 0x248
};
static_assert(__builtin_offsetof(UnkPlayerInfo_lf0c248, sound2) == 0x248, "layout");

// The player's sound call (src/game/CEntity_2.cpp), as called here: with flags last.
using UnkPlayAtFn_lf0c248 = base::snd::SoundHandle (*)(UnkEntityWithSound*, const UnkSoundRecord_lf0c248*,
                                                       const CVector3D*, void*, u32);

static inline UnkActor_lf0c248* View(UnkPlayer* player) {
    return reinterpret_cast<UnkActor_lf0c248*>(player);
}

static inline UnkPlayer* OtherActor() {
    UnkActorLink_lf0c248* link = reinterpret_cast<UnkGameManagerView_lf0c248*>(g_unk_7101d47310)->other;
    return link ? link->actor : nullptr;
}

static inline UnkManager* SubAreaManager() {
    if (!g_unk_7101d47360) {
        UnkManager* m = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(m);
        g_unk_7101d47360 = m;
    }
    return g_unk_7101d47360;
}

static inline UnkModelManager* ModelManager() {
    if (!g_unk_71726b0cd8) {
        UnkModelManager* m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return g_unk_71726b0cd8;
}

static inline void FadeActorGroups(UnkAudio_lf0c248* audio, UnkFlags_7101176ea8 groups, s32 level, f32 time) {
    fn_710071f634(reinterpret_cast<UnkAudioComponent_ovb0015*>(audio), &groups.value, level, time);
}

static inline void MuteGroups(UnkSoundMgr* sound, UnkFlags_7101176ea8 groups, f32 time) {
    fn_7100108be8(sound, &groups.value, time);
}

static inline void FadeGroups(UnkSoundMgr* sound, UnkFlags_7101176ea8 groups, u32 level, f32 time) {
    fn_7100108c2c(sound, &groups.value, level, time);
}

// Whether the model at `path` is loaded.
static inline bool HasModel(UnkModelManager* manager, const CFilePathStrId& path) {
    UnkChainedMap& map = manager->map_a;
    if (!map.buckets.count)
        return false;
    const StringPoolEntry* key = path.data;
    UnkMapNode** bucket = key->Hash() % map.buckets.capacity + map.buckets.data;
    if (!bucket)
        return false;
    for (UnkModelNode_lf0c248* node = reinterpret_cast<UnkModelNode_lf0c248*>(*bucket); node; node = node->next) {
        if (node->key == key)
            return true;
    }
    return false;
}

// Plays an effect once at the given placement.
static inline void PlayFx(UnkModelManager* manager, const CFilePathStrId& path, Vector3 position, Vector3 rotation,
                          Vector3 scale, u32 request) {
    if (UnkFxObject_ovb0041* fx = fn_71003b7db0(manager, &path, 0, request)) {
        fx->vtable->set_position(fx, &position);
        fx->vtable->set_rotation(fx, &rotation);
        fx->vtable->set_scale(fx, &scale);
        fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(fx), true);
        fx->vtable->set_loop(fx, false);
        fx->vtable->set_speed(fx, 1.0f);
        fn_71011a9bb4(manager, fx);
    }
}

// The same with the glow's own loader; returns the glow.
static inline UnkGlowFx_lf0c248* PlayGlow(UnkModelManager* manager, const CFilePathStrId& path, Vector3 position,
                                          Vector3 rotation, Vector3 scale) {
    UnkFxObject_ovb0041* fx = static_cast<UnkFxObject_ovb0041*>(fn_7100846678(manager, &path, 0, 1));
    if (fx) {
        fx->vtable->set_position(fx, &position);
        fx->vtable->set_rotation(fx, &rotation);
        fx->vtable->set_scale(fx, &scale);
        fn_7100145e94(reinterpret_cast<UnkSwitchObject*>(fx), true);
        fx->vtable->set_loop(fx, false);
        fx->vtable->set_speed(fx, 1.0f);
        fn_71011a9bb4(manager, fx);
    }
    return reinterpret_cast<UnkGlowFx_lf0c248*>(fx);
}

// 0 up to a vertical speed of 200, 1 from 900.
static inline f32 SpeedWeight(f32 speed) {
    f32 t = (__builtin_fabsf(speed) - 200.0f) / 700.0f;
    return t <= 0.0f ? 0.0f : (!(t >= 1.0f) ? t : 1.0f);
}

// fn_7100d7b7a8's position, taken as three floats.
static inline Vector3 PositionOf(UnkPlayer* player) {
    return reinterpret_cast<Vector3 (*)(UnkPlayer*)>(&fn_7100d7b7a8)(player);
}

static inline void PlaySoundAt(UnkPlayer* player, const UnkSoundRecord_lf0c248* sound, const CVector3D* pos) {
    reinterpret_cast<UnkPlayAtFn_lf0c248>(&fn_7100d7c42c)(reinterpret_cast<UnkEntityWithSound*>(player), sound, pos,
                                                          nullptr, 0);
}

void fn_7100f0c248(UnkPlayerInfo_ovb0071* info, const CVector3D* pos, f32 time) {
    UnkPlayerInfo_lf0c248* self = reinterpret_cast<UnkPlayerInfo_lf0c248*>(info);
    UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
    UnkActor* actor = reinterpret_cast<UnkActor*>(player);
    fn_7100d7c828(actor, &g_unk_710164bf28, false);
    if (player && View(player)->audio) {
        UnkAudio_lf0c248* audio = View(player)->audio;
        audio->field_0x158 = 0;
        FadeActorGroups(audio, g_unk_71729db954, 0, 0.2f);
    }
    MuteGroups(g_unk_7101d4d820, 1, 0.2f);
    FadeGroups(g_unk_7101d4d820, g_unk_71729db954, 0, 0.2f);
    {
        u64 key = self->mode == 2 ? 0x676bf1ad67090543 : 0x94fe08d74615fef5;
        fn_7100d7c94c(actor, &key);
    }

    if (pos) {
        bool busy = fn_7100eef674(SubAreaManager());
        if (time >= 0.1f && !busy) {
            UnkPlayer* other = OtherActor();
            u32 mode = self->mode;
            f32 max_size = player == other ? 0.9f : 1.0f;
            if (mode == 2) {
                f32 speed = fn_7100d7be08(player).y;
                f32 size = (max_size - 0.6f) * SpeedWeight(speed) + 0.6f;
                Vector3 at = PositionOf(player);
                at.y = pos->y;
                if (HasModel(ModelManager(), g_unk_71729db9a0)) {
                    PlayFx(ModelManager(), g_unk_71729db9a0, Vector3(at.x, at.y, at.z), Vector3(0.0f, 0.0f, 0.0f),
                           Vector3(size, size, size), 1);
                }
                if (HasModel(ModelManager(), g_unk_71729db9a8)) {
                    // Turned round when the player faces left.
                    Vector3 rotation = reinterpret_cast<const Vector3&>(g_unk_710164779c);
                    UnkActor_lf0c248* current = View(fn_7100dec788(g_unk_7101d47310));
                    if (current && current->movement && current->movement->field_0x10c < 0.0f)
                        rotation.y = 3.14159265f;
                    UnkGlowFx_lf0c248* glow = PlayGlow(ModelManager(), g_unk_71729db9a8, Vector3(at.x, at.y, at.z),
                                                       rotation, Vector3(1.0f, 1.0f, 1.0f));
                    CColor4F from(0.0f, 0.0f, 0.0f, 0.0f);
                    CColor4F to(0.0f, 0.0f, 0.0f, 0.95f);
                    glow->field_0x138 = 0.6f;
                    glow->field_0x125 = true;
                    fn_71001c2c70(glow->slots, 0.6f, 0, 0, &from, &to, 0);
                }
                if (player)
                    fn_7100d7c828(actor, &g_unk_710164bf30, false);
            } else {
                f32 speed = fn_7100d7be08(player).y;
                f32 size = (max_size - 0.6f) * SpeedWeight(speed) + 0.6f;
                Vector3 at = PositionOf(player);
                at.y = pos->y;
                PlayFx(ModelManager(), g_unk_71729db980, Vector3(at.x, at.y, at.z), Vector3(0.0f, 0.0f, 0.0f),
                       Vector3(size, size, size), 2);
            }
            switch (self->mode) {
            case 1:
                PlaySoundAt(player, &self->sound1, pos);
                break;
            case 2:
                PlaySoundAt(player, &self->sound2, pos);
                break;
            }
        }
    }

    if (!self->field_0x8e) {
        if (UnkOwner* owner = fn_7100defcd4(g_unk_7101d47310))
            fn_7101178e08(reinterpret_cast<UnkActor_lf0c248*>(owner)->target, 1, true, true, -1.0f);
        if (UnkPlayer* other = OtherActor())
            fn_7101178e08(View(other)->target, 1, true, true, -1.0f);
    }
    self->mode = 0;
    self->field_0x8c = false;
    self->field_0x8d = false;
    self->field_0x84 = 0;
}
