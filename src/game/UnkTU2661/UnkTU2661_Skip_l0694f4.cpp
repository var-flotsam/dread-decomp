// Unit 2661 (CCutscene::CTunableCutscene): ends a cutscene: tells the director, runs the cutscene's script
// function, hides its actors while the camera and the last take are settled, and gives rumble, music and
// environment back to the game. Names and layouts are placeholders.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/CRntVector.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/input/UnkRumbleChannels.h"
#include "base/input/UnkRumbleManager.h"
#include "base/reflection.h"
#include "game/CBossAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkMask.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1643.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2611.h"
#include "game/UnkTU2677.h"
#include "game/UnkTU2728.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

using base::global::CStrId;

struct UnkParent;
struct UnkUnit1134_b49a3;
struct UnkCallbackOwner_b49;
struct UnkCutscene_l06a57c;
struct UnkCutscene_l0694f4;

void fn_7101197cbc(UnkCallbackOwner_b49* self, UnkCutscene_l0694f4* cutscene);
void fn_71002d56e4(UnkParent* self, const u32* value, bool flag);
void fn_710070d6f8(UnkUnit1134_b49a3* self, const u32* mask, bool set);
void fn_7100e047f4(UnkGameManager* self, f32 a, f32 b);
void fn_7100e04814(UnkGameManager* self, f32 a, f32 b);
void fn_7100e04834(UnkGameManager* self, f32 a, f32 b);
void fn_7101069a6c(UnkCutscene_l0694f4* self, f32 time, bool flag_a, bool flag_b);
void fn_710106a57c(UnkCutscene_l06a57c* self);
void fn_7101023e94(UnkDropTarget* self);

struct UnkActorModel_l0694f4 {
    u8 pad_0x0[0x40];
    UnkParent* parts;
};

struct UnkActor_l0694f4 {
    u8 pad_0x0[0x220];
    UnkActorModel_l0694f4* model;
};

struct UnkActorSlot_l0694f4 {
    u8 pad_0x0[0x18];
    UnkActor_l0694f4* actor;
    u8 pad_0x20[0x30 - 0x20];
};

struct UnkCutscene_l0694f4 {
    u8 pad_0x0[0x60];
    CStrId end_script;
    u8 pad_0x68[0x118 - 0x68];
    f32 frame_time;
    u8 pad_0x11c[0x150 - 0x11c];
    UnkActorSlot_l0694f4* actors;
    u32 actor_count;
    u8 pad_0x15c[0x180 - 0x15c];
    u8 model[0x4b0 - 0x180];  // a UnkUnit1134_b49a3
    s32 state;
    s32 field_0x4b4;
    s32 end_frame;
    f32 time;
    u8 pad_0x4c0[0x501 - 0x4c0];
    bool fade_music;
    bool field_0x502;
    u8 pad_0x503[0x523 - 0x503];
    bool field_0x523;

    f32 EndTime() const { return frame_time * static_cast<f32>(end_frame); }
    bool IsPlaying() const { return static_cast<u32>(state - 1) < 4 || state == 6; }
};
static_assert(__builtin_offsetof(UnkCutscene_l0694f4, actors) == 0x150, "layout");
static_assert(__builtin_offsetof(UnkCutscene_l0694f4, state) == 0x4b0, "layout");
static_assert(__builtin_offsetof(UnkCutscene_l0694f4, field_0x523) == 0x523, "layout");

struct UnkSubAreaManager_l0694f4 {
    u8 pad_0x0[0x3f0];
    UnkSubArea* area;
};

template <class T, u64 Size, void (*Ctor)(void*)>
static inline T* Singleton(T*& instance) {
    T* object = instance;
    if (!object) {
        object = static_cast<T*>(AllocateObject(Size, 0x3f));
        Ctor(object);
        instance = object;
    }
    return object;
}

static inline base::input::UnkRumbleManager* RumbleManager() {
    base::input::UnkRumbleManager* rumble = g_unk_7101d47348;
    if (!rumble) {
        rumble = static_cast<base::input::UnkRumbleManager*>(AllocateObject(0x2210, 0x3f));
        fn_71000733e4(rumble);
        g_unk_7101d47348 = rumble;
    }
    return rumble;
}

