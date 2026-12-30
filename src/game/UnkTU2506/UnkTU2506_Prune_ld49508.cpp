// Unit 2506: prunes the group array: drops records whose object is gone, notifies and drops records whose
// value differs from the given one, and removes groups whose object is gone or that end up empty.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "game/UnkGroupArray_ovb0244.h"
#include "game/UnkHitArray_l9ebbd8.h"
#include "game/UnkTU2506.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkDispatcher;
struct UnkEvent_d35cfc;

s32 fn_7100d35e34(UnkDispatcher* self, UnkEvent_d35cfc* event);
void fn_7100d4b4b0(UnkSlotGroup_ovb0244* self);
UnkSlotGroup_ovb0244* fn_7100d47434(UnkGroupArray_ovb0244* self, UnkSlotGroup_ovb0244* group);

// A counted reference to a weak handle, assigned out of line.
struct UnkHandleRef_d49508 : base::CountedRef {
    UnkHandleRef_d49508& operator=(const UnkHandleRef_d49508& other) asm("fn_7100d4a2e4");
};

// What the listeners are told (fn_7100d4b638 is its assignment): two counted references, the hit and two words.
struct UnkLinkEvent_d49508 {
    UnkHandleRef_d49508 ref_0x0;
    UnkHandleRef_d49508 ref_0x8;
    UnkHitEntry_l9ebbd8 hit;  // 0x10
    u32 field_0x58;
    u32 field_0x5c;

    // The hit's members one by one, not through its own assignment: written that way the compiler keeps the whole
    // assignment inside the erase loop, as the original does.
    UnkLinkEvent_d49508& operator=(const UnkLinkEvent_d49508& other) {
        if (this != &other) {
            ref_0x0 = other.ref_0x0;
            ref_0x8 = other.ref_0x8;
            hit.object = other.hit.object;
            hit.field_0x8 = other.hit.field_0x8;
            hit.id = other.hit.id;
            hit.point = other.hit.point;
            hit.field_0x20 = other.hit.field_0x20;
            hit.normal = other.hit.normal;
            hit.field_0x38 = other.hit.field_0x38;
            hit.flags = other.hit.flags;
            hit.field_0x40 = other.hit.field_0x40;
            field_0x58 = other.field_0x58;
            field_0x5c = other.field_0x5c;
        }
        return *this;
    }
};

// A record: the weak handle of the linked object, the event and the time it was last seen.
struct UnkLinkRecord_d49508 {
    UnkHandleRef_d49508 handle;
    UnkLinkEvent_d49508 event;  // 0x8
    f32 value;                  // 0x68
};
static_assert(sizeof(UnkLinkRecord_d49508) == 0x70, "record size");

// Up to 128 records, stored in place after their count.
struct UnkLinkGroup_d49508 {
    u32 count;
    u8 storage[128 * sizeof(UnkLinkRecord_d49508)];  // 0x4

    UnkLinkRecord_d49508* begin() { return reinterpret_cast<UnkLinkRecord_d49508*>(storage); }
    UnkLinkRecord_d49508* end() { return begin() + count; }
    // Removes `it`, moving the records after it down by one.
    void Erase(UnkLinkRecord_d49508* it) {
        UnkLinkRecord_d49508* to = it;
        for (UnkLinkRecord_d49508* from = it + 1; from != end(); ++from, ++to)
            *to = *from;
        fn_7100d4b4b0(reinterpret_cast<UnkSlotGroup_ovb0244*>(this));
    }
};
static_assert(sizeof(UnkLinkGroup_d49508) == 0x3804, "group size");

struct UnkLinkArray_d49508 {
    UnkLinkGroup_d49508* groups;
    WeakHandle** handles;
    u32 count;

    UnkLinkGroup_d49508* End() { return &groups[count]; }

    // Removes `group` (fn_7100d47434 moves the last group into its place).
    void Erase(UnkLinkGroup_d49508* group) {
        fn_7100d47434(reinterpret_cast<UnkGroupArray_ovb0244*>(this), reinterpret_cast<UnkSlotGroup_ovb0244*>(group));
    }
};

struct UnkLinkOwner_d49508 {
    u8 pad_0x0[0xf0];
    UnkLinkArray_d49508 links;
};

// The object a weak handle points at, or null.
static inline UnkWeakTarget* TargetOf(const void* handle) {
    const WeakHandle* weak = static_cast<const WeakHandle*>(handle);
    return weak ? weak->target : nullptr;
}

void fn_7100d49508(UnkWorld_ld47a40* world, f32 time) {
    UnkLinkOwner_d49508* self = reinterpret_cast<UnkLinkOwner_d49508*>(world);
    UnkLinkArray_d49508* array = &self->links;
    UnkLinkGroup_d49508* group = array->groups;
    WeakHandle** handle = array->handles;
    while (group != array->End()) {
        UnkWeakTarget* target = TargetOf(*handle);
        if (target) {
            UnkLinkRecord_d49508* it = group->begin();
            while (it != group->end()) {
                if (!TargetOf(it->handle.ptr)) {
                    group->Erase(it);
                } else {
                    if (it->value != time) {
                        fn_7100d35e34(reinterpret_cast<UnkDispatcher*>(target),
                                      reinterpret_cast<UnkEvent_d35cfc*>(&it->event));
                        group->Erase(it);
                        if (it == group->end())
                            break;
                    }
                    ++it;
                }
            }
            if (group->count != 0) {
                ++group;
                ++handle;
                continue;
            }
        }
        array->Erase(group);
        if (group == array->End())
            return;
    }
}
