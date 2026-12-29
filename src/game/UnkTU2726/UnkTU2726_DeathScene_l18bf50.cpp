// Unit 2726 (gui/scripts/msemenu_ingame.lua): turns the scene into the death scene. It moves the camera back,
// ducks and mutes the sounds, plays the short death timeline, puts the death plane behind the player, makes the
// mirror cube map entity and places it on the player, and fades the environment and the screen.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector4D.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkOneVector3.h"
#include "base/math/UnkZeroVector3.h"
#include "base/reflection.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "base/snd/CSoundSystem.h"
#include "game/CElectricGeneratorComponent.h"
#include "game/CHyperBeamGun.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkFxObjectVtable_ovb0041.h"
#include "game/UnkFxObject_ovb0041.h"
#include "game/UnkGameManager.h"
#include "game/UnkMask.h"
#include "game/UnkModelManager.h"
#include "game/UnkSlots.h"
#include "game/UnkSpawnDefRef_b52.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU0.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2607.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU2739.h"
#include "game/UnkTU341.h"
#include "game/UnkTU344.h"
#include "game/UnkTimelineCalls.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;
using base::global::FilePathStrIdBase;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

struct UnkCubeMapLoader_l7a0428;
struct UnkIngameMenu_l188c2c;
void fn_71007a0068(UnkCubeMapLoader_l7a0428* self, const FilePathStrIdBase* path);
void fn_710079fca8(UnkCubeMapLoader_l7a0428* self, const FilePathStrIdBase* path);
void fn_710079fbe8(UnkCubeMapLoader_l7a0428* self, bool on);
void fn_7100108be8(UnkSoundMgr* self, const u32* mask, f32 time);
void fn_71011a2d94(UnkGameManagerSub_0x608* scenario);

// The death scene's environment preset (built by the unit's static initialiser).
__attribute__((visibility("hidden"))) extern CStrId g_unk_7172a0b850;

struct UnkPlayerView_l18bf50 {
    u8 pad_0x0[0x50];
    struct {
        u8 pad_0x0[0x114];
        bool field_0x114;
        u8 pad_0x115[0x11c - 0x115];
        bool field_0x11c;
    }* model;  // 0x50
};

struct UnkPlayer_l18bf50 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44: the translation column of its matrix
    u8 pad_0x48[0x54 - 0x48];
    f32 y;
    u8 pad_0x58[0x64 - 0x58];
    f32 z;
    u8 pad_0x68[0x228 - 0x68];
    UnkPlayerView_l18bf50* view;  // 0x228
    u8 pad_0x230[0x2e8 - 0x230];
    UnkTimelineComponent* timeline;  // 0x2e8

    CVector3D Position() const { return CVector3D{x, y, z}; }
};
static_assert(__builtin_offsetof(UnkPlayer_l18bf50, timeline) == 0x2e8, "layout");

// The death plane: an effect object with its colour slots.
struct UnkDeathPlane_l18bf50 : UnkFxObject_ovb0041 {
    u8 pad_after[0x160 - sizeof(UnkFxObject_ovb0041)];
    UnkSlots* slots;  // 0x160
};
static_assert(__builtin_offsetof(UnkDeathPlane_l18bf50, slots) == 0x160, "layout");

struct UnkSceneObject_l18bf50 {
    void** vtable;

    void SetPosition(const CVector3D* position, bool flag) {
        reinterpret_cast<void (*)(UnkSceneObject_l18bf50*, const CVector3D*, bool)>(vtable[0xd0 / 8])(this, position,
                                                                                                     flag);
    }
};

struct UnkSceneHandle_l18bf50 : base::RefCounted {
    UnkSceneObject_l18bf50* object;  // 0x10
};

struct UnkDeathMenu_l18bf50 {
    u8 pad_0x0[0x258];
    base::CountedRef cube_map;  // 0x258
    u32 step;                   // 0x260
    f32 time;
    u8 pad_0x268[0x2b0 - 0x268];
    UnkDeathPlane_l18bf50* plane;  // 0x2b0

    UnkSceneObject_l18bf50* CubeMap() const {
        auto* handle = static_cast<UnkSceneHandle_l18bf50*>(cube_map.ptr);
        return handle ? handle->object : nullptr;
    }
};
static_assert(__builtin_offsetof(UnkDeathMenu_l18bf50, plane) == 0x2b0, "layout");

struct UnkEnvManager_l18bf50 {
    u8 pad_0x0[0x28];
    u64 fade;  // 0x28, the first word of the embedded UnkEnvironmentFade
};

inline const UnkMask& UnkMutedNone_ldd6328() {
    static UnkMask s asm("g_unk_7108b6ab30");
    return s;
}
inline const UnkMask& UnkMutedAll_ldd6328() {
    static UnkMask s asm("g_unk_7108b6ab50")(~UnkMutedNone_ldd6328().bits & 0xff);
    return s;
}

static inline void DuckSounds(UnkSoundMgr* sound, UnkMask groups, f32 time) {
    fn_7100108c2c(sound, &groups.bits, 0, time);
}

