// CSamusMovement's unit (unit 1501): a three-state tracker that follows whether a boss is engaged and the
// facing sign, adding or removing a GUI key on the actor as it changes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU1501.h"
#include "types.h"

struct UnkReflObj_l9ea7f4 {
    virtual const base::reflection::CType* GetClass();
};

struct UnkBossPart_l9ea7f4 : UnkReflObj_l9ea7f4 {
    u8 pad_0x8[0x504];
    bool field_0x50c;
};

struct UnkBossAI_l9ea7f4 : UnkReflObj_l9ea7f4 {
    u8 pad_0x8[0x8];
    UnkBossPart_l9ea7f4* field_0x10;
};

struct UnkAIHolder_l9ea7f4 {
    u8 pad_0x0[0x240];
    UnkBossAI_l9ea7f4* field_0x240;
};

struct UnkAILink_l9ea7f4 {
    u8 pad_0x0[0x10];
    UnkAIHolder_l9ea7f4* field_0x10;
};

struct UnkActorComp_l9ea7f4 {
    u8 pad_0x0[0x680];
    UnkAILink_l9ea7f4* field_0x680;
};

// A facing direction: its sign is what counts.
struct UnkFacing_l9ea7f4 {
    f32 x;
};

struct UnkGui_l9ea7f4 {
    u8 pad_0x0[0x9ec];
    UnkFacing_l9ea7f4 field_0x9ec;
    u8 pad_0x9f0[0xb10 - 0x9f0];
    UnkGuiKeyList field_0xb10;
    u8 pad_0xb10_end[0xbc0 - 0xb10 - sizeof(UnkGuiKeyList)];
    UnkGuiKeyList field_0xbc0;
};

struct UnkActor_l9ea7f4 {
    u8 pad_0x0[0x1d8];
    UnkGui_l9ea7f4* field_0x1d8;
    u8 pad_0x1e0[0x2b0 - 0x1e0];
    UnkActorComp_l9ea7f4* field_0x2b0;
};

struct UnkOwner_l9ea7f4 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* field_0x220;
};

struct UnkFacingState_l9ea7f4 {
    u32 mode;
    UnkFacing_l9ea7f4 value;
};

struct UnkMovement_l9ea7f4 {
    u8 pad_0x0[0x30];
    UnkOwner_l9ea7f4* owner;
    u8 pad_0x38[0x5238 - 0x38];
    UnkFacingState_l9ea7f4 facing;
};

template <const base::reflection::CClass* (*Getter)()>
static inline bool IsA(UnkReflObj_l9ea7f4* obj) {
    const base::reflection::CType* type = obj->GetClass();
    return fn_710009d50c(type, Getter());
}

// True while the actor's boss part is engaged (found and its flag clear).
static inline bool BossEngaged(UnkActorComp_l9ea7f4* comp) {
    UnkAILink_l9ea7f4* link = comp->field_0x680;
    if (!link)
        return false;
    UnkAIHolder_l9ea7f4* holder = link->field_0x10;
    if (!holder)
        return false;
    UnkBossAI_l9ea7f4* ai = holder->field_0x240;
    if (!ai || !IsA<fn_71003ab524>(ai))
        return false;
    UnkBossPart_l9ea7f4* part = ai->field_0x10;
    if (!part || !IsA<fn_71004186ec>(part))
        return false;
    return !part->field_0x50c;
}

static inline f32 Sign(const UnkFacing_l9ea7f4& f) {
    return (f32)((f.x > 0.0f) - (f.x < 0.0f));
}

bool fn_71009ea7f4(UnkMovement_l9ea7f4* self, UnkActor_l9ea7f4* actor) {
    if (!actor || !actor->field_0x1d8 || !actor->field_0x2b0)
        return false;
    UnkFacingState_l9ea7f4* state = &self->facing;
    UnkFacing_l9ea7f4 facing = actor->field_0x1d8->field_0x9ec;
    switch (state->mode) {
    case 0: {
        UnkAnimationComponent* anim = self->owner->field_0x220;
        if (anim && fn_710117b348(anim, fn_7100c28ce8()))
            break;
        if (Sign(state->value) == Sign(facing) && BossEngaged(actor->field_0x2b0))
            break;
        state->mode = 1;
        state->value.x = 0.0f;
        UnkGui_l9ea7f4* gui = actor->field_0x1d8;
        fn_710002ffb4(&gui->field_0xb10, reinterpret_cast<base::global::CStrId*>(&g_unk_7172740ff0));
        fn_710002ffb4(&gui->field_0xbc0, reinterpret_cast<base::global::CStrId*>(&g_unk_7172740ff0));
        break;
    }
    case 1:
        if (!BossEngaged(actor->field_0x2b0))
            state->mode = 2;
        break;
    case 2:
        if (BossEngaged(actor->field_0x2b0)) {
            state->mode = 0;
            UnkGui_l9ea7f4* gui = actor->field_0x1d8;
            fn_710002fd10(&gui->field_0xb10, reinterpret_cast<base::global::CStrId*>(&g_unk_7172740ff0));
            fn_710002fd10(&gui->field_0xbc0, reinterpret_cast<base::global::CStrId*>(&g_unk_7172740ff0));
            state->value = facing;
        }
        break;
    }
    return false;
}
