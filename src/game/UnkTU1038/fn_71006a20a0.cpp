// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU2523.h"
#include "base/reflection/CClass.h"
#include "game_s2/WeakHandle.h"

struct Unk0_71006a20a0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void* vf_0x40(u64 size, u64 align, u32 tag);
};

struct Unk1_71006a20a0 {
    UnkRefObject* field_0x0;         // 0x0
    Unk1_71006a20a0* field_0x8;   // 0x8
};

struct Unk3_71006a20a0 : UnkWeakTarget {
    u8 pad_0x8[0x238];
    base::reflection::ReflectedObject* field_0x240;  // 0x240
};

struct Unk2_71006a20a0 {
    u8 pad_0x0[0x268];
    u32 field_0x268;                       // 0x268
    Unk1_71006a20a0* field_0x270;       // 0x270
    Unk1_71006a20a0* field_0x278;       // 0x278
    Unk0_71006a20a0* field_0x280;  // 0x280
    u32 field_0x288;                       // 0x288
};

// Takes a counted reference to a weak handle.
static inline UnkRefPtr MakeRef(WeakHandle* handle) {
    UnkRefPtr ref;
    ref.ptr = nullptr;
    if (handle) {
        ++handle->ref_count;
        ref.ptr = handle;
    }
    return ref;
}

// Appends a node holding its own reference to the list.
static inline void PushBack(Unk2_71006a20a0* self, UnkRefPtr ref) {
    Unk1_71006a20a0* node =
        static_cast<Unk1_71006a20a0*>(self->field_0x280->vf_0x40(0x10, 8, self->field_0x288));
    if (!node)
        return;
    node->field_0x0 = nullptr;
    AssignRef(&node->field_0x0, ref.ptr);
    node->field_0x8 = nullptr;
    if (self->field_0x268 == 0) {
        self->field_0x270 = self->field_0x278 = node;
    } else {
        self->field_0x278->field_0x8 = node;
        node->field_0x8 = nullptr;
        self->field_0x278 = node;
    }
    ++self->field_0x268;
}

struct UnkMemberD_b0025;  // the owner, as its caller names it (CTunableAIManager_Lists_ovb0025.cpp)

void fn_71006a20a0(UnkMemberD_b0025* owner, void* item) {
    Unk2_71006a20a0* self = reinterpret_cast<Unk2_71006a20a0*>(owner);
    Unk3_71006a20a0* target = static_cast<Unk3_71006a20a0*>(item);
    if (!target)
        return;
    base::reflection::ReflectedObject* ai = target->field_0x240;
    if (!ai)
        return;
    if (!fn_710009d50c(ai->refl_GetDynamicClass(), fn_710069ef44()))
        return;
    PushBack(self, MakeRef(fn_7100d78378(target)));
}
