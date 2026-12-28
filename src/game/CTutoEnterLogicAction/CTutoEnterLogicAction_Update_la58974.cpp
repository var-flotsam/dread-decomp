// CTutoEnterLogicAction unit (tools/tu_map.py unit 1576): the action's update. Unless the player's state forbids
// it, an action that is on shows its pop-up or its tutorial text, tells the linked actor's component and
// logs its message; one that is off closes the tutorial.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/CTutoEnterLogicAction.h"
#include "game/GUI/CPopUpComposition.h"
#include "game/GUI/CTutorialComposition.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

struct UnkRefl_fn_7100a58cac;
template <>
base::reflection::ReflectedObject* base::reflection::refl_FindTyped<UnkRefl_fn_7100a58cac>(void*);
struct UnkRefl_fn_7100a58d88;
template <>
base::reflection::ReflectedObject* base::reflection::refl_FindTyped<UnkRefl_fn_7100a58d88>(void*);

void fn_7100cab230(void* component);
void fn_7100cab24c(void* component);

struct UnkPlayerState_la58974 {
    u8 pad_0x0[0x70];
    u32 field_0x70;
};

// The game manager's view holding the message log's callbacks.
struct UnkGameManagerMlog_la58974 {
    u8 pad_0x0[0x2128];
    u8 field_0x2128[1];
};

// The tutorial composition: its slot 0x1e0 and the callback set at +0x230.
struct UnkTutorial_la58974 {
    void** vtable;
    u8 pad_0x8[0x230 - 0x8];
    u8 callbacks[1];  // 0x230

    void SetShown(bool shown) {
        reinterpret_cast<void (*)(UnkTutorial_la58974*, bool)>(vtable[0x1e0 / 8])(this, shown);
    }
    UnkTutorialComposition* Composition() { return reinterpret_cast<UnkTutorialComposition*>(this); }
};

// A GUI reference: the composition is at +0x10.
template <class T>
struct UnkGuiRef_la58974 {
    u8 pad_0x0[0x10];
    T* object;  // 0x10
};

// A message-log entry: its kind, its text id and the ids of its arguments.
struct UnkMlogMessage_la58974 {
    u32 kind;
    CStrId text;
    base::global::CRntVector<base::UnkStrIdMember> args;

    UnkMlogMessage_la58974(u32 k, const CStrId& t) : kind(k), text(t), args(0xc) {}
    inline ~UnkMlogMessage_la58974() { args.Free(); }
};

struct UnkTutoCounted_la58974 : base::RefCounted {
    void* target;  // 0x10
};

// A link resolved from its source on first use (state 1 becomes 2).
struct UnkTutoLink_la58974 {
    void* vtable;
    u8 source[0x28];          // 0x8
    u32 state;                // 0x30
    base::CountedRef handle;  // 0x38

    UnkTutoCounted_la58974* Resolve() {
        if (state == 1) {
            {
                UnkRefPtr fresh = fn_710023b580(source);
                fn_7100234f78(&handle, reinterpret_cast<const base::CountedRef*>(&fresh));
            }
            state = 2;
        }
        return static_cast<UnkTutoCounted_la58974*>(handle.ptr);
    }
    void* Target() {
        UnkTutoCounted_la58974* counted = Resolve();
        return counted ? counted->target : nullptr;
    }
};

// The callback in a tutorial composition's set.
struct UnkTutoRegistration_la58974 {
    void* set;

    void Attach(UnkTutorial_la58974* tutorial) {
        if (set) {
            fn_71004567dc(set, &set);
            set = nullptr;
        }
        set = tutorial->callbacks;
        fn_7100a58e80(set, &set);
    }
};

struct UnkTutoEnterAction_la58974 {
    u8 pad_0x0[0x10];
    bool on;     // 0x10
    bool popup;  // 0x11
    u8 pad_0x12[6];
    CStrId text;                               // 0x18
    UnkTutoLink_la58974 link;                  // 0x20
    CStrId on_close;                           // 0x60
    UnkTutoRegistration_la58974 registration;  // 0x68
    u8 pad_0x70[0x10];
    CStrId message;  // 0x80
};
static_assert(__builtin_offsetof(UnkTutoEnterAction_la58974, message) == 0x80, "layout");

static inline UnkTutorial_la58974* Tutorial() {
    auto* ref = static_cast<UnkGuiRef_la58974<UnkTutorial_la58974>*>(g_unk_7101d47310->field_0x2270);
    return ref ? ref->object : nullptr;
}

static inline void* PopUp() {
    auto* ref = static_cast<UnkGuiRef_la58974<void>*>(g_unk_7101d47310->field_0x2258);
    return ref ? ref->object : nullptr;
}

void fn_7100a58974(UnkTutoEnterAction_la58974* self) {
    if (UnkPlayer* player = fn_7100dec788(g_unk_7101d47310)) {
        void* state = base::reflection::refl_FindTyped<UnkRefl_fn_7100a58cac>(player);
        if (static_cast<UnkPlayerState_la58974*>(state)->field_0x70 == 2)
            return;
    }
    void* component = nullptr;
    if (self->link.Target())
        component = base::reflection::refl_FindTyped<UnkRefl_fn_7100a58d88>(self->link.Target());
    if (!self->on) {
        if (component)
            fn_7100cab24c(component);
        if (UnkTutorial_la58974* tutorial = Tutorial()) {
            tutorial->SetShown(false);
            fn_7100b8903c(tutorial->Composition(), nullptr);
        }
        return;
    }
    if (self->popup) {
        if (void* popup = PopUp())
            fn_7100b5fd6c(popup, &self->text.data, &self->on_close, true, false);
    } else if (UnkTutorial_la58974* tutorial = Tutorial()) {
        if (self->on_close.data != &g_string_pool->empty)
            self->registration.Attach(tutorial);
        fn_7100b88f10(tutorial->Composition(), &self->text);
    }
    if (component)
        fn_7100cab230(component);
    if (self->message.data != &g_string_pool->empty) {
        UnkMlogMessage_la58974 message(2, CStrId(self->message));
        fn_7100456b7c(reinterpret_cast<UnkGameManagerMlog_la58974*>(g_unk_7101d47310)->field_0x2128,
                      reinterpret_cast<const UnkMlogMessage_b42a1*>(&message));
    }
}
