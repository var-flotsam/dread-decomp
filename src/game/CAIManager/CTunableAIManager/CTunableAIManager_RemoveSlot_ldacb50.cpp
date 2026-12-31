// CTunableAIManager unit: removes `actor` from a fixed array of up to seven counted references (count
// +0x8, slots from +0xc), moving the last one into its place, then renumbers the remaining actors by slot
// and clears the flag at +0x44 when none is left.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "types.h"

using base::RefCounted;
using base::CountedRef;

base::CountedRef* fn_7100daddec(base::CountedRef* self, const base::CountedRef* other);

struct UnkSlotActor_ldacb50 {
    u8 pad_0x0[0x14c54];
    u32 slot;  // 0x14c54
};

// A counted object whose +0x10 is the actor.
struct UnkSlotRef_ldacb50 : RefCounted {
    UnkSlotActor_ldacb50* actor;
};

static inline UnkSlotActor_ldacb50* ActorOf(const CountedRef& ref) {
    return ref.ptr ? static_cast<UnkSlotRef_ldacb50*>(ref.ptr)->actor : nullptr;
}

// Holds a reference for as long as it lives.
struct UnkRefHold_ldacb50 {
    CountedRef ref;

    explicit UnkRefHold_ldacb50(const CountedRef& other) : ref(other) {
        if (ref.ptr)
            ++ref.ptr->ref_count;
    }
    ~UnkRefHold_ldacb50() {
        if (ref.ptr && --ref.ptr->ref_count == 0)
            ref.ptr->Delete();
    }
};

struct UnkSlotList_ldacb50 {
    void** vtable;
    u32 count;                            // 0x8
    u8 storage[7 * sizeof(CountedRef)];  // 0xc
    bool field_0x44;

    CountedRef* items() { return reinterpret_cast<CountedRef*>(storage); }

    // The slot holding `actor`, or the end.
    CountedRef* begin() { return items(); }
    CountedRef* end() { return items() + count; }
    CountedRef* Find(const UnkSlotActor_ldacb50* actor) {
        for (CountedRef* it = begin(); it != end(); ++it) {
            if (it->ptr && static_cast<UnkSlotRef_ldacb50*>(it->ptr)->actor == actor)
                return it;
        }
        return end();
    }

    // Keeps the first `size` references: drops the ones after them, or adds empty ones.
    void Resize(u64 size) {
        const u32 n = size;
        if (n > count) {
            for (u32 i = count; i < n; ++i)
                items()[i].ptr = nullptr;
        } else {
            for (u64 i = size; i < count; ++i) {
                if (RefCounted* p = items()[i].ptr) {
                    if (--p->ref_count == 0)
                        p->Delete();
                }
            }
        }
        count = n;
    }
};

struct UnkEmmyRegistry_b55;

void fn_7100dacb50(UnkEmmyRegistry_b55* registry, void* object) {
    auto* self = reinterpret_cast<UnkSlotList_ldacb50*>(registry);
    auto* actor = static_cast<UnkSlotActor_ldacb50*>(object);
    CountedRef* it = self->Find(actor);
    CountedRef* end = self->end();
    if (it != end) {
        CountedRef* last = end - 1;
        if (last != it)
            fn_7100daddec(it, last);
        self->Resize(self->count - 1);
    }
    if (self->count == 0)
        self->field_0x44 = false;
    u32 slot = 0;
    for (CountedRef& ref : *self) {
        UnkRefHold_ldacb50 hold(ref);
        ActorOf(hold.ref)->slot = slot++;
    }
}
