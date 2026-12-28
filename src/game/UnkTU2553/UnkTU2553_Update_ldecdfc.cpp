// CGameManager's unit: the game manager's frame update. It steps every manager in turn; while the game's mode is
// paused or is the editor only the mode and the player seen through a debug camera move.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkTimedCurve.h"
#include "base/global/CRntString.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/input/UnkRumbleManager.h"
#include "base/math/IsNear.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkReflCast.h"
#include "base/snd/CSoundSystem.h"
#include "game/CAccessPointCommanderComponent.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CBossAIComponent.h"
#include "game/CHydrogigaAIComponent.h"
#include "game/CLiquidSimulationComponent.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkModelManager.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1643.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2530.h"
#include "game/UnkTU2547.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2562.h"
#include "game/UnkTU2615.h"
#include "game/UnkTU2669.h"
#include "game/UnkTU2728.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU2768.h"
#include "game/UnkTU315.h"
#include "game/UnkTU365.h"
#include "game/UnkTU426.h"
#include "game/UnkTU99.h"
#include "game/UnkXformNode.h"
#include "game/sound/CMusicManager.h"
#include "reflected/CFreeCameraCtrl.h"
#include "reflected/CPhotoModeCameraCtrl.h"
#include "types.h"

using base::global::CRntString;
using base::math::Vector3;

// The managers' steps.
struct UnkOwner_ldee000;
struct UnkAIManager_da92b0;
struct UnkObserverById_ovb0055;
struct UnkTimerF_7101192944;
struct UnkHearingSource_b49;
struct UnkFrameTimer;
struct UnkGameManagerFade;
struct UnkLiquidBatch_da2100;
struct UnkTU2506World_ld4787c;
struct UnkScreenFade_01053aa4;
struct UnkTimedTint;
struct UnkGuiManager_71011b3840;

void fn_7100ded93c(UnkGameManager* self);
void fn_7100dee000(UnkOwner_ldee000* self);
void fn_7100dc8e04(UnkModeFlags* self, f32 dt);
char* fn_71011a3e9c(char* p0, u32 p1);
void fn_7100d8bbac(void* self, UnkSmallFunction_b205* f, f32 value);
void fn_7100da92b0(UnkAIManager_da92b0* self, f32 dt);
void fn_7100ca6e64(UnkObserverById_ovb0055* self, f32 dt);
void fn_7100e2c4e4(void* self_, f32 dt);
f32 fn_7101192944(UnkTimerF_7101192944* self, f32 dt);
void fn_7100fb8b60(void* self, f32 dt);
void fn_7100ddb6f4(UnkDoorRegistry_b61* self, f32 dt);
void fn_7100f04434(UnkHearingSource_b49* self, f32 dt);
f32 fn_7100081020(UnkFrameTimer* timer);
void fn_7100df6688(UnkGameManagerFade* self);
void fn_7100da2100(UnkLiquidBatch_da2100* self, f32 dt);
void fn_7100decc8c(UnkGameManager* self);
void fn_7100d4787c(UnkTU2506World_ld4787c* self, f32 dt);
void fn_7100d5c864(void* self, f32 dt);
void fn_71011a3e30(void* self, f32 dt);
bool fn_71011b7504(char* p0);
u32 fn_7100219780(UnkRenderManager* self);
u32 fn_7100219744(UnkRenderManager* self);
char* fn_71002197bc(char* p0, u32 p1, u32 p2, char* p3, u32 p4, char* p5, u32 p6, u32 p7);
void fn_7101053aa4(f32 dt, UnkScreenFade_01053aa4* self);
void fn_7100c9c014(UnkTimedTint* self, f32 dt);
void fn_7101062004(char* p0, f32 f0);
void fn_71011b3840(UnkGuiManager_71011b3840* self, f32 dt);
struct UnkPruneOwner_l1a97ec;
void fn_71011a97ec(UnkPruneOwner_l1a97ec* self, f32 dt);
void fn_7100dee270(UnkGameManager* manager);
void fn_7100dee37c(char* p0);
void fn_71002f72b0(UnkResourceManager* self);
void fn_71012032f4(UnkUserDataOwner* self, f32 dt);
void fn_710109e26c(UnkScriptManager_ovb0085* self, f32 dt);
struct UnkMinimapManager_e9336c;
void fn_7100e8fe8c(UnkMinimapManager_e9336c* self, f32 dt);

