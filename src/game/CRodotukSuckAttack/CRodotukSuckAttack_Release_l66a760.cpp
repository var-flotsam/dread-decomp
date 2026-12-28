// CRodotukSuckAttack (unit 990): releases every sucked bomb, from the last to the first: each one still alive
// is pushed back by the zero offset and loses its link to the attack's owner, and its node leaves the list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/UnkZeroVector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CMovementComponent.h"
#include "game/CRodotukSuckAttack.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkSuckedBomb_l66a760 {
    u8 pad_0x0[0x208];
    f32 x;  // 0x208
    f32 y;  // 0x20c
    f32 z;  // 0x210
    u8 pad_0x214[0x29c];
    WeakHandle* link;  // 0x4b0
};
static_assert(__builtin_offsetof(UnkSuckedBomb_l66a760, link) == 0x4b0, "layout");

struct UnkSuckNode_l66a760 {
    WeakHandle* handle;
    UnkSuckNode_l66a760* next;
};

struct UnkSuckAttack_l66a760 {
    u8 pad_0x0[0x8];
    UnkWeakTarget* owner;  // 0x8
    u8 pad_0x10[0x20];
    u32 count;                    // 0x30
    UnkSuckNode_l66a760* head;    // 0x38
    UnkSuckNode_l66a760* tail;    // 0x40
    base::IAllocator* allocator;  // 0x48

    void RemoveAt(u32 index) {
        if (index >= count)
            return;
        UnkSuckNode_l66a760* node = head;
        if (!node)
            return;
        UnkSuckNode_l66a760* next = node->next;
        if (index == 0) {
            head = next;
        } else {
            UnkSuckNode_l66a760* prev;
            u32 k = 0;
            do {
                if (!next)
                    return;
                prev = node;
                node = next;
                next = next->next;
                ++k;
            } while (index != k);
            prev->next = next;
            if (node == tail)
                tail = prev;
        }
        if (--count == 0) {
            head = nullptr;
            tail = nullptr;
        }
        if (WeakHandle* handle = node->handle) {
            if (--handle->ref_count == 0)
                handle->vf_0x10();
        }
        allocator->Free(node);
    }
};

void fn_710066a760(UnkRodotukSuckAttack_l66a624* attack) {
    UnkSuckAttack_l66a760* self = reinterpret_cast<UnkSuckAttack_l66a760*>(attack);
    for (s32 i = self->count - 1; i >= 0; --i) {
        UnkSuckNode_l66a760* node = self->head;
        for (u32 j = 0; j < (u32)i; ++j)
            node = node->next;
        if (WeakHandle* handle = node->handle) {
            if (ReflectedObject* target = reinterpret_cast<ReflectedObject*>(handle->target)) {
                UnkSuckedBomb_l66a760* bomb = reinterpret_cast<UnkSuckedBomb_l66a760*>(
                    fn_710009d50c(target->refl_GetDynamicClass(), fn_7100aa9174()) ? target : nullptr);
                const base::math::CVector3D& offset = g_unk_7101647790;
                f32 x = bomb->x + offset.x;
                f32 y = bomb->y + offset.y;
                f32 z = bomb->z + offset.z;
                bomb->x = x;
                bomb->y = y;
                bomb->z = z;
                fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(bomb),
                              reinterpret_cast<const UnkMovementVec_71010d08d4*>(&g_unk_7101647790), true);
                WeakHandle* link = bomb->link;
                if (link && link->target && link->target == self->owner) {
                    if (--link->ref_count == 0)
                        link->vf_0x10();
                    bomb->link = nullptr;
                }
            }
        }
        self->RemoveAt(i);
    }
}
