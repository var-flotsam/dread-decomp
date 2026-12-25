// CChozoWarriorXAIComponent's unit: takes the two target handles and a time, then places the two beam
// parts of the owner's world at the targets, offset by each target's spacing, and paints them white.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/color/CColor4F.h"
#include "base/math/Vector3.h"
#include "game/CFXComponent.h"
#include "game/GetScaledBoneChainMatrixById.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU133.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::color::CColor4F;

struct UnkSlots;

struct UnkActor_48f9d4 {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38
};

struct UnkTarget_48f9d4 {
    u8 pad_0x0[0x10];
    UnkActor_48f9d4* actor;  // 0x10
};

struct UnkSpacing_48f9d4 {
    u8 pad_0x0[0x284];
    f32 width;  // 0x284
};

void* fn_710048fba4(void* owner);

struct UnkHandleRef_l482aec;  // a counted reference to a target's handle, as the attack that calls this holds it

struct UnkOwner_48f9d4 {
    u8 pad_0x0[0x280];
    UnkWorld* world;  // 0x280
};

struct UnkSelf_48f9d4 {
    u8 pad_0x0[0x30];
    UnkOwner_48f9d4* owner;  // 0x30
    u8 pad_0x38[0x154b0];
    base::CountedRef second;  // 0x154e8
    base::CountedRef first;   // 0x154f0
    f32 time;                 // 0x154f8
    f32 duration;             // 0x154fc
};
static_assert(__builtin_offsetof(UnkSelf_48f9d4, duration) == 0x154fc, "self layout");

struct UnkPart_48f9d4 {
    u8 pad_0x0[0xb];
    u8 kind;
};

// The world's part with this name hash, or null when there is none or it is not shown.
static inline UnkSwitchObject* PartOf(UnkWorld* world, u64 hash) {
    UnkPart_48f9d4* part = reinterpret_cast<UnkPart_48f9d4*>(fn_7101152b90(world, hash));
    if (part)
        part = fn_710114e680(reinterpret_cast<UnkObject*>(world), part->kind) ? part : nullptr;
    return reinterpret_cast<UnkSwitchObject*>(part);
}

// The actor a handle points at, or null.
static inline UnkActor_48f9d4* ActorOf(const base::CountedRef& ref) {
    UnkTarget_48f9d4* target = reinterpret_cast<UnkTarget_48f9d4*>(ref.ptr);
    return target ? target->actor : nullptr;
}

// How far a beam stands from its target.
static inline f32 SpacingOf(UnkActor_48f9d4* actor) {
    return static_cast<UnkSpacing_48f9d4*>(fn_710048fba4(actor))->width;
}

void fn_710048f9d4(UnkSelf_48f9d4* self, UnkHandleRef_l482aec* left, UnkHandleRef_l482aec* right, f32 duration) {
    fn_710031d208(&self->first, reinterpret_cast<const base::CountedRef*>(left));
    fn_710031d208(&self->second, reinterpret_cast<const base::CountedRef*>(right));
    self->duration = duration;
    self->time = 0.0f;

    UnkWorld* world = self->owner->world;
    if (!world)
        return;
    CColor4F color(1.0f, 1.0f, 1.0f, 0.0f);

    UnkSwitchObject* leftBeam = PartOf(world, 0x89f328dc37ac167bull);
    base::math::Vector3 pos = ActorOf(self->first)->transform.GetTranslation();
    pos.x -= SpacingOf(ActorOf(self->first));
    fn_7100145e94(leftBeam, true);
    fn_7100145f28(leftBeam, &pos);
    fn_71001c2a2c(reinterpret_cast<UnkSlots*>(leftBeam->field_0x160), 0, &color, 0);

    UnkSwitchObject* rightBeam = PartOf(world, 0x8c9dfb3ece4e323cull);
    pos = ActorOf(self->second)->transform.GetTranslation();
    pos.x += SpacingOf(ActorOf(self->second));
    fn_7100145e94(rightBeam, true);
    fn_7100145f28(rightBeam, &pos);
    fn_71001c2a2c(reinterpret_cast<UnkSlots*>(rightBeam->field_0x160), 0, &color, 0);
}
