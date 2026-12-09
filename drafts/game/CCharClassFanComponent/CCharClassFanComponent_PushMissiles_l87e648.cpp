// CCharClassFanComponent's unit (tools/tu_map.py unit 1336): pushing the caught missiles. Each missile's owner
// is slowed and moved along its direction; a slow one turns towards the fan's side and, once turned, is blown
// away ("blownaway") and dropped from the list, a fast one that left the area is released. Names and layouts
// are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/UnkTU1730.h"
#include "types.h"

// As src/game/CCharClassFanComponent/CFanComponent_Update_A4_b74.cpp declares it.
struct UnkFan_A4_b74;

void fn_7101156a28(void* parts, u32 a, u32 b);

struct UnkFanArea_l87e648 {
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

struct UnkFanShape_l87e648 {
    u8 pad_0x0[0x158];
    UnkFanArea_l87e648* area;  // 0x158
};

struct UnkFanMissileOwner_l87e648 {
    void** vtable;
    u8 pad_0x8[0x3c];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x1b8];
    void* char_class;  // 0x220
    u8 pad_0x228[0x58];
    void* parts;  // 0x280
    u8 pad_0x288[0x128];
    bool moved;  // 0x3b0

    void SetAngle(const base::math::CVector3D* angle, bool now) {
        reinterpret_cast<void (*)(UnkFanMissileOwner_l87e648*, const base::math::CVector3D*, bool)>(
            vtable[0xd8 / 8])(this, angle, now);
    }
};
static_assert(__builtin_offsetof(UnkFanMissileOwner_l87e648, char_class) == 0x220, "layout");
static_assert(__builtin_offsetof(UnkFanMissileOwner_l87e648, parts) == 0x280, "layout");
static_assert(__builtin_offsetof(UnkFanMissileOwner_l87e648, moved) == 0x3b0, "layout");

struct UnkFanMissile_l87e648 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkFanMissileOwner_l87e648* owner;  // 0x30
    u8 pad_0x38[0x5d0];
    bool caught;  // 0x608

    void BlowAway() { reinterpret_cast<void (*)(UnkFanMissile_l87e648*)>(vtable[0x378 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkFanMissile_l87e648, caught) == 0x608, "layout");

struct UnkFanMissileNode_l87e648 {
    UnkFanMissile_l87e648* missile;
    f32 dir_x;    // 0x8
    f32 dir_y;    // 0xc
    f32 dir_z;    // 0x10
    f32 angle_x;  // 0x14
    f32 angle_y;  // 0x18
    f32 angle_z;  // 0x1c
    f32 time;     // 0x20
    f32 turn;     // 0x24
    f32 slow_rate;                    // 0x28
    UnkFanMissileNode_l87e648* next;  // 0x30
};

struct UnkFan_l87e648 {
    u8 pad_0x0[0x88];
    UnkFanShape_l87e648* shape;  // 0x88
    u8 pad_0x90[0xa40];
    f32 dir_x;  // 0xad0
    u8 pad_0xad4[0x3c];
    u32 count;                        // 0xb10
    UnkFanMissileNode_l87e648* head;  // 0xb18
    UnkFanMissileNode_l87e648* tail;  // 0xb20
    base::IAllocator* allocator;      // 0xb28

    // Takes the node out of the list and frees it, giving the node after it; false if it is not listed.
    bool Remove(UnkFanMissileNode_l87e648* node, UnkFanMissileNode_l87e648*& next) {
        UnkFanMissileNode_l87e648* prev = nullptr;
        UnkFanMissileNode_l87e648* cur = head;
        UnkFanMissileNode_l87e648* last = nullptr;
        for (;;) {
            if (!cur)
                return false;
            prev = last;
            next = cur->next;
            if (cur == node)
                break;
            last = cur;
            cur = next;
        }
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
        return true;
    }
};
static_assert(__builtin_offsetof(UnkFan_l87e648, count) == 0xb10, "layout");

void fn_710087e648(UnkFan_A4_b74* fan, f32 dt) {
    UnkFan_l87e648* self = reinterpret_cast<UnkFan_l87e648*>(fan);
    if (!self->count || !self->shape)
        return;
    UnkFanArea_l87e648* area = self->shape->area;
    if (!area)
        return;
    UnkFanMissileNode_l87e648* node = self->head;
    while (node) {
        node->time += dt;
        f32 slowed = node->time * node->slow_rate;
        f32 k = 1.0f - (slowed < 1.0f ? slowed : 1.0f);
        UnkFanMissileOwner_l87e648* owner = node->missile->owner;
        f32 vx = node->dir_x * k;
        f32 vy = node->dir_y * k;
        f32 vz = node->dir_z * k;
        base::math::CVector3D pos;
        pos.x = owner->x + vx * dt;
        pos.y = owner->y + vy * dt;
        pos.z = owner->z + vz * dt;
        owner->x = pos.x;
        owner->y = pos.y;
        owner->z = pos.z;
        owner->moved = true;
        if (sqrtf(vx * vx + vy * vy + vz * vz) < 1000.0f) {
            f32 side = self->dir_x;
            f32 yaw = (f32)((side > 0.0f) - (side < 0.0f)) * -1.5707964f;
            f32 turn = node->turn + dt * 5.0f;
            node->turn = turn < 1.0f ? turn : 1.0f;
            base::math::CVector3D angle;
            if (node->turn < 1.0f) {
                f32 t = node->turn;
                f32 u = 1.0f - t;
                angle.x = t * 0.0f + u * node->angle_x;
                angle.y = t * yaw + u * node->angle_y;
                angle.z = t * 0.0f + u * node->angle_z;
            } else {
                angle.x = 0.0f;
                angle.y = yaw;
                angle.z = 0.0f;
            }
            owner->SetAngle(&angle, true);
            if (node->turn < 1.0f) {
                node = node->next;
                continue;
            }
            if (void* cls = owner->char_class) {
                u64 hash = StringCrc64("blownaway", 9);
                base::reflection::UnkReflTypeIdArg mode;
                mode.id = 0;
                base::reflection::UnkReflTypeIdArg mask;
                mask.id = base::global::timeline::AllLayers().bits;
                if (CAnimationComponent_SendActionToTrack(cls, hash, 0xf4061ff25a2163d6, &mode,
                                                          &g_action_blend_time_default, &g_anim_time_ref_start,
                                                          &mask)) {
                    fn_7101156a28(node->missile->owner->parts, 0, 0);
                    node->missile->BlowAway();
                }
            }
        } else {
            base::math::CVector2D point;
            fn_710007b430(&point, &pos);
            if (area->vf_0x50(&point)) {
                node = node->next;
                continue;
            }
            node->missile->caught = false;
        }
        UnkFanMissileNode_l87e648* next;
        if (!self->Remove(node, next))
            return;
        node = next;
    }
}
