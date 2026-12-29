// build-flags: debug-info
// CCharClassFanComponent's unit (tools/tu_map.py unit 1336): pushing the caught bombs. Each bomb in the fan's
// list is moved along the fan's direction by its time in the fan; a bomb that has exploded or left the area
// is taken out of the list and its node freed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkVtableList.h"
#include "base/math/CVector.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

// As src/game/CCharClassFanComponent/CFanComponent_Update_A4_b74.cpp declares it.
struct UnkFan_A4_b74;

struct UnkFanArea_l87eba4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual bool vf_0x50(const base::math::CVector2D* point);
};

struct UnkFanShape_l87eba4 {
    u8 pad_0x0[0x158];
    UnkFanArea_l87eba4* area;  // 0x158
};

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkFanBombOwner_l87eba4 {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38
    u8 pad_0x94[0x31c];
    bool moved;  // 0x3b0

    void SetPosition(const Vector3& position) {
        transform.SetTranslation(position);
        moved = true;
    }
};
static_assert(__builtin_offsetof(UnkFanBombOwner_l87eba4, moved) == 0x3b0, "layout");

struct UnkFanBomb_l87eba4 {
    u8 pad_0x0[0x30];
    UnkFanBombOwner_l87eba4* owner;  // 0x30
    u8 pad_0x38[0x450];
    bool exploded;  // 0x488
};
static_assert(__builtin_offsetof(UnkFanBomb_l87eba4, exploded) == 0x488, "layout");

struct UnkFanBombNode_l87eba4 {
    UnkFanBomb_l87eba4* bomb;
    f32 time;                      // 0x8
    UnkFanBombNode_l87eba4* next;  // 0x10
};

struct UnkFanBombs_l87eba4 : base::UnkVtableList<UnkFanBombNode_l87eba4> {
    // Unlinks and frees `node`, whose neighbours are `prev` and `next`.
    void Erase(UnkFanBombNode_l87eba4* prev, UnkFanBombNode_l87eba4* node, UnkFanBombNode_l87eba4* next) {
        if (prev) {
            prev->next = next;
            if (tail == node)
                tail = prev;
        } else {
            head = next;
        }
        if (--count == 0) {
            head = nullptr;
            tail = nullptr;
        }
        allocator->Free(node);
    }
};

struct UnkFan_l87eba4 {
    u8 pad_0x0[0x88];
    UnkFanShape_l87eba4* shape;  // 0x88
    u8 pad_0x90[0xa40];
    Vector3 direction;  // 0xad0
    u8 pad_0xadc[0x9c];
    UnkFanBombs_l87eba4 bombs;  // 0xb78
};
static_assert(__builtin_offsetof(UnkFan_l87eba4, direction) == 0xad0, "layout");
static_assert(__builtin_offsetof(UnkFan_l87eba4, bombs) == 0xb78, "layout");

void fn_710087eba4(UnkFan_A4_b74* fan, f32 dt) {
    UnkFan_l87eba4* self = reinterpret_cast<UnkFan_l87eba4*>(fan);
    if (!self->bombs.count || !self->shape)
        return;
    UnkFanArea_l87eba4* area = self->shape->area;
    if (!area)
        return;
    UnkFanBombNode_l87eba4* node = self->bombs.head;
    while (node) {
        node->time += dt;
        UnkFanBombOwner_l87eba4* owner = node->bomb->owner;
        const Vector3 velocity = self->direction * 1000.0f * node->time;
        const Vector3 position = owner->transform.GetTranslation() + velocity * dt;
        owner->SetPosition(position);
        if (!node->bomb->exploded) {
            CVector2D point;
            fn_710007b430(&point, reinterpret_cast<const CVector3D*>(&position));
            if (area->vf_0x50(&point)) {
                node = node->next;
                continue;
            }
        }
        UnkFanBombNode_l87eba4* prev;
        UnkFanBombNode_l87eba4* next;
        UnkFanBombNode_l87eba4* cur = self->bombs.head;
        UnkFanBombNode_l87eba4* last = nullptr;
        for (;;) {
            if (!cur)
                return;
            prev = last;
            next = cur->next;
            if (cur == node)
                break;
            last = cur;
            cur = next;
        }
        self->bombs.Erase(prev, node, next);
        node = next;
    }
}
