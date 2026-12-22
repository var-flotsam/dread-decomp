// CAccessPointComponent unit: the doors linked to the access point are opened, or closed until its user's animation
// ends (fn_7100a6e05c), when the name given is its user's; the reflected setter that reads the current entry's name
// from the stream (fn_7100a70b74) and an event callback (fn_7100a73c74) use it. Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAbilityShinespark.h"
#include "game/CAnimationComponent.h"
#include "game/CBlackboard.h"
#include "game/CCharClassEventScenarioComponent.h"
#include "game/CScenario.h"
#include "game/CUsableComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkLink_71007b0e04.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU367.h"
#include "game/UnkTU437.h"
#include "game/UnkTU56.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTypedValue.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

bool fn_71008d5e28(UnkDoorLock* door);
bool fn_71008d1e10(UnkDoorLock* door);
u32 fn_7100a74590(char* p0, char* p1);

struct UnkAccessPointOwner_la70b74 {
    u8 pad_0x0[0x30];
    CStrId name;  // 0x30
};

struct UnkAccessPointValue_la70b74 {
    UnkPropertyName name;
    u64 field_0x8;
};

struct UnkAccessPointEntry_la70b74 {
    u8 pad_0x0[0x28];
};

struct UnkAccessPointDoor_la70b74 {
    u8 pad_0x0[0x40c];
    u32 field_0x40c;
};

// A listener on an animation: the callback with its context, and the weak handle of what it listens to.
struct UnkAccessPointListener_la70b74 {
    void** vtable;
    void* context;                    // 0x8
    u32 (*callback)(char*, char*);    // 0x10
    UnkWeakRef ref;                   // 0x18

    // Stops listening to the animation the handle points at, and drops the handle.
    void Detach() {
        if (WeakHandle* h = ref.handle) {
            if (UnkWeakTarget* target = h->target)
                fn_710117b3f0(target, this);
            ResetRef(&ref.handle);
        }
    }
    // Listens to `animation` instead.
    void Attach(UnkWeakTarget* animation) {
        Detach();
        if (animation) {
            fn_7100316018(animation, &ref);
            fn_710117b3e8(ref.handle ? ref.handle->target : nullptr, this);
        }
    }
};

struct UnkAccessPoint_la70b74 {
    u8 pad_0x0[0x18];
    UnkAccessPointOwner_la70b74* owner;  // 0x18
    u8 pad_0x20[0x10];
    UnkAccessPointOwner_la70b74* user;  // 0x30
    u8 pad_0x38[0x498];
    UnkAccessPointValue_la70b74* values;  // 0x4d0
    u64* keys;  // 0x4d8
    u32 count;  // 0x4e0
    u8 pad_0x4e4[0xac];
    bool used;  // 0x590
    u8 pad_0x591[7];
    CStrId current;  // 0x598
    base::global::CRntDictionary<CStrId, UnkAccessPointEntry_la70b74> entries;  // 0x5a0
    u8 pad_0x5e8[0x290];
    UnkAccessPointListener_la70b74 listener;  // 0x878
    UnkLinkList_71007b0e04 doors;             // 0x898
    u8 pad_0x8a4[0x79];
    u8 field_0x91d;
    u8 pad_0x91e[0x7a];
    bool loaded;  // 0x998
};
static_assert(__builtin_offsetof(UnkAccessPoint_la70b74, entries) == 0x5a0, "");
static_assert(__builtin_offsetof(UnkAccessPoint_la70b74, listener) == 0x878, "");
static_assert(__builtin_offsetof(UnkAccessPoint_la70b74, doors) == 0x898, "");
static_assert(__builtin_offsetof(UnkAccessPoint_la70b74, field_0x91d) == 0x91d, "");
static_assert(__builtin_offsetof(UnkAccessPoint_la70b74, loaded) == 0x998, "");