static inline void UnmuteSounds(UnkSoundMgr* sound, UnkMask groups, f32 time) {
    fn_7100108be8(sound, &groups.bits, time);
}

static inline UnkModelManager* ModelManager() {
    UnkModelManager* manager = g_unk_71726b0cd8;
    if (!manager) {
        manager = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(manager);
        g_unk_71726b0cd8 = manager;
    }
    return manager;
}

static inline void* EnvironmentManager() {
    void* manager = g_unk_7101d47368;
    if (!manager) {
        manager = AllocateObject(0x4c8, 0x3f);
        fn_7100d8ced8(manager);
        g_unk_7101d47368 = manager;
    }
    return manager;
}

static inline UnkCameraCtrl* CurrentCamera() {
    CCameraComponent* holder = fn_7100defcec(g_unk_7101d47310);
    return holder ? fn_71010e2080(holder) : nullptr;
}

// A vector handed to the spawn helper by value.
struct UnkPlacementVector_l18bf50 : base::math::CVector3D {
    UnkPlacementVector_l18bf50(const base::math::CVector3D& v) : base::math::CVector3D(v) {}
    ~UnkPlacementVector_l18bf50() {}
};

static inline const base::math::Vector3* AsVector3(const CVector3D& v) {
    return reinterpret_cast<const base::math::Vector3*>(&v);
}

// Spawns the effect of `path`, running once at full speed.
static inline UnkDeathPlane_l18bf50* Spawn(UnkModelManager* manager, const CFilePathStrId& path,
                                           UnkPlacementVector_l18bf50 position, UnkPlacementVector_l18bf50 rotation,
                                           UnkPlacementVector_l18bf50 scale) {
    auto* fx = static_cast<UnkDeathPlane_l18bf50*>(fn_7100846678(manager, &path, 0, 1));
    if (fx) {
        fx->vtable->set_position(fx, AsVector3(position));
        fx->vtable->set_rotation(fx, AsVector3(rotation));
        fx->vtable->set_scale(fx, AsVector3(scale));
        fn_7100145e94(reinterpret_cast<UnkSwitchObject*>(fx), true);
        fx->vtable->set_loop(fx, false);
        fx->vtable->set_speed(fx, 1.0f);
        fn_71011a9bb4(manager, fx);
    }
    return fx;
}

// `object` when it is a character class, null otherwise.
static inline void* AsCharClass(ReflectedObject* object) {
    if (!object)
        return nullptr;
    return fn_710009d50c(object->refl_GetDynamicClass(), fn_71011abbd4()) ? object : nullptr;
}

