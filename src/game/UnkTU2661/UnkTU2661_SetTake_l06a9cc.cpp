// Unit 2661 (CCutscene::CTunableCutscene): moves a cutscene to a take: runs the old take's exit script, tells the
// director, sets the actors up for the take (at its frame when asked), asks the camera for the take's shot with the
// blend times of the first and last takes, and runs the take's enter script. Names and layouts are placeholders.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/CAnimationComponent.h"
#include "game/PropertyBag.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2677.h"
#include "types.h"

using base::global::CStrId;

struct UnkEventSource;
struct UnkTarget2661 {
    void** vtable;
};

// Two words passed by address, both empty here.
struct UnkCallback_l06a9cc {
    void* object;
    void* function;

    UnkCallback_l06a9cc() : object(nullptr), function(nullptr) {}
    UnkCallback_l06a9cc(const UnkCallback_l06a9cc& other) : object(other.object), function(other.function) {}
};

struct UnkCamera_l06a9cc;
struct UnkShot_l06a9cc;

void fn_7101197d2c(UnkEventSource* self, void* arg);
void fn_7101197d80(UnkEventSource* self, void* arg);
void fn_7101197dd8(UnkEventSource* self, void* arg);
UnkTarget2661* fn_710106bc20(void* link);
void fn_710070df3c(UnkTrack* track, bool loop);
void fn_710070d794(UnkTrack* track, f32 frame);
void fn_71010ea7cc(UnkCamera_l06a9cc* camera, PropertyBag* params, void* source,
                   const base::global::CFilePathStrId* path, UnkShot_l06a9cc* shot, UnkCallback_l06a9cc on_start,
                   UnkCallback_l06a9cc on_end);

struct UnkTakeDef_l06a9cc {
    CStrId id;
    u8 pad_0x8[0x18 - 0x8];
    CStrId enter_script;
    CStrId exit_script;
};

struct UnkTake_l06a9cc {
    UnkTakeDef_l06a9cc* def;
    s32 kind;
    s32 frame;
    UnkShot_l06a9cc* shot;
};

static inline bool SameTake(const UnkTakeDef_l06a9cc* a, const UnkTakeDef_l06a9cc* b) {
    return a->id == b->id;
}

struct UnkTakeList_l06a9cc {
    UnkTake_l06a9cc* data;
    u32 count;

    const UnkTake_l06a9cc& First() const { return *data; }
    const UnkTake_l06a9cc& Last() const {
        const UnkTake_l06a9cc* end = &data[count];
        return count ? end[-1] : *end;
    }
};

struct UnkActor_l06a9cc {
    u8 pad_0x0[0x220];
    void* animation;
};

// A pointer to an actor, read through its accessor.
struct UnkActorRef_l06a9cc {
    UnkActor_l06a9cc* actor;

    UnkActor_l06a9cc* Get() const { return actor; }
};

struct UnkActorSlot_l06a9cc {
    u8 pad_0x0[0x18];
    UnkActorRef_l06a9cc actor;
    u8 pad_0x20[0x30 - 0x20];
};

struct UnkCameraRef_l06a9cc {
    u8 pad_0x0[0x10];
    UnkCamera_l06a9cc* camera;
};

struct UnkCutscene_l06a9cc {
    u8 pad_0x0[0x6c];
    f32 blend_out;
    f32 blend_in;
    u8 pad_0x74[0x128 - 0x74];
    UnkTakeList_l06a9cc takes;
    u8 pad_0x138[0x150 - 0x138];
    UnkActorSlot_l06a9cc* actors;
    u32 actor_count;
    u8 pad_0x15c[0x178 - 0x15c];
    const UnkTake_l06a9cc* current;
    u8 track[0x4b0 - 0x180];  // the cutscene's own UnkTrack
    s32 state;
    u8 pad_0x4b4[0x4d0 - 0x4b4];
    f32 field_0x4d0;
    f32 field_0x4d4;
    f32 field_0x4d8;
    u8 pad_0x4dc[0x4f8 - 0x4dc];
    UnkCameraRef_l06a9cc* camera;
    u8 pad_0x500[0x523 - 0x500];
    bool field_0x523;
};
static_assert(__builtin_offsetof(UnkCutscene_l06a9cc, current) == 0x178, "layout");
static_assert(__builtin_offsetof(UnkCutscene_l06a9cc, state) == 0x4b0, "layout");
static_assert(__builtin_offsetof(UnkCutscene_l06a9cc, field_0x523) == 0x523, "layout");

// The id table's entries this function reads that its header has no member for.
struct UnkCutsceneIds_l06a9cc {
    u8 pad_0x0[0x7e0];
    CStrId field_0x7e0;
    CStrId field_0x7e8;
    CStrId field_0x7f0;
    u8 pad_0x7f8[0x16c0 - 0x7f8];
    CStrId field_0x16c0;
};
static_assert(__builtin_offsetof(UnkCutsceneIds_l06a9cc, field_0x16c0) == 0x16c0, "layout");