// The game's mode.
struct UnkMode_ldecdfc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(f32 dt);
    virtual void vf_0x18(f32 dt);
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual bool vf_0x60();
    virtual bool vf_0x68();

    CRntString name;  // 0x8
};

// A display object of the GUI.
struct UnkDisplayObject_ldecdfc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58(f32 dt);

    u8 pad_0x8[0xb4 - 0x8];
    bool visible;  // 0xb4
    u8 pad_0xb5[0x187 - 0xb5];
    bool queued_for_update;  // 0x187
};
static_assert(__builtin_offsetof(UnkDisplayObject_ldecdfc, queued_for_update) == 0x187, "layout");

// The entity whose transform the rumble is heard at.
struct UnkListener_ldecdfc {
    u8 pad_0x0[0x38];
    Transform xform;
};

// A counted reference to an object.
template <class T>
struct UnkRef_ldecdfc {
    u8 pad_0x0[0x10];
    T* object;
};

struct UnkScenario_ldecdfc {
    u8 pad_0x0[0x820];
    void* collision;
};

// The game manager's members the update uses.
struct UnkGameManagerUpdate_ldecdfc {
    u8 pad_0x0[0x498];
    UnkMode_ldecdfc* mode;
    u8 pad_0x4a0[0x10];
    bool field_0x4b0;
    u8 pad_0x4b1[0x608 - 0x4b1];
    UnkScenario_ldecdfc* scenario;
    u8 pad_0x610[0x40];
    UnkTimedCurve curve;  // 0x650: the time scale's
    u8 pad_0x69c[0x6a4 - 0x650 - sizeof(UnkTimedCurve)];
    f32 time_scale;
    u8 pad_0x6a8[0x4];
    f32 restore_delay;     // 0x6ac
    f32 restore_duration;  // 0x6b0
    u8 pad_0x6b4[0x1028 - 0x6b4];
    u8 tint[0x18];       // 0x1028
    u8 fade[0x38];       // 0x1040
    u8 second_fade[0x30];  // 0x1078
    char* field_0x10a8;
    u8 pad_0x10b0[0x1a58 - 0x10b0];
    bool stopped;  // 0x1a58
    u8 pad_0x1a59[0x1aec - 0x1a59];
    f32 cutscene_fade;  // 0x1aec
    u8 pad_0x1af0[0x8];
    void* observer;  // 0x1af8
    u8 hearing[0x2228 - 0x1b00];
    void* minimap;  // 0x2228
    u8 pad_0x2230[0x28];
    UnkRef_ldecdfc<UnkDisplayObject_ldecdfc>* field_0x2258;
    UnkRef_ldecdfc<UnkDisplayObject_ldecdfc>* field_0x2260;
    UnkRef_ldecdfc<UnkDisplayObject_ldecdfc>* field_0x2268;
    UnkRef_ldecdfc<UnkDisplayObject_ldecdfc>* field_0x2270;
    u8 pad_0x2278[0xc];
    u32 frame;  // 0x2284
    u8 pad_0x2288[0x231c - 0x2288];
    bool restore_volume;   // 0x231c
    bool volume_restored;  // 0x231d
    u8 pad_0x231e[0x2444 - 0x231e];
    f32 game_time;    // 0x2444
    f32 field_0x2448;
    u8 pad_0x244c[0x2848 - 0x244c];
    u8 entities[0x29b8 - 0x2848];
    UnkRef_ldecdfc<UnkListener_ldecdfc>* listener;  // 0x29b8