// The id's text, counting the read.
static inline const char* ReadText(const CStrId& id) {
    ++id.data->reads;
    return id.data->string.data;
}

static inline void SetPartFlags(UnkParent* parts, UnkMask flags, bool set) {
    fn_71002d56e4(parts, &flags.bits, set);
}

static inline void SetModelFlags(UnkUnit1134_b49a3* model, UnkMask flags, bool set) {
    fn_710070d6f8(model, &flags.bits, set);
}

static inline void StopRumble(base::input::UnkRumbleManager* rumble, UnkMask channels) {
    fn_7100074f94(rumble, &channels.bits);
}

// Sets or clears the second flag of every actor's parts and of the cutscene's own model.
static inline void ShowActors(UnkCutscene_l0694f4* self, bool show) {
    UnkActorSlot_l0694f4* end = self->actors + self->actor_count;
    for (UnkActorSlot_l0694f4* slot = self->actors; slot != end; ++slot)
        SetPartFlags(slot->actor->model->parts, UnkMask(2), show);
    SetModelFlags(reinterpret_cast<UnkUnit1134_b49a3*>(self->model), UnkMask(2), show);
}

// The current area's environment preset, or the default one.
static inline const CStrId* EnvironmentPreset() {
    UnkSubArea* area = reinterpret_cast<UnkSubAreaManager_l0694f4*>(
                           Singleton<UnkManager, 0xae8, fn_7100ee1f34>(g_unk_7101d47360))->area;
    if (area)
        return fn_7100fac818(area, 6);
    return &GameManagerIdTable().field_0xd88;
}

void fn_71010694f4(UnkCutscene_l0694f4* self) {
    fn_7101197cbc(static_cast<UnkCallbackOwner_b49*>(g_unk_7101d47330), self);
    if (self->end_script.data != &g_string_pool->empty) {
        CStrId script = self->end_script;
        if (!self->field_0x523 && !fn_7100deac04(g_unk_7101d47310) && !fn_7100deabe4(g_unk_7101d47310))
            fn_71010c0e70(ReadText(script), g_empty_rnt_string.data, 0);
    }

    ShowActors(self, false);

    f32 time = self->time;
    f32 left = static_cast<f32>(self->end_frame) * self->frame_time - time;
    fn_7100e047f4(g_unk_7101d47310, left, left);
    fn_7100e04814(g_unk_7101d47310, left, left);
    fn_7100e04834(g_unk_7101d47310, left, left);

    if (self->IsPlaying()) {
        fn_7101069a6c(self, self->EndTime(), true, true);
        if (self->state == 4)
            self->state = 2;
        s32 state = self->state;
        s32 mode = self->field_0x4b4;
        if (state == 6 || mode != 1) {
            f32 start = self->time;
            f32 now = self->EndTime();
            if (start - 1e-05f <= now && start + 1e-05f >= now)
                start = now;
            if (start >= now)
                fn_710106a57c(reinterpret_cast<UnkCutscene_l06a57c*>(self));
        }
    }

    ShowActors(self, true);

    fn_7101192ae8(static_cast<UnkPackLoader_b0163*>(Singleton<void, 0x40, fn_7101192628>(g_unk_7172758b20)));
    if (self->field_0x502)
        fn_7101023e94(g_unk_7101d47318);
    StopRumble(RumbleManager(), UnkRumbleChannelsAll().bits);
    if (self->fade_music) {
        void* music = Singleton<UnkMgr_0xf18, 0xf18, fn_7100fd3804>(g_unk_71726bc560);
        fn_7100fd7b44(static_cast<UnkMusicMgr_b0019*>(music), UnkMask(2), UnkMaskOf<UnkMusicMaskTag>::All(), 0.5f);
    }
    void* environment = Singleton<void, 0x4c8, fn_7100d8ced8>(g_unk_7101d47368);
    fn_7100d8e32c(static_cast<UnkEnvironmentManager*>(environment), EnvironmentPreset(), false, true);
}