// Statics of this TU that aren't reconstructed: padding that puts the descriptors at
// their original offsets in the TU's merged globals (see layout_gap in gen_reflection.py).
namespace {
alignas(8) char unk_statics_0[0x8];
alignas(8) char unk_statics_1[0x8];
alignas(8) char unk_statics_2[0x8];
alignas(8) char unk_statics_3[0x8];
alignas(8) char unk_statics_4[0x8];
alignas(8) char unk_statics_5[0x8];
alignas(8) char unk_statics_6[0x8];
alignas(8) char unk_statics_7[0x8];
alignas(8) char unk_statics_8[0x8];
alignas(8) char unk_statics_9[0x8];
alignas(8) char unk_statics_10[0x8];
alignas(8) char unk_statics_11[0x8];
alignas(8) char unk_statics_12[0x8];
alignas(8) char unk_statics_13[0x8];
alignas(8) char unk_statics_14[0x8];
alignas(8) char unk_statics_15[0x8];
alignas(8) char unk_statics_16[0x8];
alignas(8) char unk_statics_17[0x8];
alignas(8) char unk_statics_18[0x8];
alignas(8) char unk_statics_19[0x8];
alignas(8) char unk_statics_20[0x8];
alignas(8) char unk_statics_21[0x8];
alignas(8) char unk_statics_22[0x8];
alignas(8) char unk_statics_23[0x8];
alignas(8) char unk_statics_24[0x8];
alignas(8) char unk_statics_25[0x8];
alignas(8) char unk_statics_26[0x8];
alignas(8) char unk_statics_27[0x8];
alignas(8) char unk_statics_28[0x8];
alignas(8) char unk_statics_29[0x8];
alignas(8) char unk_statics_30[0x8];
alignas(8) char unk_statics_31[0x8];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's unwritten statics between the duck mask and its guard
void refl_UnkStaticsUse_710118bf50(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = unk_statics_2;
    out[3] = unk_statics_3;
    out[4] = unk_statics_4;
    out[5] = unk_statics_5;
    out[6] = unk_statics_6;
    out[7] = unk_statics_7;
    out[8] = unk_statics_8;
    out[9] = unk_statics_9;
    out[10] = unk_statics_10;
    out[11] = unk_statics_11;
    out[12] = unk_statics_12;
    out[13] = unk_statics_13;
    out[14] = unk_statics_14;
    out[15] = unk_statics_15;
    out[16] = unk_statics_16;
    out[17] = unk_statics_17;
    out[18] = unk_statics_18;
    out[19] = unk_statics_19;
    out[20] = unk_statics_20;
    out[21] = unk_statics_21;
    out[22] = unk_statics_22;
    out[23] = unk_statics_23;
    out[24] = unk_statics_24;
    out[25] = unk_statics_25;
    out[26] = unk_statics_26;
    out[27] = unk_statics_27;
    out[28] = unk_statics_28;
    out[29] = unk_statics_29;
    out[30] = unk_statics_30;
    out[31] = unk_statics_31;
    out[32] = &unk_statics_anchor;
}

// CLEANUP(steering): padding: the unit's unwritten statics between the duck mask and its guard
void fn_710118bf50(UnkIngameMenu_l188c2c* menu) {
    auto* self = reinterpret_cast<UnkDeathMenu_l18bf50*>(menu);
    self->step = 2;
    self->time = 1.5f;

    auto* player = reinterpret_cast<UnkPlayer_l18bf50*>(fn_7100dec788(g_unk_7101d47310));
    CVector3D camera_position = player->Position();
    camera_position.z += 1665.80737f;
    UnkCameraCtrl* camera = CurrentCamera();
    reinterpret_cast<void (*)(UnkCameraCtrl*, const CVector3D*)>(camera->vtable[0xa0 / 8])(camera, &camera_position);

    static const UnkMask s_ducked(0x61);
    DuckSounds(g_unk_7101d4d820, s_ducked, 0.0f);
    UnmuteSounds(g_unk_7101d4d820, UnkMutedAll_ldd6328(), 0.0f);

    if (g_unk_7101d47310->field_0x608) {
        fn_71011a2d94(g_unk_7101d47310->field_0x608);
        auto* model = player->view->model;
        if (model->field_0x11c)
            model->field_0x114 = false;
    }

    {
        UnkTimelineComponent* timeline = player->timeline;
        const u64 action = StringCrc64("death_short", 11);
        const u32 layers = base::global::timeline::AllLayers().bits;
        fn_7100a2cb7c(timeline, &action, &layers, false, -1.0f);
    }

    static CFilePathStrId s_plane_path("actors/characters/samus/fx/death_plane.bcmdl", true);
    self->plane = Spawn(ModelManager(), s_plane_path, player->Position() + CVector3D{0.0f, 0.0f, -300.0f},
                        g_unk_710164779c, g_vector3d_one * 10.0f);
    if (self->plane) {
        base::math::CVector4D black;
        black.x = 0.0f;
        black.y = 0.0f;
        black.z = 0.0f;
        black.w = 1.0f;
        fn_71001c2764(self->plane->slots, 0, 0, &black, 1, true);
    }

    static CStrId s_cube_map_type("cubemap", true);
    static CFilePathStrId s_cube_map_path("actors/lights/cubemap/charclasses/cubemap.bmsad",
                                                                 true);
    UnkSpawnDefRef_b52 def = fn_71011938bc(g_unk_71726a0220, &s_cube_map_type, &s_cube_map_path);
    if (def.ptr) {
        UnkActorDefFactory* factory = g_unk_71726a0220;
        void* object = fn_7101193f88(factory, &static_cast<const CRntString&>(CRntString("cubemapdeath")),
                                     AsCharClass(reinterpret_cast<ReflectedObject*>(def.ptr)),
                                     UnkSpawnFlags_le0014c(0x18c), nullptr);
        if (object) {
            fn_7100232864(static_cast<UnkEntityState*>(object), false);
            if (auto* light = reinterpret_cast<UnkCubeMapLoader_l7a0428*>(fn_7100a7cfc4(object))) {
                static CFilePathStrId s_diffuse("maps/cubemaps/tomoco_mirrordiffusehdr.bctex",
                                                                        true);
                static CFilePathStrId s_specular(
                    "maps/cubemaps/tomoco_mirrorspecularhdr.bctex", true);
                fn_71007a0068(light, &s_diffuse);
                fn_710079fca8(light, &s_specular);
                fn_710079fbe8(light, false);
            }
            self->cube_map.Set(
                reinterpret_cast<base::RefCounted*>(fn_7100232f18(static_cast<UnkPowerUpLifeEntry_b52*>(object))));
        }
    }
    fn_7100232864(reinterpret_cast<UnkEntityState*>(self->CubeMap()), true);
    {
        UnkSceneObject_l18bf50* cube_map = self->CubeMap();
        CVector3D position = player->Position();
        cube_map->SetPosition(&position, false);
    }

    fn_7100d8e32c(static_cast<UnkEnvironmentManager*>(EnvironmentManager()), &g_unk_7172a0b850, true, true);
    auto* environment = static_cast<UnkEnvManager_l18bf50*>(EnvironmentManager());
    fn_7100f98f28(0.0f, 0.0f, reinterpret_cast<UnkEnvironmentFade*>(&environment->fade));

    void* screen = g_unk_7101d47310->field_0x1040;
    if (fn_7101053a0c(screen)) {
        CVector3D black;
        black.x = 0.0f;
        black.y = 0.0f;
        black.z = 0.0f;
        fn_7101053c14(screen, 0.1f, 0.3f, &black, 1.0f);
    }
}
