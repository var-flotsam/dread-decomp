// Unit 2661 (CCutscene::CTunableCutscene): stops a cutscene that is playing: drops its loaded layer, gives the
// actors' parts, the camera and the player back to the game, releases its sound paths and its sound, and runs
// the script it ends with. Inferred names, layouts and comments are unchecked unless marked.
#include <float.h>

#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/snd/CSoundSystem.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "base/snd/UnkSound.h"
#include "engine/scene/UnkToggle.h"
#include "game/CActorComponent.h"
#include "game/CAnimatedCameraCtrl.h"
#include "game/CCameraComponent.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/CScenario.h"
#include "game/UnkGameManager.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU101.h"
#include "game/UnkTU1134.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2661.h"
#include "game/UnkTU2677.h"
#include "game/UnkTU315.h"
#include "game/UnkTU341.h"
#include "types.h"

using base::global::CStrId;

struct UnkAnimArrayOwner_b48a3;
struct UnkAnimCamUpdate_l0e9324;
struct UnkCommanderAI_l450950;
struct UnkObj_710119770c;
struct UnkRefObj_b0188;
struct UnkScene_b0188;

const CStrId* fn_7100de9c14(UnkGameManager* self);
void fn_710106698c(char* slot);
void fn_7101176b98(UnkAnimArrayOwner_b48a3* self);
void fn_71010e9c24(UnkAnimCamUpdate_l0e9324* self);
void fn_71010e4798(void* target);
void fn_7101197d1c(UnkObj_710119770c* self);
void fn_7101197ae0(UnkScene_b0188* self, UnkRefObj_b0188* arg);

enum UnkCutsceneState_l06838c : u32 {
    UNK_CUTSCENE_0 = 0,
    UNK_CUTSCENE_1 = 1,
    UNK_CUTSCENE_STOPPED = 5,
    UNK_CUTSCENE_ENDING = 6,
    UNK_CUTSCENE_NONE = 0x7fffffff,
};

struct UnkScreen_l06838c {
    u8 pad_0x0[0x18];
    UnkToggle fade;
};

// The cutscene director (g_unk_7101d47330).
struct UnkDirector_l06838c {
    u8 pad_0x0[0x108];
    UnkScreen_l06838c* screen;
    u8 pad_0x110[0xb14 - 0x110];
    bool field_0xb14;
};
static_assert(__builtin_offsetof(UnkDirector_l06838c, field_0xb14) == 0xb14, "layout");

struct UnkSkeleton_l06838c {
    u8 pad_0x0[0x1c09];
    bool field_0x1c09;
};

struct UnkTarget_l06838c {
    u8 pad_0x0[0x1f0];
    UnkStruct_710024fa0c* component_a;
    u8 pad_0x1f8[0x218 - 0x1f8];
    UnkSkeleton_l06838c* field_0x218;
    u8 pad_0x220[0x240 - 0x220];
    UnkStruct_710024fa0c* component_b;
};
static_assert(__builtin_offsetof(UnkTarget_l06838c, component_b) == 0x240, "layout");

struct UnkActor_l06838c {
    u8 pad_0x0[0x220];
    UnkAnimArrayOwner_b48a3* animation;
};

struct UnkActorSlot_l06838c {
    u8 pad_0x0[8];
    bool field_0x8;
    u8 pad_0x9[0x18 - 0x9];
    UnkActor_l06838c* actor;
    UnkTarget_l06838c* target;
    bool disabled_b;
    bool disabled_a;

    // Whether the slot's actor is skipping, or was asked to.
    bool IsSkipping() {
        u8 first = 0;
        u8 second = 0;
        fn_71010661a0(reinterpret_cast<UnkSlotOwner_b0181*>(this), &first, &second);
        if (first)
            return true;
        return second & 1;
    }

    void EnableParts() {
        if (!target)
            return;
        if (disabled_b) {
            if (target->component_b)
                fn_710024fa0c(target->component_b, true);
            disabled_b = false;
        }
        if (disabled_a) {
            if (target->field_0x218)
                target->field_0x218->field_0x1c09 = false;
            if (target->component_a)
                fn_710024fa0c(target->component_a, true);
            disabled_a = false;
        }
    }
};
static_assert(sizeof(UnkActorSlot_l06838c) == 0x30, "layout");

