// CPlayerInfo's unit (tools/tu_map.py unit 2592): plays a hit on the player: mutes and fades sound groups,
// plays the hit animation, spawns the hit effects scaled by distance and strength, and clears the pending
// state. Names and layouts are placeholders.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/math/UnkZeroVector3.h"
#include "base/snd/CSoundSystem.h"
#include "game/CAnimationComponent.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CHyperBeamGun.h"
#include "game/UnkActorPosition.h"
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
#include "base/color/CColor4F.h"
#include "types.h"

using base::color::CColor4F;
using base::global::CFilePathStrId;
using base::global::StringPoolEntry;

struct UnkAudioComponent_ovb0015;
struct UnkSlots;
void fn_710071f634(UnkAudioComponent_ovb0015* self, const u32* groups, s32 level, f32 time);
void fn_7100108be8(UnkSoundMgr* self, const u32* mask, f32 time);
bool fn_71001c2c70(UnkSlots* self, f32 duration, u32 id, u32 kind, const CColor4F* from, const CColor4F* to,
                   u32 mode);

extern const u64 g_unk_710164bf28;
extern const u64 g_unk_710164bf30;
extern const u32 g_unk_71729db954 __attribute__((visibility("hidden")));
extern CFilePathStrId g_unk_71729db980 __attribute__((visibility("hidden")));
extern CFilePathStrId g_unk_71729db9a0 __attribute__((visibility("hidden")));
extern CFilePathStrId g_unk_71729db9a8 __attribute__((visibility("hidden")));

struct UnkAudio_lf0c248 {
    u8 pad_0x0[0x158];
    u32 field_0x158;
};

struct UnkMovement_lf0c248 {
    u8 pad_0x0[0x10c];
    f32 field_0x10c;
};

// The player (and the second actor the game manager tracks), as far as this function reads it.
struct UnkActor_lf0c248 {
    u8 pad_0x0[0x1f0];
    UnkMovement_lf0c248* field_0x1f0;
    u8 pad_0x1f8[0x28];
    UnkActorTarget* field_0x220;
    u8 pad_0x228[0x90];
    UnkAudio_lf0c248* field_0x2b8;
};
static_assert(__builtin_offsetof(UnkActor_lf0c248, field_0x2b8) == 0x2b8, "layout");

struct UnkActorLink_lf0c248 {
    u8 pad_0x0[0x10];
    UnkActor_lf0c248* actor;
};

struct UnkGameManagerView_lf0c248 {
    u8 pad_0x0[0x29a0];
    UnkActorLink_lf0c248* field_0x29a0;
};

// The glow effect (fn_7100846678's object), as far as this function reads it.
struct UnkGlowFx_lf0c248 {
    UnkFxObjectVtable_ovb0041* vtable;
    u8 pad_0x8[0x11d];
    bool field_0x125;
    u8 pad_0x126[0x12];
    f32 field_0x138;
    u8 pad_0x13c[0x24];
    UnkSlots* field_0x160;
};
static_assert(__builtin_offsetof(UnkGlowFx_lf0c248, field_0x160) == 0x160, "layout");

struct UnkModelNode_lf0c248 {
    StringPoolEntry* key;
    u8 pad_0x8[0x18];
    UnkModelNode_lf0c248* next;
};

struct UnkHit_lf0c248 {
    u32 field_0x0;
    f32 field_0x4;
};

struct UnkPlayerInfo_lf0c248 {
    u8 pad_0x0[0x84];
    u32 field_0x84;
    s32 mode;  // 0x88
    u16 field_0x8c;
    bool field_0x8e;
    u8 pad_0x8f[0x189];
    u8 field_0x218[0x30];
    u8 field_0x248[0x30];
};
static_assert(__builtin_offsetof(UnkPlayerInfo_lf0c248, field_0x248) == 0x248, "layout");