    bool IsPaused() { return mode && mode->vf_0x68(); }
    bool IsMode(const char* name) { return mode && CRntString_EqualsCString(&mode->name, name); }
};
static_assert(__builtin_offsetof(UnkGameManagerUpdate_ldecdfc, scenario) == 0x608, "layout");
static_assert(__builtin_offsetof(UnkGameManagerUpdate_ldecdfc, restore_delay) == 0x6ac, "layout");
static_assert(__builtin_offsetof(UnkGameManagerUpdate_ldecdfc, field_0x10a8) == 0x10a8, "layout");
static_assert(__builtin_offsetof(UnkGameManagerUpdate_ldecdfc, observer) == 0x1af8, "layout");
static_assert(__builtin_offsetof(UnkGameManagerUpdate_ldecdfc, frame) == 0x2284, "layout");
static_assert(__builtin_offsetof(UnkGameManagerUpdate_ldecdfc, listener) == 0x29b8, "layout");

struct UnkRenderManagerPause_ldecdfc {
    u8 pad_0x0[0x269];
    bool paused;

    void SetPaused(bool value) { paused = value; }
};

struct UnkSoundVolume_ldecdfc {
    u8 pad_0x0[0x8];
    u8 ramps[0x194];
    f32 volume;  // 0x19c
};
static_assert(__builtin_offsetof(UnkSoundVolume_ldecdfc, volume) == 0x19c, "layout");

struct UnkSoundTunable_ldecdfc {
    u8 pad_0x0[0x28];
    f32 volume;
};

struct UnkRumbleListener_ldecdfc {
    u8 pad_0x0[0x21e8];
    Vector3 position;
    u8 pad_0x21f4[0x2208 - 0x21f4];
    bool moved;  // 0x2208

    void SetPosition(const Vector3& value) {
        if (UNK_CHANGED(position.x, value.x) || UNK_CHANGED(position.y, value.y) ||
            UNK_CHANGED(position.z, value.z)) {
            position = value;
            moved = true;
        }
    }
};
static_assert(__builtin_offsetof(UnkRumbleListener_ldecdfc, moved) == 0x2208, "layout");

// The music manager; its slot 0x10 steps it.
struct UnkMusicManager_ldecdfc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(f32 dt);
};

// The sound manager's slot 0x28 steps it.
struct UnkSounds_ldecdfc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28(f32 dt);
};

// The callback fn_7100dec38c hands every entity to (as src/game/UnkTU2553/UnkTU2553_Manager_ovb0205.cpp has it).
struct UnkCallableBase_b205 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void Destroy();
    virtual void DestroyDeallocate();
};
struct UnkSmallFunction_b205 {
    struct Callable {
        char* vtable;
        u64 a;
        u64 b;
    };
    union {
        Callable buf;
        u8 raw[0x20];
    };
    UnkCallableBase_b205* target;
    u64 field_0x28;
    ~UnkSmallFunction_b205() {
        if (reinterpret_cast<void*>(this) == reinterpret_cast<void*>(target))
            target->Destroy();
        else if (target)
            target->DestroyDeallocate();
    }
};

// The manager, created on first use.
template <u64 Size, class T, class C>
static inline T* Singleton(T*& instance, void (*ctor)(C*)) {
    if (!instance) {
        T* object = static_cast<T*>(AllocateObject(Size, 0x3f));
        ctor(reinterpret_cast<C*>(object));
        instance = object;
    }
    return instance;
}

static inline base::input::UnkRumbleManager* RumbleManager() {
    return Singleton<0x2210>(g_unk_7101d47348, fn_71000733e4);
}

static inline UnkFrameTimer* FrameTimer() {
    return reinterpret_cast<UnkFrameTimer*>(g_unk_7101d47328);
}

// Moves the curve on by the frame's time and returns its value there.
static inline f32 StepCurve(UnkFrameTimer* timer, UnkTimedCurve* curve) {
    return fn_71000763c0(fn_7100081020(timer), curve);
}

