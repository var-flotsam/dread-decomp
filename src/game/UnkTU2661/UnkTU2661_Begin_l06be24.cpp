// Unit 2661 (CCutscene::CTunableCutscene): a loaded cutscene begins: its music and scripts start, the camera's
// controller is taken, the actors and the cutscene's own track are set up and the cutscene manager is told.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/reflection.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/snd/CSoundSystem.h"
#include "base/snd/SoundHandle.h"
#include "game/AnimTime.h"
#include "game/CActionSet.h"
#include "game/CAnimatedCameraCtrl.h"
#include "game/CCameraComponent.h"
#include "game/CHydrogigaAIComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkFlags_7101176ea8.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkModelManager.h"
#include "game/UnkPlayingHandle_ovb0074.h"
#include "game/UnkRenderManager.h"
#include "game/UnkEnvironmentFade.h"
#include "game/UnkTU0.h"
#include "game/UnkTU101.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2548.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2562.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU2661.h"
#include "game/UnkTU2677.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU2739.h"
#include "game/UnkTU315.h"
#include "game/UnkTU341.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPoolEntry;
using base::math::CVector3D;

struct UnkMaskedId;
struct UnkPack_l199f08;
struct UnkEnvironmentFade;
struct UnkParent;
struct UnkBoneFilter_ovb0138;
struct UnkUnit1134_b64a4;
struct UnkTrack;
struct UnkAnimRequest;
struct UnkSceneManager_l197290;
struct UnkScene_l197290;
struct UnkCutsceneEntry_l0665e8;
struct UnkCutscenePlayer_l0665e8;
struct UnkCutscene_l0694f4;
struct UnkSoundSystemPlayView_ovb0074;
struct UnkSoundDesc_ovb0074;
struct UnkTarget2661 {
    void** vtable;
};

char* fn_7100080e38(char* p0);
void fn_7100e2e78c(void* self_, bool flag);
void fn_7100f9800c(f32 to, f32 time, UnkEnvironmentFade* self);
void fn_71011a2d94(UnkGameManagerSub_0x608* self);
void fn_71002d5748(UnkParent* self, const u32* value, bool flag);
void fn_710070d750(void* obj, u32* value, bool flag);
void fn_71010665e8(UnkCutsceneEntry_l0665e8* self, UnkCutscenePlayer_l0665e8* player);
void fn_710070d7f0(UnkBoneFilter_ovb0138* self, void* skeleton);
bool fn_710070dffc(UnkTrack* track, UnkAnimRequest* request);
void fn_710070d778(UnkUnit1134_b64a4* self, bool value);
void fn_7101197290(UnkSceneManager_l197290* self, UnkScene_l197290* scene);
UnkTarget2661* fn_710106bc20(void* link);
const CStrId* fn_7100de9c14(UnkGameManager* self);
__attribute__((visibility("hidden"))) extern const u64 g_unk_710164c370;

using UnkPathMember_l06be24 = base::UnkStrIdMemberOf<g_file_path_pool>;

// ---- What is played ------------------------------------------------------------------------

struct UnkStreamPath_l06be24 {
    StringPoolEntry* data;

    explicit UnkStreamPath_l06be24(const CStrId& id) {
        StringPoolEntry* entry = id.data;
        ++entry->reads;
        fn_710001a270(reinterpret_cast<base::global::FilePathStrIdBase*>(this), entry->string, true);
    }
    ~UnkStreamPath_l06be24() { reinterpret_cast<UnkPathMember_l06be24*>(this)->~UnkPathMember_l06be24(); }
    void operator=(const UnkPathMember_l06be24& other) { *reinterpret_cast<UnkPathMember_l06be24*>(this) = other; }
};

struct UnkStreamName_l06be24 {
    StringPoolEntry* data;

    explicit UnkStreamName_l06be24(const CStrId& id) : data(id.data) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    ~UnkStreamName_l06be24() {
        using base::UnkStrIdMember;
        reinterpret_cast<UnkStrIdMember*>(this)->~UnkStrIdMember();
    }
};

