// CTutoEnterLogicAction unit: the action's update (fn_7100a58974). Resolves its target link once, then
// while the action is on hands the target's component to the tutorial GUI: shows the popup or the tutorial
// text (+0x18) and sends the +0x80 string as a log message; off, it closes the tutorial. Names and layouts
// are placeholders.
#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/CTriggerLogicAction.h"
#include "game/CTutoEnterLogicAction.h"
#include "game/GUI/CPopUpComposition.h"
#include "game/GUI/CTutorialComposition.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

struct UnkTutoExitAction_b47;
struct UnkMlogMessage_b42a1;

struct UnkRefl_fn_7100a58d88;
template <>
base::reflection::ReflectedObject*
base::reflection::refl_FindTyped<UnkRefl_fn_7100a58d88>(void*);

struct UnkPlayerState_la58974 {
    u8 pad_0x0[0x70];
    s32 field_0x70;
};
UnkPlayerState_la58974* fn_7100a58cac(UnkPlayer* player);
void fn_7100cab24c(void* component);
void fn_7100cab230(void* component);

struct UnkMlogMessage_la58974 {
    u32 kind;
    CStrId text;
    base::global::CRntVector<base::UnkStrIdMember> args;

    UnkMlogMessage_la58974(u32 k, const CStrId& t) : kind(k), text(t), args(0xc) {}
    inline ~UnkMlogMessage_la58974() { args.Free(); }
};

struct UnkTutoEnterAction_la58974 {
    u8 pad_0x0[0x10];
    bool on;       // 0x10
    bool popup;    // 0x11
    u8 pad_0x12[6];
    CStrId text;   // 0x18
    u8 pad_0x20[0x30];  // 0x20 (the source link is at 0x28)
    u32 state;     // 0x50
    u8 pad_0x54[4];
    base::CountedRef handle;  // 0x58
    CStrId name;              // 0x60
    void* reg;                // 0x68
    u8 pad_0x70[0x10];
    CStrId message;           // 0x80
};

static inline char* At(void* p, u32 off) {
    return *reinterpret_cast<char**>(reinterpret_cast<char*>(p) + off);
}

// CLEANUP(steering): barrier: keeps the second load of the actor pointer after its null test
void fn_7100a58974(UnkTutoEnterAction_la58974* self) {
    if (UnkPlayer* player = fn_7100dec788(g_unk_7101d47310)) {
        if (fn_7100a58cac(player)->field_0x70 == 2)
            return;
    }
    if (self->state == 1) {
        {
            UnkRefPtr fresh = fn_710023b580(reinterpret_cast<char*>(self) + 0x28);
            fn_7100234f78(&self->handle, reinterpret_cast<const base::CountedRef*>(&fresh));
        }
        self->state = 2;
    }
    void* comp = nullptr;
    if (base::RefCounted* target = self->handle.ptr) {
        if (At(target, 0x10)) {
            // the actor pointer is loaded again after its null test, not reused from it
            asm("" : "+r"(target));
            comp = base::reflection::refl_FindTyped<UnkRefl_fn_7100a58d88>(At(target, 0x10));
        }
    }
    if (!self->on) {
        if (comp)
            fn_7100cab24c(comp);
        if (void* holder = g_unk_7101d47310->field_0x2270) {
            if (auto* tuto = reinterpret_cast<UnkTutorialComposition*>(At(holder, 0x10))) {
                reinterpret_cast<void (*)(void*, s32)>((*reinterpret_cast<void***>(tuto))[0x1e0 / 8])(tuto, 0);
                fn_7100b8903c(tuto, nullptr);
            }
        }
        return;
    }
    if (self->popup) {
        if (void* holder = g_unk_7101d47310->field_0x2258) {
            if (void* popup = At(holder, 0x10))
                fn_7100b5fd6c(popup, reinterpret_cast<base::global::StringPoolEntry**>(&self->text),
                              &self->name, true, false);
        }
    } else if (void* holder = g_unk_7101d47310->field_0x2270) {
        if (auto* tuto = reinterpret_cast<UnkTutorialComposition*>(At(holder, 0x10))) {
            if (self->name.data != &g_string_pool->empty) {
                if (self->reg) {
                    fn_71004567dc(&self->reg, &self->reg);
                    self->reg = nullptr;
                }
                self->reg = reinterpret_cast<char*>(tuto) + 0x230;
                fn_7100a58e80(self->reg, &self->reg);
            }
            fn_7100b88f10(tuto, &self->text);
        }
    }
    if (comp)
        fn_7100cab230(comp);
    if (self->message.data != &g_string_pool->empty) {
        CStrId id(self->message);
        UnkMlogMessage_la58974 message(2, id);
        fn_7100456b7c(reinterpret_cast<u8*>(g_unk_7101d47310) + 0x2128,
                      reinterpret_cast<const UnkMlogMessage_b42a1*>(&message));
    }
}
