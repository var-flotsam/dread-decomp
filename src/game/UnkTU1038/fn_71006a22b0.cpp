// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU2523.h"
#include "base/reflection/CClass.h"
#include "game_s2/WeakHandle.h"

struct Unk0_71006a22b0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void* vf_0x40(u32, u32, u32);
};

struct Unk1_71006a22b0 {
    UnkRefObject* field_0x0;        // 0x0
    Unk1_71006a22b0* field_0x8;  // 0x8
};

struct Unk2_71006a22b0 {
    u8 pad_0x0[0x2d0];
    WeakHandle* field_0x2d0;            // 0x2d0
    u8 pad_0x2d8[0x8];
    u32 field_0x2e0;                       // 0x2e0
    Unk1_71006a22b0* field_0x2e8;       // 0x2e8
    Unk1_71006a22b0* field_0x2f0;       // 0x2f0
    Unk0_71006a22b0* field_0x2f8;  // 0x2f8
    u32 field_0x300;                       // 0x300
};

struct UnkActor;

// Declared by its caller (CScourgeTongueSlashAttack_Tongue_ovb0115.cpp) with an untyped list and an actor.
bool fn_71006a22b0(void* list, UnkActor* actor) {
    Unk2_71006a22b0* self = static_cast<Unk2_71006a22b0*>(list);
    UnkWeakTarget* target = reinterpret_cast<UnkWeakTarget*>(actor);
    {
        UnkRefPtr ref;
        ref.ptr = nullptr;
        if (WeakHandle* handle = fn_7100d78378(target)) {
            ++handle->ref_count;
            ref.ptr = handle;
        }
        Unk1_71006a22b0* node =
            static_cast<Unk1_71006a22b0*>(self->field_0x2f8->vf_0x40(0x10, 8, self->field_0x300));
        if (node) {
            node->field_0x0 = nullptr;
            AssignRef(&node->field_0x0, ref.ptr);
            node->field_0x8 = nullptr;
            if (self->field_0x2e0 == 0) {
                self->field_0x2f0 = node;
                self->field_0x2e8 = node;
            } else {
                self->field_0x2f0->field_0x8 = node;
                node->field_0x8 = nullptr;
                self->field_0x2f0 = node;
            }
            ++self->field_0x2e0;
        }
    }
    UnkWeakTarget* held = nullptr;
    if (self->field_0x2d0)
        held = self->field_0x2d0->target;
    return held == target;
}
