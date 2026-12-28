// CMeleeComponent's unit: copies a hit description, swaps its two ends (handles and points), flips its
// ratio and hands the copy to the target's handler.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <utility>

#include "base/CountedRef.h"
#include "game/UnkTU365.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkMeleeObject_l9304b8 : base::RefCounted {
    void* field_0x10;
};

// A counted reference; assigned by fn_71002a5d1c.
struct UnkMeleeHandle_l9304b8 {
    base::CountedRef ref;

    UnkMeleeHandle_l9304b8() { ref.ptr = nullptr; }
    UnkMeleeHandle_l9304b8(const UnkMeleeHandle_l9304b8& o) {
        ref.ptr = nullptr;
        ref.Set(o.ref.ptr);
    }
    UnkMeleeHandle_l9304b8& operator=(const UnkMeleeHandle_l9304b8& o) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&o));
        return *this;
    }
    ~UnkMeleeHandle_l9304b8() {
        if (base::RefCounted* old = ref.ptr) {
            if (--old->ref_count == 0)
                old->Delete();
        }
    }
    void* Object() const {
        return ref.ptr ? static_cast<UnkMeleeObject_l9304b8*>(ref.ptr)->field_0x10 : nullptr;
    }
};

struct UnkMeleeHit_l9304b8 {
    UnkMeleeHandle_l9304b8 from;
    UnkMeleeHandle_l9304b8 to;
    u32 field_0x10;
    base::math::Vector3 field_0x14;
    base::math::Vector3 from_pos;
    base::math::Vector3 to_pos;
    f32 ratio;  // how far along the hit is
    u32 field_0x3c;
    u32 field_0x40;

    UnkMeleeHit_l9304b8(const UnkMeleeHit_l9304b8& o)
        : from(o.from),
          to(o.to),
          field_0x10(o.field_0x10),
          field_0x14(o.field_0x14),
          from_pos(o.from_pos),
          to_pos(o.to_pos),
          ratio(o.ratio),
          field_0x3c(o.field_0x3c),
          field_0x40(o.field_0x40) {}

    void Reverse() {
        std::swap(from, to);
        ratio = 1.0f - ratio;
        std::swap(from_pos, to_pos);
    }
};

struct UnkMeleeHandler_l9304b8 {
    void** vtable;

    void Handle(void* owner, UnkMeleeHit_l9304b8* hit, void* object, s32 mode) {
        reinterpret_cast<void (*)(UnkMeleeHandler_l9304b8*, void*, UnkMeleeHit_l9304b8*, void*, s32)>(
            vtable[0x198 / 8])(this, owner, hit, object, mode);
    }
};

struct UnkMeleeTarget_l9304b8 {
    u8 pad_0x0[0x258];
    UnkMeleeHandler_l9304b8* field_0x258;
};

struct UnkMeleeComponent_l9304b8 {
    u8 pad_0x0[0x30];
    void* owner;
};

bool fn_71009304b8(UnkMeleeComponent_l9304b8* self, UnkMeleeTarget_l9304b8* target,
                   const UnkMeleeHit_l9304b8* hit) {
    UnkMeleeHandler_l9304b8* const handler = target->field_0x258;
    if (!hit || !handler)
        return false;
    UnkMeleeHit_l9304b8 reversed(*hit);
    reversed.Reverse();
    target->field_0x258->Handle(self->owner, &reversed, reversed.to.Object(), 2);
    return true;
}
