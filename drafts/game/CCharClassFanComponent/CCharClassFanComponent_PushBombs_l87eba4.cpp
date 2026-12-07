// CCharClassFanComponent's unit (tools/tu_map.py unit 1336): pushing the caught bombs. Each bomb in the fan's
// list is moved along the fan's direction by its time in the fan; a bomb that has exploded or left the area
// is taken out of the list and its node freed. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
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

struct UnkFanBombOwner_l87eba4 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x348];
    bool moved;  // 0x3b0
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

struct UnkFan_l87eba4 {
    u8 pad_0x0[0x88];
    UnkFanShape_l87eba4* shape;  // 0x88
    u8 pad_0x90[0xa40];
    f32 dir_x;  // 0xad0
    f32 dir_y;  // 0xad4
    f32 dir_z;  // 0xad8
    u8 pad_0xadc[0xa4];
    u32 count;                     // 0xb80
    UnkFanBombNode_l87eba4* head;  // 0xb88
    UnkFanBombNode_l87eba4* tail;  // 0xb90
    base::IAllocator* allocator;   // 0xb98
};
static_assert(__builtin_offsetof(UnkFan_l87eba4, count) == 0xb80, "layout");

void fn_710087eba4(UnkFan_A4_b74* fan, f32 dt) {
    UnkFan_l87eba4* self = reinterpret_cast<UnkFan_l87eba4*>(fan);
    if (!self->count || !self->shape)
        return;
    UnkFanArea_l87eba4* area = self->shape->area;
    if (!area)
        return;
    UnkFanBombNode_l87eba4* node = self->head;
    while (node) {
        node->time += dt;
        f32 t = node->time;
        UnkFanBombOwner_l87eba4* owner = node->bomb->owner;
        base::math::CVector3D pos;
        pos.x = t * (self->dir_x * 1000.0f) * dt + owner->x;
        pos.y = t * (self->dir_y * 1000.0f) * dt + owner->y;
        pos.z = t * (self->dir_z * 1000.0f) * dt + owner->z;
        owner->x = pos.x;
        owner->y = pos.y;
        owner->z = pos.z;
        owner->moved = true;
        if (!node->bomb->exploded) {
            base::math::CVector2D point;
            fn_710007b430(&point, &pos);
            if (area->vf_0x50(&point)) {
                node = node->next;
                continue;
            }
        }
        UnkFanBombNode_l87eba4* prev = nullptr;
        UnkFanBombNode_l87eba4* cur = self->head;
        UnkFanBombNode_l87eba4* next;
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
        if (prev) {
            prev->next = next;
            if (self->tail == node)
                self->tail = prev;
        } else {
            self->head = next;
        }
        if (--self->count == 0) {
            self->head = nullptr;
            self->tail = nullptr;
        }
        self->allocator->Free(node);
        node = next;
    }
}
