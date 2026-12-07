// Unit 2506 (no reliable name): files a target record under the group of its source's weak handle,
// adding the group when there is none, then updates the owner's record or appends a new one.
// Names and layouts are placeholders.
#include "base/UnkDestructors.h"
#include "game/UnkGroupArray_ovb0244.h"
#include "game/UnkTU2506.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkRec48_b0244 {
    u64 unk_0x0[9];
};

struct UnkTargetSrc_b0244 {
    UnkRefObject* field_0x0;
    UnkRefObject* field_0x8;
    UnkRec48_b0244 record;  // 0x10
    u32 field_0x58;
    u32 field_0x5c;
};

struct UnkTargetRec_b0244;

void fn_7100d48e50(UnkSlotGroup_ovb0244* self);
void fn_7100d48f88(UnkTargetRec_b0244* self, UnkWeakTarget* owner, f32 value, const UnkTargetSrc_b0244* src);
UnkSlotGroup_ovb0244* fn_7100d4ba54(UnkGroupArray_ovb0244* self, UnkRefCountedU_ovb0244** handle,
                                    UnkSlotGroup_ovb0244* source);
char* fn_7100d4a214(char* p0, char* p1);

namespace {

// A counted reference to a weak handle.
struct HandleRef {
    WeakHandle* ptr;

    HandleRef() : ptr(nullptr) {}
    explicit HandleRef(UnkRefObject* p) : ptr(static_cast<WeakHandle*>(p)) {
        if (ptr)
            ++ptr->ref_count;
    }
    ~HandleRef() {
        if (ptr) {
            if (--ptr->ref_count == 0)
                ptr->vf_0x10();
        }
    }
    UnkWeakTarget* Target() const { return ptr ? ptr->target : nullptr; }
};

// An empty group built on the stack to be appended.
struct ScratchGroup {
    u32 count;
    u8 items[sizeof(UnkSlotRecord_ovb0244) * 128];

    ScratchGroup() : count(0) {}
    ~ScratchGroup() { fn_7100d48e50(reinterpret_cast<UnkSlotGroup_ovb0244*>(this)); }
};

// A record filled by fn_7100d48f88 and copied into a group.
struct ScratchRecord {
    base::UnkRefPtrMember refs[5];
    u8 rest[0x48];
};

inline UnkWeakTarget* TargetOf(const void* handle) {
    return handle ? static_cast<const WeakHandle*>(handle)->target : nullptr;
}

inline UnkSlotGroup_ovb0244* FindGroup(UnkGroupArray_ovb0244* array, const WeakHandle* key) {
    u32 i = 0;
    for (; i < array->count; ++i) {
        if (TargetOf(array->handles[i]) == TargetOf(key))
            break;
    }
    return &array->groups[i];
}

}  // namespace

void fn_7100d481bc(void* self, UnkGroupArray_ovb0244* array, const UnkTargetSrc_b0244* src, f32 value) {
    WeakHandle* source = static_cast<WeakHandle*>(src->field_0x0);
    ++source->ref_count;
    WeakHandle* handle = GetWeakHandle(source->target);
    HandleRef key;
    AssignRef(&key.ptr, handle);
    if (--source->ref_count == 0)
        source->vf_0x10();

    if (FindGroup(array, key.ptr) == &array->groups[array->count]) {
        ScratchGroup empty;
        fn_7100d4ba54(array, reinterpret_cast<UnkRefCountedU_ovb0244**>(&key.ptr),
                      reinterpret_cast<UnkSlotGroup_ovb0244*>(&empty));
    }
    UnkSlotGroup_ovb0244* group = FindGroup(array, key.ptr);

    UnkSlotRecord_ovb0244* record;
    {
        HandleRef owner(src->field_0x8);
        UnkWeakTarget* target = owner.Target();
        UnkSlotRecord_ovb0244* end = &group->items[group->count];
        for (record = group->items; record != end; ++record) {
            if (TargetOf(record->refs[0].ptr) == target)
                break;
        }
    }

    if (group->count < 128 && record == &group->items[group->count]) {
        ScratchRecord added;
        {
            HandleRef owner(src->field_0x8);
            fn_7100d48f88(reinterpret_cast<UnkTargetRec_b0244*>(&added), owner.Target(), value, src);
        }
        fn_7100d4b2fc(reinterpret_cast<char*>(&group->items[group->count]), reinterpret_cast<char*>(&added));
        group->count++;
    } else {
        record->value = value;
        fn_7100d4a214(reinterpret_cast<char*>(&record->refs[1]),
                      reinterpret_cast<char*>(const_cast<UnkTargetSrc_b0244*>(src)));
    }
}