struct UnkSoundStart_l06be24 {
    s32 group;
    UnkStreamPath_l06be24 path;  // 0x8
    UnkStreamName_l06be24 name;  // 0x10
    s32 direction;               // 0x18
    u32 field_0x1c;
    u32 field_0x20;
    u32 variant;  // 0x24
    u32 field_0x28;
    f32 volume;  // 0x2c
    f32 field_0x30;
    f32 field_0x34;
    f32 field_0x38;

    UnkSoundStart_l06be24()
        : group(0), path(CStrId::Empty()), name(CStrId::Empty()), direction(1), field_0x1c(0), field_0x20(0xffffffff),
          variant(0), volume(1.0f), field_0x30(0.0f), field_0x34(0.0f), field_0x38(-1.0f) {}
};

// ---- The cutscene ----------------------------------------------------------------------------

struct UnkFrameTimer_l06be24 {
    u8 pad_0x0[0x2c];
    f32 time;
};

struct UnkSceneInfo_l06be24 {
    u8 pad_0x0[0x111];
    bool field_0x111;
};

// The cutscene manager (g_unk_7101d47330).
struct UnkDirector_l06be24 {
    u8 pad_0x0[0x108];
    UnkSceneInfo_l06be24* info;
    u8 pad_0x110[0xb12 - 0x110];
    bool field_0xb12;
    u8 pad_0xb13[2];
    bool field_0xb15;
};
static_assert(__builtin_offsetof(UnkDirector_l06be24, field_0xb15) == 0xb15, "layout");

// How the cutscene is to be started.
struct UnkBeginArgs_l06be24 {
    CStrId id;
    u32 field_0x8;
    u32 layers;
    void* def;
    f32 frame;
    bool paused;
};
static_assert(__builtin_offsetof(UnkBeginArgs_l06be24, paused) == 0x1c, "layout");

struct UnkSoundRef_l06be24 {
    UnkPlayingSound_ovb0074* sound;
    s64 serial;
};

struct UnkAnimation_l06be24 {
    u8 pad_0x0[0x40];
    UnkParent* tracks;
};

struct UnkActor_l06be24 {
    u8 pad_0x0[0x220];
    UnkAnimation_l06be24* animation;
    char* model;
};


struct UnkActorSlot_l06be24 {
    u8 pad_0x0[0x18];
    UnkActor_l06be24* actor;
    u8 pad_0x20[0x30 - 0x20];

    UnkActor_l06be24* Actor() const { return actor; }
};

// A text buffer.
struct UnkLayerName_l06be24 {
    union {
        base::global::CRntString text;
        u8 storage[0xc8];
    };

    bool HasText() const { return text.data && *text.data; }
};

struct UnkCutscene_l06be24 {
    u8 pad_0x0[0x40];
    CStrId begin_script;
    CStrId ready_script;
    u8 pad_0x50[0x70 - 0x50];
    f32 blend_in;
    u8 pad_0x74[0x120 - 0x74];
    UnkActionSetMap* actions;
    void* takes;
    u32 take_count;
    u8 pad_0x134[0x150 - 0x134];
    UnkActorSlot_l06be24* actors;
    u32 actor_count;
    u8 pad_0x15c[0x180 - 0x15c];
    u8 track[0x2f8 - 0x180];  // the cutscene's own track
    void* def;
    base::snd::SoundHandle sound;
    u8 pad_0x310[8];
    UnkPathMember_l06be24 music;
    UnkLayerName_l06be24 layer;
    UnkLayerName_l06be24 name;
    s32 state;
    u32 field_0x4b4;
    u8 pad_0x4b8[4];
    f32 frame;
    u8 pad_0x4c0[4];
    f32 fade_time;
    f32 start_time;
    bool field_0x4cc;
    u8 pad_0x4cd[0x4f0 - 0x4cd];
    WeakHandle* camera;
    WeakHandle* controller;
    u8 pad_0x500[5];
    bool field_0x505;
    u8 pad_0x506[0x523 - 0x506];
    bool field_0x523;
    bool field_0x524;
};
static_assert(__builtin_offsetof(UnkCutscene_l06be24, take_count) == 0x130, "layout");
static_assert(__builtin_offsetof(UnkCutscene_l06be24, music) == 0x318, "layout");
static_assert(__builtin_offsetof(UnkCutscene_l06be24, name) == 0x3e8, "layout");
static_assert(__builtin_offsetof(UnkCutscene_l06be24, state) == 0x4b0, "layout");
static_assert(__builtin_offsetof(UnkCutscene_l06be24, camera) == 0x4f0, "layout");
static_assert(__builtin_offsetof(UnkCutscene_l06be24, field_0x524) == 0x524, "layout");