// What the link refers to, or null; its handle is resolved on first use.
static inline UnkWeakTarget* LinkTarget(UnkAccessLink_la6e354* link) {
    if (link->state == 1) {
        {
            base::UnkRefPtrMember ref = fn_7100353be8(link->source);
            fn_710031d208(&link->handle, reinterpret_cast<const base::CountedRef*>(&ref));
        }
        link->state = 2;
    }
    auto* handle = reinterpret_cast<WeakHandle*>(link->handle.ptr);
    return handle ? handle->target : nullptr;
}

// Closes the door under `id`.
static inline void CloseDoor(UnkDoorLock* door, CStrId id) {
    fn_71008d586c(door, true, false, &id);
}

// When `name` is the user's: opens each linked door that can be opened and closes the others, listening once to
// the first door animation that is not already playing.
bool fn_7100a6e05c(UnkAccessPoint_la70b74* self, CStrId name) {
    if (!(self->user->name == name))
        return false;
    bool listening = false;
    for (u32 i = 0; i < self->doors.count; ++i) {
        UnkWeakTarget* target = LinkTarget(fn_71007b0e04(&self->doors, i));
        UnkDoorLock* door = fn_71002af860(target);
        if (!door)
            continue;
        UnkWeakTarget* animation = fn_71007e4924(target);
        if (animation && !fn_71008d5e28(door)) {
            bool playing = fn_710117ae38(reinterpret_cast<UnkAnimationComponent*>(animation),
                                         GameManagerIdTable().field_0xb10.data->Key(), false);
            if (!listening && !playing) {
                self->listener.context = self;
                self->listener.callback = fn_7100a74590;
                self->listener.Attach(animation);
                listening = true;
            }
        }
        if (fn_71008d1e10(door)) {
            fn_71008d498c(reinterpret_cast<UnkDoorLife_b44a2*>(door), true, false, false);
            reinterpret_cast<UnkAccessPointDoor_la70b74*>(door)->field_0x40c = 2;
        } else {
            CloseDoor(door, CStrId::Empty());
        }
    }
    return false;
}

// Stores the bool at `value` under `name` in the blackboard section `section` names (unless the
// blackboard is locked).
static inline void SetSectionBool(CBlackboard* blackboard, const CStrId& section, bool* value, UnkPropertyName* name) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<bool>();
            v.value = value;
            fn_7100332c80(s, name, &v);
        }
    }
}

// Reads a name from the stream, the first time only. An empty name clears +0x91d and marks the component used; a
// name the dictionary at +0x5a0 knows becomes the current one. The used flag then goes to the scenario's section.
bool fn_7100a70b74(char* object, const void* stream) {
    auto* self = reinterpret_cast<UnkAccessPoint_la70b74*>(object);
    char text[128];
    CRntFile_ReadFormat(const_cast<void*>(stream), "s", text);
    CStrId id(text, true);
    if (self->loaded)
        return true;
    self->loaded = true;
    if (id.data == &g_string_pool->empty) {
        self->field_0x91d = 0;
        self->used = true;
        return true;
    }
    if (self->entries.Find(id)) {
        self->current = id;
        self->used = false;
    }
    fn_7100a6e05c(self, self->owner->name);
    UnkGameManager* manager = g_unk_7101d47310;
    if (!manager->field_0x608)
        return true;
    CBlackboard* blackboard = &manager->field_0x968;
    CStrId section_id = fn_71011a2fbc(manager->field_0x608);
    u64 index = 0;
    u32 count = self->count;
    if (count) {
        u64* keys = self->keys;
        u64 key = (u64)reinterpret_cast<UnkProperty*>(g_unk_7172753148)->name.data;
        for (; index != count; ++index) {
            if (keys[index] == key)
                break;
        }
    }
    UnkAccessPointValue_la70b74* values = self->values;
    SetSectionBool(blackboard, section_id, &self->used, &values[index].name);
    return true;
}

// The event callback: hands on a copy of the event's id.
bool fn_7100a73c74(UnkAccessPoint_la70b74* self, const CStrId& id) {
    fn_7100a6e05c(self, id);
    return false;
}
