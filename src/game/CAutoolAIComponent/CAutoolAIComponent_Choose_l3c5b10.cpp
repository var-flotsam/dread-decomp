// CAutoolAIComponent: picks the autool of the group's members with the lowest pending wait (this one
// without a group) and arms it, optionally adding the tunable delay.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <float.h>

#include "base/global/CRntVector.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game_s2/UnkRefPtr.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkOpticHandlePtr_ovb0059;

void fn_710031d904(base::global::CRntVector<UnkOpticHandlePtr_ovb0059>* self,
                   const base::global::CRntVector<UnkOpticHandlePtr_ovb0059>* other);

extern base::reflection::UnkTunable g_tunable_char_class_autool_ai_component;
__attribute__((visibility("hidden"))) extern base::reflection::CClass g_unk_71726be9d8;

struct UnkAutoolTunable_l3c5b10 {
    u8 pad_0x0[0x24];
    f32 delay;
};

struct UnkMember_l3c5b10 {
    u8 pad_0x0[0x240];
    base::reflection::ReflectedObject* ai;  // its autool component, if that is what it is
};

// The list of members: a CRntVector of counted references, copied by the out-of-line copy constructor.
struct UnkMemberList_l3c5b10 {
    typedef base::global::CRntVector<UnkRefPtr> Vector;

    alignas(Vector) u8 storage[sizeof(Vector)];

    Vector& Get() { return *reinterpret_cast<Vector*>(storage); }

    explicit UnkMemberList_l3c5b10(const Vector& other) {
        fn_710031d904(reinterpret_cast<base::global::CRntVector<UnkOpticHandlePtr_ovb0059>*>(storage),
                      reinterpret_cast<const base::global::CRntVector<UnkOpticHandlePtr_ovb0059>*>(&other));
    }
    ~UnkMemberList_l3c5b10() { Get().Free(); }
};

struct UnkAutoolGroup_l3c5b10 {
    u8 pad_0x0[0x90];
    base::global::CRntVector<UnkRefPtr> members;
};

struct UnkAutoolGroupRef_l3c5b10 {
    u8 pad_0x0[0x10];
    UnkAutoolGroup_l3c5b10* group;
};

struct UnkAutoolAI_l3c5b10 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x14758];
    UnkAutoolGroupRef_l3c5b10* field_0x14760;
    u8 pad_0x14768[9];
    bool waiting;
    bool armed;
    u8 pad_0x14773;
    f32 wait;
};
static_assert(__builtin_offsetof(UnkAutoolAI_l3c5b10, field_0x14760) == 0x14760, "");
static_assert(__builtin_offsetof(UnkAutoolAI_l3c5b10, waiting) == 0x14771, "");
static_assert(__builtin_offsetof(UnkAutoolAI_l3c5b10, wait) == 0x14774, "");

static inline const base::reflection::CClass* AutoolClass() {
    fn_71003c2a94();
    return &g_unk_71726be9d8;
}

static inline bool IsAutool(base::reflection::ReflectedObject* component) {
    const base::reflection::CClass* type = component->refl_GetDynamicClass();
    return fn_710009d50c(type, AutoolClass());
}

// Makes `member` the chosen one when it is the autool with the lowest wait so far. One that is not waiting
// ends the search with none chosen.
static inline void Consider(UnkMember_l3c5b10* member, UnkAutoolAI_l3c5b10*& chosen, f32& lowest, bool& more) {
    if (!member)
        return;
    base::reflection::ReflectedObject* ai = member->ai;
    if (!ai || !IsAutool(ai))
        return;
    UnkAutoolAI_l3c5b10* autool = static_cast<UnkAutoolAI_l3c5b10*>(ai);
    if (!autool->waiting) {
        chosen = nullptr;
        more = false;
        return;
    }
    if (autool->wait < lowest) {
        lowest = autool->wait;
        chosen = autool;
    }
}

static inline f32 AtLeast(f32 value, f32 least) {
    return !(value < least) ? value : least;
}

void fn_71003c5b10(UnkAutoolAI_l3c5b10* self, bool add_delay) {
    UnkAutoolAI_l3c5b10* chosen = self;
    UnkAutoolGroupRef_l3c5b10* ref = self->field_0x14760;
    if (ref && ref->group) {
        f32 lowest = FLT_MAX;
        UnkMemberList_l3c5b10 members(ref->group->members);
        for (UnkRefPtr entry : members.Get()) {
            WeakHandle* handle = static_cast<WeakHandle*>(entry.ptr);
            bool more = true;
            Consider(handle ? reinterpret_cast<UnkMember_l3c5b10*>(handle->target) : nullptr, chosen, lowest, more);
            if (!more)
                break;
        }
    }

    if (chosen) {
        chosen->waiting = false;
        if (add_delay) {
            f32 pending = AtLeast(chosen->wait, 0.0f);
            chosen->wait = reinterpret_cast<const UnkAutoolTunable_l3c5b10*>(&g_tunable_char_class_autool_ai_component)->delay + pending;
        }
        chosen->armed = true;
        chosen->wait = AtLeast(chosen->wait, 1.0f);
    }
}
