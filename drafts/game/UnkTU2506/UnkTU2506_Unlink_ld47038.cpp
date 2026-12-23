// Unit 2506: removes an object's group from the group array, first taking every record that links it to
// another group out of that group (notifying both sides). Names and layouts are placeholders.
#include "game/UnkGroupArray_ovb0244.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkDispatcher;
struct UnkEvent_d35cfc;

s32 fn_7100d35e34(UnkDispatcher* self, UnkEvent_d35cfc* event);
char* fn_7100d4a2e4(char*, char*);
char* fn_7100d4b638(char* p0, char* p1);
void fn_7100d4b4b0(UnkSlotGroup_ovb0244* self);
UnkSlotGroup_ovb0244* fn_7100d47434(UnkGroupArray_ovb0244* self, UnkSlotGroup_ovb0244* group);

struct UnkGroupOwner_ld47038 {
    u8 pad_0x0[0xf0];
    UnkGroupArray_ovb0244 groups;
};

// A counted reference to a weak handle.
struct UnkWeakRef_ld47038 {
    WeakHandle* handle;

    explicit UnkWeakRef_ld47038(WeakHandle* h) : handle(h) {
        if (handle)
            ++handle->ref_count;
    }
    ~UnkWeakRef_ld47038() {
        if (handle) {
            if (--handle->ref_count == 0)
                handle->vf_0x10();
        }
    }
    UnkWeakTarget* Get() const { return handle ? handle->target : nullptr; }
};

// The object a weak handle points at, or null.
static inline UnkWeakTarget* TargetOf(const void* handle) {
    const WeakHandle* weak = static_cast<const WeakHandle*>(handle);
    return weak ? weak->target : nullptr;
}

// The group whose handle points at `target`, or the end of the array.
static inline UnkSlotGroup_ovb0244* FindGroup(UnkGroupArray_ovb0244* array, UnkWeakTarget* target) {
    for (u32 i = 0; i < array->count; ++i) {
        if (TargetOf(array->handles[i]) == target)
            return &array->groups[i];
    }
    return &array->groups[array->count];
}

static inline UnkSlotGroup_ovb0244* EndGroup(UnkGroupArray_ovb0244* array) {
    return &array->groups[array->count];
}

// The first record of the group whose first reference points at the key's object, or the group's end.
static inline UnkSlotRecord_ovb0244* FindRecord(UnkSlotGroup_ovb0244* group, const UnkWeakRef_ld47038& key) {
    UnkSlotRecord_ovb0244* it = group->items;
    for (UnkSlotRecord_ovb0244* last = group->items + group->count; it != last; ++it) {
        if (TargetOf(it->refs[0].ptr) == key.Get())
            break;
    }
    return it;
}

void fn_7100d47038(UnkGroupOwner_ld47038* self, UnkWeakTarget* target) {
    UnkGroupArray_ovb0244* array = &self->groups;
    UnkSlotGroup_ovb0244* group = FindGroup(array, target);
    if (group == EndGroup(array))
        return;

    UnkWeakRef_ld47038 key(GetWeakHandle(target));

    UnkSlotRecord_ovb0244* end = group->items + group->count;
    for (UnkSlotRecord_ovb0244* item = group->items; item != end; ++item) {
        UnkSlotGroup_ovb0244* other = FindGroup(array, TargetOf(item->refs[0].ptr));
        if (other == EndGroup(array))
            continue;

        UnkSlotRecord_ovb0244* link = FindRecord(other, key);
        if (link == other->items + other->count)
            continue;

        fn_7100d35e34(reinterpret_cast<UnkDispatcher*>(key.Get()),
                      reinterpret_cast<UnkEvent_d35cfc*>(&item->refs[1]));
        fn_7100d35e34(reinterpret_cast<UnkDispatcher*>(TargetOf(item->refs[0].ptr)),
                      reinterpret_cast<UnkEvent_d35cfc*>(&link->refs[1]));

        UnkSlotRecord_ovb0244* last = &other->items[other->count - 1];
        if (last != link) {
            fn_7100d4a2e4(reinterpret_cast<char*>(link), reinterpret_cast<char*>(last));
            fn_7100d4b638(reinterpret_cast<char*>(&link->refs[1]), reinterpret_cast<char*>(&last->refs[1]));
            link->value = last->value;
        }
        fn_7100d4b4b0(other);
        if (other->count == 0)
            fn_7100d47434(array, other);
    }

    fn_7100d47434(array, FindGroup(array, target));
}