struct UnkCamera_l06838c {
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
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98(f32 value);
    virtual void vf_0xa0();
    virtual void vf_0xa8(f32 value);
};

struct UnkCameraControl_l06838c {
    u8 pad_0x0[0x18];
    void* field_0x18;
};

// A weak reference: the object behind the shared handle, null once it is gone.
template <class T>
struct UnkWeakRef_l06838c {
    struct Handle {
        u8 pad_0x0[0x10];
        T* object;
    };
    Handle* handle;

    T* Get() const { return handle ? handle->object : nullptr; }
};

// A text buffer of the cutscene.
struct UnkText_l06838c {
    char* data;
    u64 length;
    u8 pad_0x10[0x10];
    u64 key;  // 0x20
    u8 pad_0x28[0xc8 - 0x28];

    bool HasText() const { return data && *data; }
};

struct UnkCutsceneDef_l06838c {
    u8 pad_0x0[0x1f8];
    void* field_0x1f8;
};

struct UnkCutscene_l06838c {
    u8 pad_0x0[0x58];
    CStrId stop_script;
    u8 pad_0x60[0x6c - 0x60];
    f32 blend_out;
    u8 pad_0x70[0xc8 - 0x70];
    u64* sound_paths;
    u32 sound_path_count;
    u8 pad_0xd4[0x150 - 0xd4];
    UnkActorSlot_l06838c* actors;
    u32 actor_count;
    u8 pad_0x15c[0x180 - 0x15c];
    u8 track[0x2f8 - 0x180];  // the cutscene's own track
    UnkCutsceneDef_l06838c* def;
    base::snd::SoundHandle sound;
    u8 pad_0x310[0x320 - 0x310];
    UnkText_l06838c layer;
    UnkText_l06838c name;
    UnkCutsceneState_l06838c state;
    u8 pad_0x4b4[0x4cc - 0x4b4];
    bool field_0x4cc;
    u8 pad_0x4cd[0x4ec - 0x4cd];
    f32 field_0x4ec;
    UnkWeakRef_l06838c<UnkCamera_l06838c> camera;
    UnkWeakRef_l06838c<UnkCameraControl_l06838c> controller;
    u8 pad_0x500[0x521 - 0x500];
    bool field_0x521;
    u8 pad_0x522;
    bool field_0x523;

    bool HasLayer() const { return layer.HasText() && name.HasText(); }
};
static_assert(__builtin_offsetof(UnkCutscene_l06838c, layer) == 0x320, "layout");
static_assert(__builtin_offsetof(UnkCutscene_l06838c, state) == 0x4b0, "layout");
static_assert(__builtin_offsetof(UnkCutscene_l06838c, field_0x523) == 0x523, "layout");

static inline UnkDirector_l06838c* Director() {
    return static_cast<UnkDirector_l06838c*>(g_unk_7101d47330);
}

// The id's text, counting the read.
static inline const char* ReadText(const CStrId& id) {
    ++id.data->reads;
    return id.data->string.data;
}

// The id's CRC-64; the id is read twice.
static inline u64 ReadKey(const CStrId& id) {
    ++id.data->reads;
    ++id.data->reads;
    return id.data->string.key;
}

static inline void RunScript(UnkCutscene_l06838c* self, const CStrId& name) {
    if (name.data != &g_string_pool->empty) {
        CStrId script = name;
        if (!self->field_0x523 && !fn_7100deac04(g_unk_7101d47310) && !fn_7100deabe4(g_unk_7101d47310))
            fn_71010c0e70(ReadText(script), g_empty_rnt_string.data, 0);
    }
}

static inline void StopSound(base::snd::SoundHandle& handle) {
    if (UnkSound* sound = handle.Get()) {
        fn_7100105a80(sound, 0.0f, 0.0f);
        handle = g_unk_7108b6c460;
    }
}

