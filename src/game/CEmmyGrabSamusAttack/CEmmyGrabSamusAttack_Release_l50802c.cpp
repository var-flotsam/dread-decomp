// CEmmyGrabSamusAttack's unit: when the owner's AI is an E.M.M.I. AI with an E.M.M.I. character class,
// hands it the release value and state, targets the player and, last, gives control back when +0x703 is
// set. Names and layouts are placeholders.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "game/UnkEmmyGrabSamusAttack.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU811.h"
#include "game_s2/UnkChargeComponent.h"
#include "types.h"

using base::reflection::CClass;

struct UnkEmmyMsgAI_A3_b64;

void fn_710054efb0(UnkEmmyMsgAI_A3_b64* self, u32 kind, f32 value);
void fn_7100df3418(UnkGameManager* manager, bool a, bool b, void* x3);
extern char g_unk_71726df1a0[];

struct UnkEmmyTunable_l50802c {
    u8 pad_0x0[0x59];
    bool field_0x59;
    u8 pad_0x5a[0x8e];
    f32 field_0xe8;
    u8 pad_0xec[4];
    f32 field_0xf0;
};

struct UnkReflObject_l50802c {
    void** vtable;
    const CClass* vf_0x0() { return reinterpret_cast<const CClass* (*)(UnkReflObject_l50802c*)>(vtable[0])(this); }
};

struct UnkEmmyAI_l50802c : UnkReflObject_l50802c {
    u8 pad_0x8[8];
    UnkReflObject_l50802c* char_class;  // 0x10

    void vf_0x820(bool on) {
        reinterpret_cast<void (*)(UnkEmmyAI_l50802c*, bool)>(vtable[0x820 / 8])(this, on);
    }
};

struct UnkGrabAttack_l50802c {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x702 - 0x10];
    bool field_0x702;
    bool field_0x703;
    u8 pad_0x704[0x790 - 0x704];
    bool field_0x790;
};

// The attack seen with the flags read here (game/UnkEmmyGrabSamusAttack.h stops at +0x6b0).
void fn_710050802c(UnkGrabAttack_b58a3* attack) {
    auto* self = reinterpret_cast<UnkGrabAttack_l50802c*>(attack);
    auto* ai = static_cast<UnkEmmyAI_l50802c*>(self->owner->field_0x240);
    if (ai && fn_710009d50c(ai->vf_0x0(), fn_710053b934())) {
        UnkReflObject_l50802c* cc = ai->char_class;
        if (cc && fn_710009d50c(cc->vf_0x0(), fn_710051e010())) {
            const UnkEmmyTunable_l50802c& tunable = reinterpret_cast<const UnkEmmyTunable_l50802c&>(g_unk_71726e0aa8);
            f32 value = self->field_0x790 ? tunable.field_0xf0 : tunable.field_0xe8;
            fn_710054efb0(reinterpret_cast<UnkEmmyMsgAI_A3_b64*>(ai), self->field_0x702 ? 4 : 3, value);
            ai->vf_0x820(self->field_0x790);
            fn_7100547428(reinterpret_cast<UnkEmmyActor_b55*>(ai), 1,
                          reinterpret_cast<UnkActor*>(fn_7100dec788(g_unk_7101d47310)), true);
            if (tunable.field_0x59)
                fn_7100544a34(reinterpret_cast<UnkEmmyActor_b55*>(ai), g_unk_71726df1a0, true);
        }
    }
    if (self->field_0x703)
        fn_7100df3418(g_unk_7101d47310, true, false, nullptr);
}