struct UnkActionHolder_l06be24 {
    u8 pad_0x0[0x18];
    void* skeleton;
};

// The action sent to the cutscene's own track.
struct UnkBeginRequest_l06be24 {
    void* action;
    UnkFlags_7101176ea8 flags;
    ActionBlendTime time;
    AnimTimeRef start;
    s32 idx;
    UnkFlags_7101176ea8 layers;

    explicit UnkBeginRequest_l06be24(void* a)
        : action(a), flags(0), time(g_action_blend_time_zero), start(g_anim_time_ref_start), idx(-1),
          layers(base::global::timeline::AllLayers().bits) {}
};

// ---- Helpers -----------------------------------------------------------------------------------

template <class T>
static inline T* Instance(T*& slot, u64 size, void (*construct)(T*)) {
    T* object = slot;
    if (!object) {
        object = static_cast<T*>(AllocateObject(size, 0x3f));
        construct(object);
        slot = object;
    }
    return object;
}

static inline UnkDirector_l06be24* Director() { return static_cast<UnkDirector_l06be24*>(g_unk_7101d47330); }

static inline char* Render() { return reinterpret_cast<char*>(g_unk_7101d47300); }

// The id's text, counting the read.
static inline const char* ReadText(const CStrId& id) {
    ++id.data->reads;
    return id.data->string.data;
}

// The id's key, counting the reads.
static inline u64 ReadKey(const CStrId& id) {
    ++id.data->reads;
    ++id.data->reads;
    return id.data->Key();
}

static inline void RunScript(UnkCutscene_l06be24* self, const CStrId& name) {
    if (name.data != &g_string_pool->empty) {
        CStrId script = name;
        if (!self->field_0x523 && !fn_7100deac04(g_unk_7101d47310) && !fn_7100deabe4(g_unk_7101d47310))
            fn_71010c0e70(ReadText(script), g_empty_rnt_string.data, 0);
    }
}

static inline UnkWeakTarget* Target(WeakHandle* handle) { return handle ? handle->target : nullptr; }
static inline CCameraComponent* Camera(WeakHandle* handle) {
    return reinterpret_cast<CCameraComponent*>(Target(handle));
}

static inline void CallFloat(UnkWeakTarget* target, u32 slot, f32 value) {
    void** vtable = *reinterpret_cast<void***>(target);
    reinterpret_cast<void (*)(UnkWeakTarget*, f32)>(vtable[slot / 8])(target, value);
}

// Whether the entry's actor is skipped.
static inline bool IsSkipping(UnkActorSlot_l06be24* slot) {
    alignas(8) u8 first = 0;
    alignas(8) u8 second = 0;
    fn_71010661a0(reinterpret_cast<UnkSlotOwner_b0181*>(slot), &first, &second);
    if (first)
        return true;
    return second & 1;
}

static inline void FadeToBlack(void* effects, f32 delay, f32 duration) {
    CVector3D black;
    black.x = 0.0f;
    black.y = 0.0f;
    black.z = 0.0f;
    fn_7101053c14(effects, delay, duration, &black, 1.0f);
}

