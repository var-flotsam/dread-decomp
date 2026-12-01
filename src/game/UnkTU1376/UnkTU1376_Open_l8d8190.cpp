// UnkTU1376 (CDoorLifeComponent's unit): the door's open handler. A door that is still closing only asks
// its state machine for state 3; otherwise it plays the open animation and shield flags, notifies that it
// opened, refreshes its two linked lights and registers itself. Names and layouts are placeholders.
#include "../../game_s2/UnkSpitSend.h"
#include "base/UnkRefHandle.h"
#include "base/global/CStrId.h"
#include "game/CAnimationComponent.h"
#include "game/CInputComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkDoorShieldIds.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkStateMachineFind.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU437.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

using base::global::CStrId;

struct UnkFlagTarget;
struct UnkTimelineUserA5_b61;
void fn_71008d2c28(UnkTimelineUserA5_b61* self, const u64* key);

extern const u64 g_unk_710164b0b8;
extern const u64 g_unk_710164b0c0;
extern const u64 g_unk_710164b0c8;
extern const u64 g_unk_710164b0d0;

struct UnkDoorState_l8d0250 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};

// The states are only 4-aligned after the count.
typedef UnkDoorState_l8d0250* __attribute__((aligned(4))) UnkDoorStatePtr_l8d0250;

struct UnkDoorStateMachine_l8d0250 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkDoorState_l8d0250* previous, UnkDoorState_l8d0250* next);  // after entering
    virtual void vf_0x28(UnkDoorState_l8d0250* current, UnkDoorState_l8d0250* next);   // after leaving

    u64 field_0x8;
    UnkDoorState_l8d0250* current;
    UnkDoorState_l8d0250* previous;
    u32 count;
    UnkDoorStatePtr_l8d0250 states[16];
    s32 pending;
    bool busy;
};

struct UnkDoorOwner_l8d8190 {
    u8 pad_0x0[0x1a8];
    void* field_0x1a8;
    bool field_0x1b0;
    u8 pad_0x1b1[3];
    bool field_0x1b4;
    u8 pad_0x1b5[0x220 - 0x1b5];
    UnkAnimationComponent* animation;  // 0x220
    UnkFlagTarget* flags;              // 0x228
};

struct UnkDoorDef_l8d8190 {
    u8 pad_0x0[0x128];
    bool field_0x128;
};

struct UnkDoorLinkTarget_l8d8190 {
    u8 pad_0x0[0x10];
    void* target;  // 0x10, set from other threads

    void* Target() const { return __atomic_load_n(&target, __ATOMIC_RELAXED); }
};

struct UnkElectricLight_ovb0130;
UnkElectricLight_ovb0130* fn_71007cfcb0(void* target);
void fn_71008df16c(UnkElectricLight_ovb0130* light);

// A linked light: resolved from its source once (state 1 to 2), then reached through the handle.
struct UnkDoorLink_l8d8190 {
    u8 source[0x28];
    s32 state;                    // 0x28
    u8 pad_0x2c[4];
    base::UnkRefHandle handle;    // 0x30
    u8 pad_0x38[8];

    // The linked object, resolving the handle first if it is still pending.
    UnkDoorLinkTarget_l8d8190* Get() {
        if (state == 1) {
            {
                base::UnkRefPtrMember fresh = fn_7100353be8(source);
                fn_710031d208(&handle, reinterpret_cast<const base::UnkRefHandle*>(&fresh));
            }
            state = 2;
        }
        return reinterpret_cast<UnkDoorLinkTarget_l8d8190*>(handle.ptr);
    }

    void Refresh() {
        UnkDoorLinkTarget_l8d8190* link = Get();
        if (link && link->Target()) {
            if (UnkElectricLight_ovb0130* light = fn_71007cfcb0(link->Target()))
                fn_71008df16c(light);
        }
    }
};

struct UnkDoorLife_l8d8190 {
    u8 pad_0x0[0x30];
    UnkDoorOwner_l8d8190* owner;  // 0x30
    u8 pad_0x38[0x390 - 0x38];
    UnkDoorLink_l8d8190 links[2];  // 0x390
    u8 pad_0x410[0x418 - 0x410];
    bool field_0x418;
    u8 pad_0x419[0x41d - 0x419];
    bool field_0x41d;
    u8 pad_0x41e;
    bool field_0x41f;
    UnkDoorStateMachine_l8d0250 machine;  // 0x420
    u8 pad_0x4d0[0x7c8 - 0x4d0];
    u8 watchers[0x9f8 - 0x7c8];   // 0x7c8
    UnkDoorDef_l8d8190* def;      // 0x9f8
    u8 pad_0xa00[0xae8 - 0xa00];
    bool field_0xae8;
    u8 pad_0xae9;
    bool field_0xaea;
    bool field_0xaeb;
    bool field_0xaec;
    bool field_0xaed;
};
static_assert(__builtin_offsetof(UnkDoorLife_l8d8190, machine) == 0x420, "layout");
static_assert(__builtin_offsetof(UnkDoorStateMachine_l8d0250, pending) == 0xa4, "layout");
static_assert(__builtin_offsetof(UnkDoorLife_l8d8190, def) == 0x9f8, "layout");
static_assert(__builtin_offsetof(UnkDoorLife_l8d8190, field_0xaed) == 0xaed, "layout");

