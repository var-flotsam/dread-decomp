// Unit 2506: files a target record under the group kept for its owner's weak handle, making the group first
// when there is none: updates the record that reaches the same target, or appends a new one unless the group
// is full.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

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

// A counted reference to a weak handle; two of them are equal when they reach the same object.
struct UnkWeakRef_ld481bc {
    WeakHandle* handle;

    UnkWeakRef_ld481bc() = default;
    explicit UnkWeakRef_ld481bc(UnkRefObject* object) : handle(static_cast<WeakHandle*>(object)) {
        if (handle)
            ++handle->ref_count;
    }
    ~UnkWeakRef_ld481bc() {
        if (WeakHandle* h = handle) {
            if (--h->ref_count == 0)
                h->vf_0x10();
        }
    }
    // Makes a new reference refer to `h`.
    void Init(WeakHandle* h) {
        handle = nullptr;
        AssignRef(&handle, h);
    }
    UnkWeakTarget* Get() const { return handle ? handle->target : nullptr; }
};

// The same for a handle that is always there.
struct UnkHeldRef_ld481bc {
    WeakHandle* handle;

    explicit UnkHeldRef_ld481bc(UnkRefObject* object) : handle(static_cast<WeakHandle*>(object)) {
        ++handle->ref_count;
    }
    ~UnkHeldRef_ld481bc() {
        if (--handle->ref_count == 0)
            handle->vf_0x10();
    }
    UnkWeakTarget* Get() const { return handle->target; }
};

struct UnkSlotRecord_ld481bc {
    UnkWeakRef_ld481bc refs[5];
    u8 pad_0x28[0x68 - 0x28];
    f32 value;  // 0x68
    u32 pad_0x6c;

};
static_assert(sizeof(UnkSlotRecord_ld481bc) == 0x70);

// Up to 128 records, stored in place after their count.
struct UnkSlotGroup_ld481bc {
    u32 count;
    u8 storage[128 * sizeof(UnkSlotRecord_ld481bc)];  // 0x4

    UnkSlotGroup_ld481bc() : count(0) {}
    ~UnkSlotGroup_ld481bc() { fn_7100d48e50(reinterpret_cast<UnkSlotGroup_ovb0244*>(this)); }
    UnkSlotRecord_ld481bc* begin() { return reinterpret_cast<UnkSlotRecord_ld481bc*>(storage); }
    UnkSlotRecord_ld481bc* end() { return begin() + count; }
    bool IsFull() const { return count > 127; }
    // The first record whose first reference points at `wanted`, or end().
    UnkSlotRecord_ld481bc* Find(UnkWeakTarget* wanted) {
        UnkSlotRecord_ld481bc* it = begin();
        for (UnkSlotRecord_ld481bc* last = end(); it != last; ++it) {
            if (it->refs[0].Get() == wanted)
                break;
        }
        return it;
    }
};
static_assert(sizeof(UnkSlotGroup_ld481bc) == 0x3804);

// Groups keyed by a weak reference, in two parallel arrays.
struct UnkGroupMap_ld481bc {
    UnkSlotGroup_ld481bc* groups;
    UnkWeakRef_ld481bc* keys;
    u32 count;

    UnkSlotGroup_ld481bc* End() { return &groups[count]; }
    UnkSlotGroup_ld481bc* Find(WeakHandle* const& key) {
        for (u32 i = 0; i < count; ++i) {
            if (keys[i].Get() == (key ? key->target : nullptr))
                return &groups[i];
        }
        return End();
    }
    bool Has(WeakHandle* const& key) { return Find(key) != End(); }
    void Add(UnkWeakRef_ld481bc& key, UnkSlotGroup_ld481bc& group) {
        fn_7100d4ba54(reinterpret_cast<UnkGroupArray_ovb0244*>(this),
                      reinterpret_cast<UnkRefCountedU_ovb0244**>(&key.handle),
                      reinterpret_cast<UnkSlotGroup_ovb0244*>(&group));
    }
};

void fn_7100d481bc(void* self, f32 value, UnkGroupMap_ld481bc* map, const UnkTargetSrc_b0244* src) {
    UnkWeakRef_ld481bc key;
    WeakHandle* handle;
    {
        UnkHeldRef_ld481bc owner(src->field_0x0);
        key.Init(GetWeakHandle(owner.Get()));
        handle = key.handle;
    }
    if (!map->Has(handle)) {
        UnkSlotGroup_ld481bc fresh;
        map->Add(key, fresh);
    }
    UnkSlotGroup_ld481bc& group = *map->Find(key.handle);
    UnkSlotRecord_ld481bc* record = group.Find(UnkWeakRef_ld481bc(src->field_0x8).Get());
    const bool is_full = group.IsFull();
    const bool is_known = record != group.end();
    if (!is_full && !is_known) {
        UnkSlotRecord_ld481bc added;
        fn_7100d48f88(reinterpret_cast<UnkTargetRec_b0244*>(&added), UnkWeakRef_ld481bc(src->field_0x8).Get(), value,
                      src);
        fn_7100d4b2fc(reinterpret_cast<char*>(group.end()), reinterpret_cast<char*>(&added));
        ++group.count;
    } else {
        record->value = value;
        fn_7100d4a214(reinterpret_cast<char*>(&record->refs[1]),
                      reinterpret_cast<char*>(const_cast<UnkTargetSrc_b0244*>(src)));
    }
}