static inline UnkActor_lf0c248* OtherActor() {
    UnkActorLink_lf0c248* link = reinterpret_cast<UnkGameManagerView_lf0c248*>(g_unk_7101d47310)->field_0x29a0;
    return link ? link->actor : nullptr;
}

static inline UnkManager* SubAreaManager() {
    UnkManager* m = g_unk_7101d47360;
    if (!m) {
        m = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(m);
        g_unk_7101d47360 = m;
    }
    return m;
}

static inline UnkModelManager* ModelManager() {
    UnkModelManager* m = g_unk_71726b0cd8;
    if (!m) {
        m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return m;
}

// Whether the model manager has loaded the model at `path`.
static inline bool HasModel(UnkModelManager* manager, const CFilePathStrId& path) {
    UnkChainedMap& map = manager->map_a;
    if (map.buckets.count == 0)
        return false;
    UnkMapNode** bucket = &map.buckets.data[path.data->Hash() % map.buckets.capacity];
    if (!bucket)
        return false;
    for (UnkModelNode_lf0c248* node = reinterpret_cast<UnkModelNode_lf0c248*>(*bucket); node; node = node->next) {
        if (node->key == path.data)
            return true;
    }
    return false;
}

// The 0..1 weight of the player's height between 200 and 900.
static inline f32 HeightWeight(UnkPlayer* player) {
    UnkKraidCreatureVec v = fn_7100d7be08(player);
    f32 t = (__builtin_fabsf(v.y) - 200.0f) / 700.0f;
    return t > 0.0f ? (!(t >= 1.0f) ? t : 1.0f) : 0.0f;
}

static inline void StartFx(UnkModelManager* manager, UnkFxObject_ovb0041* fx, const base::math::CVector3D& pos,
                           const base::math::CVector3D& rot, const base::math::CVector3D& scale) {
    fx->vtable->set_position(fx, &pos);
    fx->vtable->set_rotation(fx, &rot);
    fx->vtable->set_scale(fx, &scale);
    fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(fx), true);
    fx->vtable->set_loop(fx, false);
    fx->vtable->set_speed(fx, 1.0f);
    fn_71011a9bb4(manager, fx);
}

