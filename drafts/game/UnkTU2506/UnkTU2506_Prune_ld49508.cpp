// Unit 2506: prunes the group array: drops records whose object is gone, notifies and drops records whose
// value differs from the given one, and removes groups whose object is gone or that end up empty.
// Names and layouts are placeholders.
#include "game/UnkGroupArray_ovb0244.h"
#include "game/UnkTU365.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkDispatcher;
struct UnkEvent_d35cfc;

s32 fn_7100d35e34(UnkDispatcher* self, UnkEvent_d35cfc* event);
char* fn_7100d4a2e4(char*, char*);
void fn_7100d4b4b0(UnkSlotGroup_ovb0244* self);
void fn_7100d47434(UnkGroupArray_ovb0244* self, UnkSlotGroup_ovb0244* group);

// A counted reference assigned through fn_7100d4a2e4.
struct UnkHandleRef_d49508 {
    void* ptr;

    UnkHandleRef_d49508& operator=(const UnkHandleRef_d49508& other) {
        fn_7100d4a2e4(reinterpret_cast<char*>(this), reinterpret_cast<char*>(const_cast<UnkHandleRef_d49508*>(&other)));
        return *this;
    }
};

// A slot assigned through fn_71002a5d1c.
struct UnkSlotRef_d49508 {
    void* ptr;

    UnkSlotRef_d49508& operator=(const UnkSlotRef_d49508& other) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&other));
        return *this;
    }
};

#pragma pack(push, 4)
struct UnkLinkRecord_d49508 {
    UnkHandleRef_d49508 handle;  // the weak handle of the linked object
    UnkHandleRef_d49508 ref_0x8;
    UnkHandleRef_d49508 ref_0x10;
    UnkSlotRef_d49508 slot_0x18;
    UnkSlotRef_d49508 slot_0x20;
    u64 field_0x28;
    u32 field_0x30;
    u64 field_0x34;
    u32 field_0x3c;
    u64 field_0x40;
    u64 field_0x48;
    u32 field_0x50;
    u32 field_0x54;
    u32 field_0x58;
    u32 pad_0x5c;
    u64 field_0x60;
    f32 value;
    u32 pad_0x6c;

    UnkLinkRecord_d49508& operator=(const UnkLinkRecord_d49508& other) {
        handle = other.handle;
        ref_0x8 = other.ref_0x8;
        ref_0x10 = other.ref_0x10;
        slot_0x18 = other.slot_0x18;
        slot_0x20 = other.slot_0x20;
        field_0x28 = other.field_0x28;
        field_0x30 = other.field_0x30;
        field_0x34 = other.field_0x34;
        field_0x3c = other.field_0x3c;
        field_0x40 = other.field_0x40;
        field_0x48 = other.field_0x48;
        field_0x50 = other.field_0x50;
        field_0x54 = other.field_0x54;
        field_0x58 = other.field_0x58;
        field_0x60 = other.field_0x60;
        value = other.value;
        return *this;
    }
};
static_assert(sizeof(UnkLinkRecord_d49508) == 0x70, "record size");

struct UnkLinkGroup_d49508 {
    u32 count;
    UnkLinkRecord_d49508 items[128];

    UnkLinkRecord_d49508* Begin() { return items; }
    UnkLinkRecord_d49508* End() { return Begin() + count; }

    // Removes `it`, moving the records after it down by one.
    void Erase(UnkLinkRecord_d49508* it) {
        for (UnkLinkRecord_d49508* next = it + 1; next != End(); ++next)
            next[-1] = *next;
        fn_7100d4b4b0(reinterpret_cast<UnkSlotGroup_ovb0244*>(this));
    }
};
#pragma pack(pop)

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

void fn_7100d49508(UnkLinkOwner_d49508* self, f32 value) {
    UnkLinkArray_d49508* array = &self->links;
    UnkLinkGroup_d49508* group = array->groups;
    WeakHandle** handle = array->handles;
    while (group != array->End()) {
        UnkWeakTarget* target = TargetOf(*handle);
        if (target) {
            UnkLinkRecord_d49508* it = group->Begin();
            while (it != group->End()) {
                if (!TargetOf(it->handle.ptr)) {
                    group->Erase(it);
                    continue;
                }
                if (it->value != value) {
                    fn_7100d35e34(reinterpret_cast<UnkDispatcher*>(target),
                                  reinterpret_cast<UnkEvent_d35cfc*>(&it->ref_0x8));
                    group->Erase(it);
                    if (it == group->End())
                        break;
                }
                ++it;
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