// A set of channels, handed over by value.
struct alignas(8) UnkChannels_ldecdfc {
    u32 bits;

    explicit UnkChannels_ldecdfc(u32 bits) : bits(bits) {}
    UnkChannels_ldecdfc(const UnkChannels_ldecdfc& other) : bits(other.bits) {}
};

static inline void EnableSounds(UnkSoundMgr* sounds, UnkChannels_ldecdfc channels) {
    fn_7100108464(reinterpret_cast<UnkSoundSystemMasks_ovb0074*>(sounds), true, &channels.bits);
}

static inline void SetVolume(UnkSoundVolume_ldecdfc* sounds, s32 channel, f32 volume, f32 duration) {
    fn_71000fbe1c(reinterpret_cast<UnkRampTable*>(sounds->ramps), channel, volume, duration);
}

static inline void EnableRumble(base::input::UnkRumbleManager* rumble, UnkChannels_ldecdfc channels) {
    fn_7100075020(reinterpret_cast<UnkTunableRumbleManager_b0068*>(rumble), true, &channels.bits);
}

// `from` moved the fraction `t` of the way to `to`.
static inline f32 Interpolate(f32 from, f32 to, f32 t) {
    if (t >= 1.0f)
        return to;
    if (t < 0.0f)
        return from;
    f32 kept = (1.0f - t) * from;
    return to * t + kept;
}

static inline void UpdateObject(UnkRef_ldecdfc<UnkDisplayObject_ldecdfc>* ref, f32 dt) {
    if (ref && ref->object && ref->object->visible && !ref->object->queued_for_update)
        ref->object->vf_0x58(dt);
}

// `camera` when its class is `type`, else null.
static inline UnkCameraCtrl* CameraOfKind(UnkCameraCtrl* camera, const base::reflection::CClass* (*type)()) {
    if (!camera)
        return nullptr;
    return fn_710009d50c(camera->vf_0x0(), type()) ? camera : nullptr;
}

// What holds the player's camera.
static inline CCameraComponent* CameraHolder(UnkGameManagerCameraEntity* player) {
    return player ? player->field_0x248 : nullptr;
}

// The holder's camera when it is the free one, else null.
static inline UnkCameraCtrl* FreeCamera(CCameraComponent* holder) {
    return holder ? CameraOfKind(fn_71010e2080(holder), CFreeCameraCtrl::refl_GetClass) : nullptr;
}

static inline bool IsPhotoMode(CCameraComponent* holder) {
    return holder && CameraOfKind(fn_71010e2080(holder), CPhotoModeCameraCtrl::refl_GetClass);
}

// Steps the player at the unscaled time.
static inline void UpdatePlayer(UnkGameManagerUpdate_ldecdfc* self, UnkGameManagerCameraEntity* player, f32 dt) {
    fn_7100d7b068(dt / self->time_scale, reinterpret_cast<UnkEntityUpd_b0220*>(player), false);
    fn_7100d7b1c0(player, false, dt / self->time_scale);
}

static inline void DrawText(UnkRenderManager* render, s32 x, s32 y, const char* text, const Vector3& color) {
    fn_71002197bc(reinterpret_cast<char*>(render), x, y, const_cast<char*>(text), 0,
                  reinterpret_cast<char*>(const_cast<Vector3*>(&color)), 1, 0);
}

static inline void DrawPaused() {
    s32 height = fn_7100219780(g_unk_7101d47300);
    s32 width = fn_7100219744(g_unk_7101d47300);
    DrawText(g_unk_7101d47300, width / 2, height / 2, "PAUSED", Vector3(1.0f, 1.0f, 1.0f));
}