// Shows the layers on the actors' tracks and the cutscene's own.
static inline void SetLayers(UnkCutscene_l06be24* self, u32 layers) {
    u32 actor_layers;
    for (UnkActorSlot_l06be24 *slot = self->actors, *end = slot + self->actor_count; slot != end; ++slot) {
        UnkParent* tracks = slot->Actor()->animation->tracks;
        actor_layers = layers;
        fn_71002d5748(tracks, &actor_layers, true);
    }
    u8* track = self->track;
    alignas(8) u32 own_layers = layers;
    fn_710070d750(track, &own_layers, true);
}

// Brings the actors' models up to date.
static inline void UpdateModels(UnkCutscene_l06be24* self) {
    UnkActorSlot_l06be24* slot = self->actors;
    UnkActorSlot_l06be24* end = slot + self->actor_count;
    while (slot != end) {
        UnkActor_l06be24* actor = (slot++)->actor;
        if (actor->model)
            fn_71011729a8(actor->model);
    }
}

static inline void PlayMusic(UnkCutscene_l06be24* self) {
    UnkSoundStart_l06be24 desc;
    desc.group = 7;
    desc.path = self->music;
    desc.volume = 1.4f;
    desc.field_0x30 = 0.0f;
    desc.direction = 1;
    UnkPlayingHandle_ovb0074 playing =
        CSoundSystem_PlayOrRestartSound(reinterpret_cast<UnkSoundSystemPlayView_ovb0074*>(g_unk_7101d4d820),
                                        reinterpret_cast<UnkSoundDesc_ovb0074*>(&desc));
    self->sound.ref = reinterpret_cast<base::snd::SoundSlot*>(playing.ref);
    self->sound.serial = playing.serial;
}

static inline UnkPlayingSound_ovb0074* Playing(const base::snd::SoundHandle& handle) {
    UnkSoundRef_l06be24* ref = reinterpret_cast<UnkSoundRef_l06be24*>(handle.ref);
    return ref && ref->serial == handle.serial && handle.serial != -1 ? ref->sound : nullptr;
}