void fn_7100f0c248(UnkPlayerInfo_lf0c248* self, UnkHit_lf0c248* hit, f32 strength) {
    UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
    UnkActor* actor = reinterpret_cast<UnkActor*>(player);
    UnkActor_lf0c248* view = reinterpret_cast<UnkActor_lf0c248*>(player);
    fn_7100d7c828(actor, &g_unk_710164bf28, false);
    alignas(8) u32 player_groups;
    if (player && view->field_0x2b8) {
        UnkAudio_lf0c248* audio = view->field_0x2b8;
        audio->field_0x158 = 0;
        player_groups = g_unk_71729db954;
        fn_710071f634(reinterpret_cast<UnkAudioComponent_ovb0015*>(audio), &player_groups, 0, 0.2f);
    }
    alignas(8) u32 mask = 1;
    fn_7100108be8(g_unk_7101d4d820, &mask, 0.2f);
    alignas(8) u32 groups = g_unk_71729db954;
    fn_7100108c2c(g_unk_7101d4d820, &groups, 0, 0.2f);
    u64 anim = self->mode == 2 ? 0x676bf1ad67090543ull : 0x94fe08d74615fef5ull;
    fn_7100d7c94c(actor, &anim);

    if (hit) {
        bool busy = fn_7100eef674(SubAreaManager());
        if (strength >= 0.1f && !busy) {
            f32 scale = view == OtherActor() ? 0.9f : 1.0f;
            if (self->mode == 2) {
                f32 weight = HeightWeight(player);
                f32 size = (scale - 0.6f) * weight + 0.6f;
                UnkActorPosition pos = fn_7100d7b7a8(actor);
                pos.y = hit->field_0x4;
                if (HasModel(ModelManager(), g_unk_71729db9a0)) {
                    UnkModelManager* manager = ModelManager();
                    base::math::CVector3D at(pos.x, pos.y, pos.z);
                    base::math::CVector3D rot(0.0f, 0.0f, 0.0f);
                    base::math::CVector3D scale3(size, size, size);
                    if (UnkFxObject_ovb0041* fx = fn_71003b7db0(manager, &g_unk_71729db9a0, false, true))
                        StartFx(manager, fx, at, rot, scale3);
                }
                if (HasModel(ModelManager(), g_unk_71729db9a8)) {
                    base::math::CVector3D angle = g_unk_710164779c;
                    UnkActor_lf0c248* current = reinterpret_cast<UnkActor_lf0c248*>(fn_7100dec788(g_unk_7101d47310));
                    if (current && current->field_0x1f0 && current->field_0x1f0->field_0x10c < 0.0f)
                        angle.y = 3.14159265f;
                    UnkModelManager* manager = ModelManager();
                    base::math::CVector3D at(pos.x, pos.y, pos.z);
                    base::math::CVector3D rot(angle.x, angle.y, angle.z);
                    base::math::CVector3D one(1.0f, 1.0f, 1.0f);
                    UnkGlowFx_lf0c248* glow =
                        static_cast<UnkGlowFx_lf0c248*>(fn_7100846678(manager, &g_unk_71729db9a8, 0, 1));
                    if (glow) {
                        UnkFxObject_ovb0041* fx = reinterpret_cast<UnkFxObject_ovb0041*>(glow);
                        glow->vtable->set_position(fx, &at);
                        glow->vtable->set_rotation(fx, &rot);
                        glow->vtable->set_scale(fx, &one);
                        fn_7100145e94(reinterpret_cast<UnkSwitchObject*>(glow), true);
                        glow->vtable->set_loop(fx, false);
                        glow->vtable->set_speed(fx, 1.0f);
                        fn_71011a9bb4(manager, fx);
                    }
                    CColor4F from(0.0f, 0.0f, 0.0f, 0.0f);
                    CColor4F to(0.0f, 0.0f, 0.0f, 0.95f);
                    glow->field_0x138 = 0.6f;
                    glow->field_0x125 = true;
                    fn_71001c2c70(glow->field_0x160, 0.6f, 0, 0, &from, &to, 0);
                }
                if (player)
                    fn_7100d7c828(actor, &g_unk_710164bf30, false);
            } else {
                f32 weight = HeightWeight(player);
                f32 size = (scale - 0.6f) * weight + 0.6f;
                UnkActorPosition pos = fn_7100d7b7a8(actor);
                pos.y = hit->field_0x4;
                UnkModelManager* manager = ModelManager();
                base::math::CVector3D at(pos.x, pos.y, pos.z);
                base::math::CVector3D rot(0.0f, 0.0f, 0.0f);
                base::math::CVector3D scale3(size, size, size);
                if (UnkFxObject_ovb0041* fx = fn_71003b7db0(manager, &g_unk_71729db980, false, true))
                    StartFx(manager, fx, at, rot, scale3);
            }
            if (self->mode == 2)
                fn_7100d7c42c(reinterpret_cast<UnkEntityWithSound*>(player), self->field_0x248, hit, nullptr, nullptr);
            else if (self->mode == 1)
                fn_7100d7c42c(reinterpret_cast<UnkEntityWithSound*>(player), self->field_0x218, hit, nullptr, nullptr);
        }
    }

    if (!self->field_0x8e) {
        if (UnkOwner* owner = fn_7100defcd4(g_unk_7101d47310))
            fn_7101178e08(reinterpret_cast<UnkActor_lf0c248*>(owner)->field_0x220, 1, true, true, -1.0f);
        if (UnkActor_lf0c248* other = OtherActor())
            fn_7101178e08(other->field_0x220, 1, true, true, -1.0f);
    }
    self->field_0x84 = 0;
    self->mode = 0;
    self->field_0x8c = 0;
}
