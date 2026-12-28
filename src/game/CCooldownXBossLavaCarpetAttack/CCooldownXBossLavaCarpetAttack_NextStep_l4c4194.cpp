// CCooldownXBossLavaCarpetAttack's unit (tools/tu_map.py): moves on to the carpet pattern's next step. The step
// gives the phase and may switch the side the carpet comes from; the phase then starts, continues or ends the
// carpet's animation and adds a stretch of carpet.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "UnkClone.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/AnimTime.h"
#include "game/PropertyBag.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1730.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;
using base::math::Vector3;
using base::reflection::UnkReflTypeIdArg;

struct UnkClone_fn_71004a8064;
using UnkCarpetStepOwner_l4c4194 = UnkCloneOwner<UnkClone_fn_71004a8064>;
extern template UnkCarpetStepOwner_l4c4194& CRntVector<UnkCarpetStepOwner_l4c4194>::GrowAt(u32);  // fn_71004a8064

extern CStrId g_unk_71726d7b60 __attribute__((visibility("hidden")));

// The carpet's actions, one for each side; all reached through the GOT.
extern const u64 g_unk_7101649a78;
extern const u64 g_unk_7101649a80;
extern const u64 g_unk_7101649a98;
extern const u64 g_unk_7101649aa0;
extern const u64 g_unk_7101649aa8;
extern const u64 g_unk_7101649ab0;
extern const u64 g_unk_7101649ab8;
extern const u64 g_unk_7101649ac0;

enum UnkCarpetPhase_l4c4194 : u32 {
    kCarpetIdle = 0,
    kCarpetReady = 1,
    kCarpetSpread = 2,
    kCarpetSpreadMore = 3,
    kCarpetHold = 4,
    kCarpetEnd = 5,
};

struct UnkCarpetStep_l4c4194 {
    u8 pad_0x0[0x8];
    u32 phase;  // 0x8
    u8 pad_0xc[0xc];
    bool switch_side;  // 0x18
};

struct UnkCarpetDef_l4c4194 {
    u8 pad_0x0[0x100];
    CRntVector<CRntVector<UnkCarpetStepOwner_l4c4194>> patterns;  // 0x100
};

struct UnkCarpetStretch_l4c4194 {
    bool started;
    Vector3 from;    // 0x4
    Vector3 to;      // 0x10
    f32 start_time;  // 0x1c
    f32 last_time;   // 0x20
    bool spreading;  // 0x24
    f32 field_0x28;
    f32 field_0x2c;

    // An empty stretch, which spreads or holds.
    explicit UnkCarpetStretch_l4c4194(bool spreads)
        : started(false), from(0.0f, 0.0f, 0.0f), to(0.0f, 0.0f, 0.0f), start_time(0.0f), last_time(0.0f),
          spreading(spreads), field_0x28(0.0f), field_0x2c(0.0f) {}
};
static_assert(sizeof(UnkCarpetStretch_l4c4194) == 0x30, "layout");

struct UnkCarpetStretches_l4c4194 {
    u32 count;
    // Room for thirty; a stretch is made in place when it is added.
    alignas(UnkCarpetStretch_l4c4194) u8 storage[30 * sizeof(UnkCarpetStretch_l4c4194)];

    UnkCarpetStretch_l4c4194* Data() { return reinterpret_cast<UnkCarpetStretch_l4c4194*>(storage); }

    void Add(const UnkCarpetStretch_l4c4194& stretch) {
        new (Data() + count) UnkCarpetStretch_l4c4194(stretch);
        ++count;
    }
};