void fn_710106be24(UnkPack_l199f08* pack, const UnkMaskedId& id) {
    UnkCutscene_l06be24* self = reinterpret_cast<UnkCutscene_l06be24*>(pack);
    const UnkBeginArgs_l06be24& args = reinterpret_cast<const UnkBeginArgs_l06be24&>(id);
    if (self->state == 4 || self->state == 1) {
        self->start_time = reinterpret_cast<UnkFrameTimer_l06be24*>(g_unk_7101d47328)->time;
        self->field_0x524 = true;
        fn_7100e2e78c(Instance(g_unk_71726eb3e8, 0xa0f8, fn_7100e211cc), false);
        if (!fn_7101196fd8(g_unk_7101d47330) && !Director()->field_0xb15 && Director()->field_0xb12)
            PlayMusic(self);
        UnkPlayingSound_ovb0074* playing = Playing(self->sound);
        if (playing && args.paused)
            fn_7100105bac(playing, 0.0f);
        self->state = args.paused ? 3 : 2;
        self->field_0x4b4 = args.field_0x8;
        self->def = args.def;
        fn_7100219210(Render());
        RunScript(self, self->begin_script);

        if (self->layer.HasText() && self->name.HasText() &&
            ReadKey(*fn_7100de9c14(g_unk_7101d47310)) != static_cast<u64>(self->layer.text.key) &&
            ReadKey(*fn_7100de9bf8(g_unk_7101d47310)) != static_cast<u64>(self->name.text.key)) {
            fn_71002198cc(g_unk_7101d47300, g_empty_text, self->layer.text.data, self->name.text.data, 0, true);
            fn_7100219d4c(g_unk_7101d47300, true, 0);
            fn_7100219cb0(g_unk_7101d47300, true, 0);
            auto* environment = static_cast<UnkEnvironmentManager*>(Instance(g_unk_7101d47368, 0x4c8, fn_7100d8ced8));
            fn_7100f9800c(100.0f, 0.0f, &environment->fade);
        }

        AssignRef(&self->camera, GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(fn_7100defcec(g_unk_7101d47310))));
        fn_71010e217c(Camera(self->camera));
        UnkCameraCtrl* controller = fn_71010e389c(Camera(self->camera), &GameManagerIdTable().field_0x7c8);
        if (controller && controller->vf_0x0() != fn_71010e7f90())
            controller = nullptr;
        AssignRef(&self->controller, GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(controller)));
        fn_71010ea4fc(reinterpret_cast<UnkCameraCtrl*>(Target(self->controller)));

        self->frame = -1.0f;
        if (!self->field_0x4cc && g_unk_7101d47310->field_0x608)
            fn_71011a2d94(g_unk_7101d47310->field_0x608);
        fn_71011aa820(Instance(g_unk_71726b0cd8, 0x1e8, fn_71011a870c));
        fn_7100219210(Render());

        SetLayers(self, args.layers);

        bool skipping = false;
        for (UnkActorSlot_l06be24 *slot = self->actors, *end = slot + self->actor_count; slot != end; ++slot) {
            fn_71010665e8(reinterpret_cast<UnkCutsceneEntry_l0665e8*>(slot),
                          reinterpret_cast<UnkCutscenePlayer_l0665e8*>(self));
            skipping |= IsSkipping(slot);
        }
        if (!skipping) {
            if (UnkPlayer* player = fn_7100dec788(g_unk_7101d47310))
                fn_71002334fc(reinterpret_cast<UnkStruct_71002334fc*>(player), false);
        }

        if (self->actor_count) {
            UnkActionHolder_l06be24* holder =
                reinterpret_cast<UnkActionHolder_l06be24*>(fn_7100dddc28(&self->actors, 0));
            fn_710070d7f0(reinterpret_cast<UnkBoneFilter_ovb0138*>(self->track), holder->skeleton);
            u64 key = 0xbc198b7f319e32a5;
            if (void* action = fn_7100b8c61c(self->actions, &key, &g_unk_710164c370)) {
                UnkBeginRequest_l06be24 request(action);
                fn_710070dffc(reinterpret_cast<UnkTrack*>(self->track), reinterpret_cast<UnkAnimRequest*>(&request));
            }
        }
        if (fn_7101196fd8(g_unk_7101d47330) || Director()->field_0xb15)
            fn_710070d778(reinterpret_cast<UnkUnit1134_b64a4*>(self->track), false);
        fn_7101069a6c(reinterpret_cast<UnkCutscene_l0694f4*>(self), args.frame, true, false);
        fn_710070d778(reinterpret_cast<UnkUnit1134_b64a4*>(self->track), true);

        UpdateModels(self);

        if (self->take_count) {
            fn_71010e4168(Camera(self->camera), &controller->field_0x20,
                          fn_7100deac04(g_unk_7101d47310) || self->blend_in <= 0.0f);
            CallFloat(self->camera->target, 0x98, 0.0f);
            CallFloat(self->camera->target, 0xa8, 0.0f);
        }
        RunScript(self, self->ready_script);

        if (fn_7101053a0c(g_unk_7101d47310->field_0x1040) && !fn_7101053a7c(g_unk_7101d47310->field_0x1040) &&
            self->field_0x505) {
            UnkDirector_l06be24* director = Director();
            void* effects = g_unk_7101d47310->field_0x1040;
            if (director->info->field_0x111)
                FadeToBlack(effects, 0.0f, 0.0f);
            else
                FadeToBlack(effects, 0.1f, self->fade_time);
        }
        fn_7101197290(static_cast<UnkSceneManager_l197290*>(g_unk_7101d47330),
                      reinterpret_cast<UnkScene_l197290*>(self));

        for (UnkActorSlot_l06be24 *slot = self->actors, *end = slot + self->actor_count; slot != end; ++slot) {
            if (UnkTarget2661* target = fn_710106bc20(slot->Actor()))
                reinterpret_cast<void (*)(UnkTarget2661*)>(target->vtable[0x188 / 8])(target);
        }
    }
    fn_7100080e38(reinterpret_cast<char*>(g_unk_7101d47328));
}
