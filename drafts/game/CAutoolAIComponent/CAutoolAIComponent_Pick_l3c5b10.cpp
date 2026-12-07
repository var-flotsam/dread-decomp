// CAutoolAIComponent: picks, among the autool components of the group's members, the one with the
// lowest pending wait, and arms it (optionally adding the tunable delay, at least one second).
// Names and layouts are placeholders.
#include <float.h>

#include "base/global/CRntVector.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkOpticHandlePtr_ovb0059 {
    WeakHandle* p;
};

void fn_710031d904(base::global::CRntVector<UnkOpticHandlePtr_ovb0059>* self,
                   const base::global::CRntVector<UnkOpticHandlePtr_ovb0059>* other);

extern base::reflection::UnkTunable g_unk_71726beb18;
__attribute__((visibility("hidden"))) extern base::reflection::CClass g_unk_71726be9d8;

using UnkHandleList_l3c5b10 = base::global::CRntVector<UnkOpticHandlePtr_ovb0059>;

struct UnkAutoolTunable_l3c5b10 {
    u8 pad_0x0[0x24];
    f32 delay;
};

struct UnkAutoolGroup_l3c5b10 {
    u8 pad_0x0[0x90];
    UnkHandleList_l3c5b10 members;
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

struct UnkMember_l3c5b10 {
    u8 pad_0x0[0x240];
    UnkAutoolAI_l3c5b10* autool;
};

static inline const base::reflection::CClass* AutoolClass() {
    fn_71003c2a94();
    return &g_unk_71726be9d8;
}

static inline bool IsAutool(UnkAutoolAI_l3c5b10* component) {
    const base::reflection::CClass* type = component->refl_GetDynamicClass();
    return fn_710009d50c(type, AutoolClass());
}

// Keeps the waiting autool with the lowest wait; one that is not waiting ends the search with none.
static inline bool Consider(UnkMember_l3c5b10* member, UnkAutoolAI_l3c5b10*& chosen, f32& lowest) {
    if (!member)
        return true;
    UnkAutoolAI_l3c5b10* autool = member->autool;
    if (!autool || !IsAutool(autool))
        return true;
    if (!autool->waiting) {
        chosen = nullptr;
        return false;
    }
    if (autool->wait < lowest) {
        lowest = autool->wait;
        chosen = autool;
    }
    return true;
}

void fn_71003c5b10(UnkAutoolAI_l3c5b10* self, bool add_delay) {
    UnkAutoolAI_l3c5b10* chosen = self;
    UnkAutoolGroupRef_l3c5b10* ref = self->field_0x14760;
    if (ref && ref->group) {
        alignas(8) u8 storage[sizeof(UnkHandleList_l3c5b10)];
        UnkHandleList_l3c5b10* members = reinterpret_cast<UnkHandleList_l3c5b10*>(storage);
        fn_710031d904(members, &ref->group->members);

        f32 lowest = FLT_MAX;
        UnkOpticHandlePtr_ovb0059* end = members->data + members->count;
        for (UnkOpticHandlePtr_ovb0059* it = members->data; it != end; ++it) {
            WeakHandle* handle = it->p;
            if (handle)
                ++handle->ref_count;
            UnkWeakTarget* target = handle ? handle->target : nullptr;
            bool keep_going = Consider(reinterpret_cast<UnkMember_l3c5b10*>(target), chosen, lowest);
            if (handle && --handle->ref_count == 0)
                handle->vf_0x10();
            if (!keep_going)
                break;
        }

        if (members->data) {
            for (u32 i = 0; i < members->count; ++i) {
                if (WeakHandle* handle = members->data[i].p) {
                    if (--handle->ref_count == 0)
                        handle->vf_0x10();
                }
            }
            members->Free();
        }
        if (!chosen)
            return;
    }

    f32 wait = chosen->wait;
    chosen->waiting = false;
    if (add_delay) {
        const UnkAutoolTunable_l3c5b10* tunable =
            reinterpret_cast<const UnkAutoolTunable_l3c5b10*>(&g_unk_71726beb18);
        wait = tunable->delay + (!(wait < 0.0f) ? wait : 0.0f);
        chosen->wait = wait;
    }
    chosen->armed = true;
    chosen->wait = !(wait < 1.0f) ? wait : 1.0f;
}