// The door events: opened (+0x0) and registered (+0x80).
struct UnkStruct_7172731438 {
    u8 opened[0x80];
    u8 registered[0x80];
};
extern UnkStruct_7172731438 g_unk_7172731438;
struct UnkPickList_ovb0094;
void fn_710082d0ac(UnkPickList_ovb0094* set, void* const& door);
void fn_71008d6d38(UnkDoorLife_l8d8190* self);

static inline UnkDoorState_l8d0250* FindState(UnkDoorStateMachine_l8d0250* self, s32 id) {
    return FindStateById(self->states, self->count, id);
}

static inline void RequestState(UnkDoorStateMachine_l8d0250* self, s32 id) {
    self->pending = id;
    if (self->busy)
        return;
    UnkDoorState_l8d0250* current = self->current;
    if (!current || current->id != id) {
        if (UnkDoorState_l8d0250* next = FindState(self, id)) {
            if (current) {
                current->vf_0x18(id);
                self->vf_0x28(self->current, next);
            }
            self->previous = self->current;
            self->current = next;
            next->vf_0x10(self->previous ? self->previous->id : 0x7fffffff);
            self->vf_0x20(self->previous, next);
        }
    }
    self->pending = 0x7fffffff;
}

// The id table names its tracks 0x1b28 to 0x1b38 inside a gap of its placeholder layout.
static inline const CStrId& TrackId(u32 index) {
    return reinterpret_cast<const CStrId*>(GameManagerIdTable().pad_0x1b20)[index];
}

// Whether the owner shows the plain door track rather than the alternative one.
static inline bool UsesAltTrack(const UnkDoorOwner_l8d8190* owner) {
    return !owner->field_0x1b4 || (owner->field_0x1b0 && !owner->field_0x1a8);
}

// Sets one of the shield flags on the owner's model, passing a copy of the flag's name.
inline void SetShieldFlag(UnkFlagTarget* target, const UnkDoorShieldFlags_ovb0001* flag) {
    u64 name = flag->name;
    fn_7101172764(target, reinterpret_cast<const char*>(&name));
}

void fn_71008d8190(UnkDoorLife_l8d8190* self) {
    if (self->field_0x41f) {
        RequestState(&self->machine, 3);
        return;
    }
    if (self->field_0x41d)
        fn_71008d2c28(reinterpret_cast<UnkTimelineUserA5_b61*>(self), &g_unk_710164b0b8);
    {
        void* door = self;
        fn_710082d0ac(reinterpret_cast<UnkPickList_ovb0094*>(g_unk_7172731438.opened), door);
    }
    if (UnkAnimationComponent* animation = self->owner->animation) {
        if (!fn_710117ae38(animation, TrackId(1).data->Key(), false) &&
            !fn_710117ae38(animation, GameManagerIdTable().field_0x1b40.data->Key(), false)) {
            u64 track = TrackId(1).data->Key();
            if (UsesAltTrack(self->owner))
                track = GameManagerIdTable().field_0x1b40.data->Key();
            if (self->field_0x418 && !self->def->field_0x128) {
                track = TrackId(2).data->Key();
                if (UsesAltTrack(self->owner))
                    track = TrackId(3).data->Key();
            }
            base::reflection::UnkReflTypeIdArg mode;
            base::reflection::UnkReflTypeIdArg mask;
            mode.id = 0;
            auto* desc = fn_710117ae38(animation, GameManagerIdTable().field_0xb08.data->Key(), false)
                             ? &g_unk_7172769794
                             : &g_unk_7172769740;
            mask.id = UnkAll_SpitSend().value;
            CAnimationComponent_SendActionToTrack(animation, track, 0xf4061ff25a2163d6, &mode, &g_unk_710164b958,
                                                  desc, &mask);
            fn_7100d7c828(reinterpret_cast<UnkActor*>(self->owner), &g_unk_710164b0c0, false);
            if (self->field_0xae8) {
                if (!self->field_0xaed && self->field_0xaea) {
                    fn_71008d2c28(reinterpret_cast<UnkTimelineUserA5_b61*>(self), &g_unk_710164b0c8);
                    if (UnkFlagTarget* target = self->owner->flags)
                        SetShieldFlag(target, g_unk_7172731790);
                    self->field_0xaed = true;
                }
                if (!self->field_0xaec && self->field_0xaeb) {
                    fn_71008d2c28(reinterpret_cast<UnkTimelineUserA5_b61*>(self), &g_unk_710164b0d0);
                    if (UnkFlagTarget* target = self->owner->flags)
                        SetShieldFlag(target, g_unk_7172731798);
                    self->field_0xaec = true;
                }
            }
            fn_71008d6d38(self);
        }
    }
    BreakDoorVignettesAndNotifyDoorOpened(reinterpret_cast<UnkDoorLock*>(self));
    self->links[0].Refresh();
    self->links[1].Refresh();
    fn_7100874460(self->watchers, reinterpret_cast<UnkWeakTarget**>(&self->owner));
    {
        void* door = self;
        fn_710082d0ac(reinterpret_cast<UnkPickList_ovb0094*>(g_unk_7172731438.registered), door);
    }
}