static inline bool ReleaseActor(UnkActorSlot_l06838c* slot) {
    fn_710106698c(reinterpret_cast<char*>(slot));
    bool skipping = slot->IsSkipping();
    fn_7100d7820c(reinterpret_cast<char*>(slot->actor), 0, 0, 1, 1);
    if (!fn_7100deabe4(g_unk_7101d47310))
        fn_7100232864(reinterpret_cast<UnkEntityState*>(slot->actor), false);
    UnkAnimArrayOwner_b48a3* animation = slot->actor->animation;
    bool leaving = fn_7100deabe4(g_unk_7101d47310);
    if (animation && !leaving)
        fn_7101176b98(animation);
    slot->EnableParts();
    return skipping;
}

void fn_710106838c(void* p) {
    UnkCutscene_l06838c* self = static_cast<UnkCutscene_l06838c*>(p);
    if (self->state == UNK_CUTSCENE_0 || self->state == UNK_CUTSCENE_1 || self->state == UNK_CUTSCENE_STOPPED ||
        self->state == UNK_CUTSCENE_NONE)
        return;
    self->field_0x4ec = -1.0f;

    if (self->HasLayer() && ReadKey(*fn_7100de9c14(g_unk_7101d47310)) != self->layer.key &&
        ReadKey(*fn_7100de9bf8(g_unk_7101d47310)) != self->name.key)
        fn_7100219804(g_unk_7101d47300, 0);
    if (Director()->screen->fade.flag_0xf9)
        fn_710020ac34(&Director()->screen->fade, false);
    if (self->HasLayer()) {
        fn_7100219d4c(g_unk_7101d47300, true, 0);
        fn_7100219cb0(g_unk_7101d47300, true, 0);
    }
    if (!self->field_0x4cc && g_unk_7101d47310->field_0x608)
        fn_71011a2d7c(g_unk_7101d47310->field_0x608);
    fn_710070d5dc(reinterpret_cast<u64>(&self->track));

    bool skipping = false;
    for (UnkActorSlot_l06838c *slot = self->actors, *end = slot + self->actor_count; slot != end; ++slot)
        skipping = ReleaseActor(slot);

    if (self->camera.Get() && self->field_0x521) {
        bool cut = self->state == UNK_CUTSCENE_ENDING || self->blend_out <= -1.0f + FLT_EPSILON;
        if (!fn_7100deabe4(g_unk_7101d47310) && self->controller.Get()) {
            if (self->controller.Get()->field_0x18)
                fn_71010e9c24(reinterpret_cast<UnkAnimCamUpdate_l0e9324*>(self->controller.Get()));
            fn_71010ea4fc(reinterpret_cast<UnkCameraCtrl*>(self->controller.Get()));
            fn_71010ea7cc(reinterpret_cast<UnkCameraCtrl*>(self->controller.Get()), nullptr, nullptr, &g_empty_file_path_id,
                          nullptr, UnkCameraCallback(), UnkCameraCallback());
        }
        fn_71010e46cc(self->camera.Get(), cut);
        fn_7100450950(reinterpret_cast<UnkCommanderAI_l450950*>(self->camera.Get()));
        fn_71010e4798(self->camera.Get());
        self->camera.Get()->vf_0x98(0.0f);
        self->camera.Get()->vf_0xa8(0.0f);
    }
    if (!skipping) {
        if (UnkPlayer* player = fn_7100dec788(g_unk_7101d47310))
            fn_71002334fc(reinterpret_cast<UnkStruct_71002334fc*>(player), true);
    }

    for (UnkActorSlot_l06838c *slot = self->actors, *end = slot + self->actor_count; slot != end; ++slot)
        slot->field_0x8 = false;
    for (u64 *path = self->sound_paths, *end = path + self->sound_path_count; path != end; ++path)
        fn_7100108094(g_unk_7101d4d820, reinterpret_cast<UnkPathNode_CEntity_2*>(path));

    fn_7100219210(reinterpret_cast<char*>(g_unk_7101d47300));
    self->state = UNK_CUTSCENE_STOPPED;
    void* next = self->def->field_0x1f8;
    UnkDirector_l06838c* director = Director();
    if (next || director->field_0xb14)
        fn_7101197d1c(reinterpret_cast<UnkObj_710119770c*>(director));
    RunScript(self, self->stop_script);
    fn_7101197ae0(static_cast<UnkScene_b0188*>(g_unk_7101d47330), reinterpret_cast<UnkRefObj_b0188*>(self));
    StopSound(self->sound);
}