struct UnkCarpetAttack_l4c4194 {
    void** vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x58];
    UnkCarpetDef_l4c4194* def;  // 0x68
    u8 pad_0x70[0x28];
    u32 side;  // 0x98
    u8 pad_0x9c[0x1c0 - 0x9c];
    u32 pattern;  // 0x1c0
    u32 step;     // 0x1c4
    u32 phase;    // 0x1c8
    u8 pad_0x1cc[4];
    UnkCarpetStep_l4c4194* current;  // 0x1d0
    UnkCarpetStretches_l4c4194 stretches;  // 0x1d8
    f32 progress;                          // 0x77c
    u8 pad_0x780[4];
    bool sent;  // 0x784
    u8 pad_0x785;
    bool side_switched;  // 0x786

    void vf_0xf0() { reinterpret_cast<void (*)(UnkCarpetAttack_l4c4194*)>(vtable[0xf0 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkCarpetAttack_l4c4194, progress) == 0x77c, "layout");
static_assert(__builtin_offsetof(UnkCarpetAttack_l4c4194, side_switched) == 0x786, "layout");

// The attack's actions play on this track.
static const u64 kBodyTrack = 0xf4061ff25a2163d6;

// The action for the side the carpet comes from.
static inline u64 PickSide(u32 side, u64 far_action, u64 near_action) { return side ? far_action : near_action; }

// Sends an action already picked, with no flags on all timeline layers and from its start, through the
// caller's slots.
static inline void SendPicked(void* animation, u64 action, UnkReflTypeIdArg& flags, UnkReflTypeIdArg& layers) {
    flags.id = 0;
    layers.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(animation, action, kBodyTrack, &flags, &g_action_blend_time_default,
                                          &g_anim_time_ref_start, &layers);
}

// Sends the action for the side the carpet comes from, in the same way.
inline void Send_l4c4194(void* animation, u32 side, u64 far_action, u64 near_action, UnkReflTypeIdArg& flags,
                         UnkReflTypeIdArg& layers) {
    flags.id = 0;
    u64 action = side ? far_action : near_action;
    layers.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(animation, action, kBodyTrack, &flags, &g_action_blend_time_default,
                                          &g_anim_time_ref_start, &layers);
}

// The same, from `progress`.
inline void Resume_l4c4194(void* animation, u32 side, u64 far_action, u64 near_action, const f32& progress,
                           UnkReflTypeIdArg& flags, AnimTimeRef& start, UnkReflTypeIdArg& layers) {
    flags.id = 0;
    u64 action = side ? far_action : near_action;
    start = {kAnimTimeAbsolute, kAnimTimeFrames, progress};
    layers.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(animation, action, kBodyTrack, &flags, &g_action_blend_time_default, &start,
                                          &layers);
}

struct UnkLavaAttack_l4c52d4;

void fn_71004c4194(UnkLavaAttack_l4c52d4* attack) {
    UnkCarpetAttack_l4c4194* self = reinterpret_cast<UnkCarpetAttack_l4c4194*>(attack);
    u32 last_phase = self->phase;
    if (last_phase == kCarpetIdle) {
        self->phase = kCarpetReady;
        return;
    }

    if (self->step < self->def->patterns[self->pattern].count) {
        self->current = reinterpret_cast<UnkCarpetStep_l4c4194*>(
            self->def->patterns[self->pattern].GrowAt(self->step).ptr);
        self->phase = self->current->phase;
        ++self->step;
        if (self->current && self->current->switch_side) {
            self->side = self->side == 0;
            self->side_switched = true;
            self->vf_0xf0();
            void* animation = self->owner->field_0x220;
            switch (self->phase) {
                // Declared before the first case label: no lifetime markers, so each keeps a slot of its own.
                UnkReflTypeIdArg hold_flags, hold_layers, flags, layers;
            case kCarpetHold:
                SendPicked(animation, PickSide(self->side, g_unk_7101649ab0, g_unk_7101649aa8), hold_flags, hold_layers);
                break;
            default:
                SendPicked(animation, PickSide(self->side, g_unk_7101649a78, g_unk_7101649a80), flags, layers);
                break;
            }
            self->sent = true;
        }
    } else {
        self->phase = kCarpetEnd;
        self->current = nullptr;
    }

    UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
    switch (self->phase) {
        // As above. The start is where the hold left off: the two spreading phases share it.
        UnkReflTypeIdArg spread_flags;
        AnimTimeRef resumed;
        UnkReflTypeIdArg spread_layers, more_flags, more_layers, hold_flags, hold_layers, end_flags, end_layers;
    case kCarpetSpread:
        if (last_phase == kCarpetHold) {
            // Goes on from the hold, unless the side was just switched.
            if (!self->current->switch_side)
                Resume_l4c4194(animation, self->side, g_unk_7101649aa0, g_unk_7101649a98, self->progress,
                               spread_flags, resumed, spread_layers);
        } else {
            self->stretches.Add(UnkCarpetStretch_l4c4194(true));
        }
        break;
    case kCarpetSpreadMore:
        self->stretches.Add(UnkCarpetStretch_l4c4194(true));
        if (last_phase == kCarpetHold && !self->current->switch_side)
            Resume_l4c4194(animation, self->side, g_unk_7101649aa0, g_unk_7101649a98, self->progress, more_flags,
                           resumed, more_layers);
        break;
    case kCarpetHold:
        self->vf_0xf0();
        self->stretches.Add(UnkCarpetStretch_l4c4194(false));
        self->progress = fn_7101177ea0(animation, kBodyTrack);
        fn_710033187c(reinterpret_cast<PropertyBag*>(animation->field_0x80), g_unk_71726d7b60, self->progress);
        Send_l4c4194(animation, self->side, g_unk_7101649ab0, g_unk_7101649aa8, hold_flags, hold_layers);
        break;
    case kCarpetEnd:
        self->vf_0xf0();
        Send_l4c4194(animation, self->side, g_unk_7101649ac0, g_unk_7101649ab8, end_flags, end_layers);
        break;
    }
}