static inline const UnkCutsceneIds_l06a9cc& CutsceneIds() {
    return reinterpret_cast<const UnkCutsceneIds_l06a9cc&>(GameManagerIdTable());
}

// The main animation track's name, hashed.
static const u64 kActorTrack = 0xf4061ff25a2163d6;

// The id's text, counting the read.
static inline const char* ReadText(const CStrId& id) {
    ++id.data->reads;
    return id.data->string.data;
}

static inline UnkEventSource* Director() {
    return static_cast<UnkEventSource*>(g_unk_7101d47330);
}

static inline void RunScript(UnkCutscene_l06a9cc* self, const CStrId& name) {
    if (name.data != &g_string_pool->empty) {
        CStrId script = name;
        if (!self->field_0x523 && !fn_7100deac04(g_unk_7101d47310) && !fn_7100deabe4(g_unk_7101d47310))
            fn_71010c0e70(ReadText(script), g_empty_rnt_string.data, 0);
    }
}

static inline void ResetActors(UnkCutscene_l06a9cc* self) {
    UnkActorSlot_l06a9cc* end = self->actors + self->actor_count;
    for (UnkActorSlot_l06a9cc* slot = self->actors; slot != end; ++slot) {
        if (UnkTarget2661* target = fn_710106bc20(slot->actor.Get()))
            reinterpret_cast<void (*)(UnkTarget2661*)>(target->vtable[0x188 / 8])(target);
    }
}

static inline void SetFrame(UnkCutscene_l06a9cc* self, f32 frame) {
    UnkActorSlot_l06a9cc* end = self->actors + self->actor_count;
    for (UnkActorSlot_l06a9cc* slot = self->actors; slot != end; ++slot) {
        if (void* animation = slot->actor.Get()->animation)
            fn_710070d794(CAnimationComponent_FindTrackByNameHash(animation, kActorTrack), frame);
    }
    fn_710070d794(reinterpret_cast<UnkTrack*>(self->track), frame);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710106a9cc(UnkCutscene_l06a9cc* self, const UnkTake_l06a9cc* take, bool set_frame) {
    if (self->current && self->current == take)
        return;

    bool is_first = SameTake(take->def, self->takes.First().def);
    bool is_last = SameTake(take->def, self->takes.Last().def);

    if (self->current) {
        fn_7101197dd8(Director(), self);
        RunScript(self, self->current->def->exit_script);
    }
    self->current = take;
    fn_7101197d2c(Director(), self);

    ResetActors(self);
    UnkActorSlot_l06a9cc* end = self->actors + self->actor_count;
    for (UnkActorSlot_l06a9cc* slot = self->actors; slot != end; ++slot) {
        if (void* animation = slot->actor.Get()->animation) {
            UnkTrack* track = CAnimationComponent_FindTrackByNameHash(animation, kActorTrack);
            fn_710070df3c(track, self->state != 6 && self->current->kind == 1);
        }
    }
    if (set_frame)
        SetFrame(self, static_cast<f32>(take->frame));

    PropertyBag params;
    fn_710050f4ac(&params, CutsceneIds().field_0x16c0, true);
    fn_710033187c(&params, GameManagerIdTable().field_0x1490,
                  is_first && !fn_7100deac04(g_unk_7101d47310) ? self->blend_in : 0.0f);
    fn_710033187c(&params, GameManagerIdTable().field_0xf60,
                  is_last && !fn_7100deac04(g_unk_7101d47310) ? self->blend_out : 0.0f);
    fn_710050f4ac(&params, GameManagerIdTable().field_0xf78, true);
    fn_710050f4ac(&params, GameManagerIdTable().field_0x1d40,
                  !is_first || fn_7100deac04(g_unk_7101d47310) || self->blend_in < 0.0f);
    fn_710033187c(&params, CutsceneIds().field_0x7e0, self->field_0x4d0);
    fn_710033187c(&params, CutsceneIds().field_0x7e8, self->field_0x4d4);
    fn_710033187c(&params, CutsceneIds().field_0x7f0, self->field_0x4d8);
    CStrId use_boundaries("UseBoundaries", true);
    fn_710050f4ac(&params, use_boundaries, false);
    fn_710050e4dc(&params, GameManagerIdTable().field_0xf70, "EaseInQuadratic");

    fn_71010ea7cc(self->camera ? self->camera->camera : nullptr, &params, nullptr, &g_empty_file_path_id, take->shot,
                  UnkCallback_l06a9cc(), UnkCallback_l06a9cc());
    fn_7101197d80(Director(), self);
    RunScript(self, self->current->def->enter_script);
}