void fn_7100decdfc(UnkGameManager* manager, f32 dt) {
    auto* self = reinterpret_cast<UnkGameManagerUpdate_ldecdfc*>(manager);

    if (self->restore_volume && !self->volume_restored &&
        IsNear(reinterpret_cast<UnkSoundVolume_ldecdfc*>(g_unk_7101d4d820)->volume, 0.0f)) {
        self->volume_restored = true;
        EnableSounds(g_unk_7101d4d820, UnkChannels_ldecdfc(1));
        SetVolume(reinterpret_cast<UnkSoundVolume_ldecdfc*>(g_unk_7101d4d820), 0,
                  reinterpret_cast<UnkSoundTunable_ldecdfc*>(&g_tunable_sound_system_atk)->volume, 0.0f);
        EnableRumble(RumbleManager(), UnkChannels_ldecdfc(9));
    }

    if (self->stopped)
        return;

    fn_7100ded93c(manager);
    reinterpret_cast<UnkRenderManagerPause_ldecdfc*>(g_unk_7101d47300)->SetPaused(self->IsPaused());
    fn_7100dee000(reinterpret_cast<UnkOwner_ldee000*>(manager));

    f32 target = fn_7101196fd8(g_unk_7101d47330) ? 0.0f : 1.0f;
    f32 fade = Interpolate(self->cutscene_fade, target, dt);
    self->cutscene_fade = __builtin_fabsf(fade - target) < 0.001 ? target : fade;
    fn_7100219294(g_unk_7101d47300, 0x5588b2c81a7906eaULL, &self->cutscene_fade, 0);

    UpdateObject(self->field_0x2258, dt);
    UpdateObject(self->field_0x2260, dt);
    UpdateObject(self->field_0x2270, dt);
    UpdateObject(self->field_0x2268, dt);
    fn_7100dc8e04(g_unk_71726bc570, dt);

    if (self->IsPaused()) {
        if (self->scenario)
            fn_71011a3e9c(reinterpret_cast<char*>(self->scenario), 1);
        if (self->mode && self->mode->vf_0x60()) {
            self->mode->vf_0x10(dt);
            self->mode->vf_0x18(dt);
        }
        UnkGameManagerCameraEntity* player = fn_7100decab0(manager);
        CCameraComponent* holder = CameraHolder(player);
        UnkCameraCtrl* free_camera = FreeCamera(holder);
        bool photo_mode = IsPhotoMode(holder);
        if (free_camera || photo_mode)
            UpdatePlayer(self, player, dt);
        else if (!fn_71011b7504(reinterpret_cast<char*>(g_unk_717271e8f8)))
            DrawPaused();
    } else if (self->IsMode("EDITOR")) {
        self->mode->vf_0x10(dt);
        {
            UnkSmallFunction_b205 update;
            update.buf.vtable = g_unk_7101aa87e8 + 0x10;
            update.buf.a = 0xb0;
            update.buf.b = 1;
            update.target = reinterpret_cast<UnkCallableBase_b205*>(&update);
            fn_7100dec38c(manager, &update, dt, true, false, true);
            fn_7100d8bbac(self->entities, &update, dt);
        }
        self->mode->vf_0x18(dt);
        UnkGameManagerCameraEntity* player = fn_7100decab0(manager);
        CCameraComponent* holder = CameraHolder(player);
        UnkCameraCtrl* free_camera = FreeCamera(holder);
        bool photo_mode = IsPhotoMode(holder);
        if (free_camera || photo_mode)
            UpdatePlayer(self, player, dt);
    } else {
        self->game_time += dt;
        self->field_0x2448 += dt;
        fn_7100da92b0(reinterpret_cast<UnkAIManager_da92b0*>(Singleton<0x2610>(g_unk_71726af468, fn_7100da7e2c)), dt);
        fn_7100ca6e64(reinterpret_cast<UnkObserverById_ovb0055*>(g_unk_7101d47310->field_0x1af8), dt);
        fn_7100e2c4e4(Singleton<0xa0f8>(g_unk_71726eb3e8, fn_7100e211cc), dt);
        fn_7101192944(static_cast<UnkTimerF_7101192944*>(Singleton<0x40>(g_unk_7172758b20, fn_7101192628)), dt);
        fn_7100fb8b60(Singleton<0xa0>(g_unk_717274ea80, fn_7100fb790c), dt);
        if (self->listener) {
            if (UnkListener_ldecdfc* listener = self->listener->object)
                reinterpret_cast<UnkRumbleListener_ldecdfc*>(RumbleManager())
                    ->SetPosition(listener->xform.GetTranslation());
        }
        fn_7100ddb6f4(Singleton<0x4>(g_unk_71726bee10, fn_7100ddb6dc), dt);
        fn_7100f04434(reinterpret_cast<UnkHearingSource_b49*>(self->hearing), dt);

        self->time_scale = StepCurve(FrameTimer(), &self->curve);
        if (self->restore_delay > 0.0f) {
            self->restore_delay -= fn_7100081020(FrameTimer());
            if (self->restore_delay <= 0.0f) {
                fn_7100075f78(self->time_scale, 1.0f, self->restore_duration, &self->curve, &g_empty_rnt_string);
                self->restore_duration = 0.0f;
                fn_7100df6688(reinterpret_cast<UnkGameManagerFade*>(manager));
            }
        }
        fn_7100da2100(static_cast<UnkLiquidBatch_da2100*>(Singleton<0x830>(g_unk_71727344a8, fn_7100da201c)), dt);
        fn_7100decc8c(manager);
        if (self->mode)
            self->mode->vf_0x10(dt);
        fn_7100d4787c(reinterpret_cast<UnkTU2506World_ld4787c*>(Singleton<0x6b0>(g_unk_71726a4788, fn_7100d46804)), dt);
        if (self->scenario) {
            fn_7100d5c864(self->scenario->collision, dt);
            fn_71011a3e9c(reinterpret_cast<char*>(self->scenario), 0);
            fn_71011a3e30(self->scenario, dt);
        }
        if (self->mode && (self->scenario || self->IsMode("VIEWER")))
            self->mode->vf_0x18(dt);
        ++self->frame;
    }

    fn_7101053aa4(dt, reinterpret_cast<UnkScreenFade_01053aa4*>(self->fade));
    fn_7101053aa4(dt, reinterpret_cast<UnkScreenFade_01053aa4*>(self->second_fade));
    fn_7100c9c014(reinterpret_cast<UnkTimedTint*>(self->tint), dt);
    if (self->field_0x10a8)
        fn_7101062004(self->field_0x10a8, dt);
    if (g_unk_717271e8f8)
        fn_71011b3840(reinterpret_cast<UnkGuiManager_71011b3840*>(g_unk_717271e8f8), dt);
    fn_71011a97ec(
        reinterpret_cast<UnkPruneOwner_l1a97ec*>(Singleton<0x1e8>(g_unk_71726b0cd8, fn_71011a870c)), dt);
    reinterpret_cast<UnkMusicManager_ldecdfc*>(
        Singleton<0xf18>(reinterpret_cast<void*&>(g_unk_71726bc560), fn_7100fd3804))
        ->vf_0x10(dt);
    if (!fn_7100219970(g_unk_7101d47300))
        reinterpret_cast<UnkSounds_ldecdfc*>(g_unk_7101d47318)->vf_0x28(dt);

    self->field_0x4b0 = true;
    fn_7100dee270(manager);
    fn_7100dee37c(reinterpret_cast<char*>(manager));
    fn_7100decc8c(manager);
    fn_71002f72b0(g_unk_71726ae8a8);
    fn_71012032f4(Singleton<0x2b8>(g_unk_7101d47308, fn_710120320c), dt);
    fn_7100dee46c(manager);
    fn_710109e26c(Singleton<0x88>(g_unk_71727bed90, fn_710109d810), dt);
    if (!self->IsMode("EDITOR"))
        fn_7100e8fe8c(reinterpret_cast<UnkMinimapManager_e9336c*>(self->minimap), dt);
}
