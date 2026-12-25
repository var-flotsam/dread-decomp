// UnkTU1376 (CDoorLifeComponent's unit): the door's per-frame update. It counts its timer up and, depending on its
// mode, asks its state machine to close when the player leaves its box, plays its opening track, or closes it
// again; then it tells the unit's lists whether the door is blocked.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/CCharacterMovement.h"
#include "game/CPullableGrapplePointComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkDoorStateMachine_l8d0250.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "base/UnkCountedArray.h"
#include "game/UnkStruct_7172731438.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkClone_fn_710082d0ac;
extern template void base::refl_DeferredInvoke<UnkClone_fn_710082d0ac, u64>(
    base::DeferredSet<base::DeferredCallback<u64>>*, const u64*);

struct UnkPlayerPos_l8d9b5c {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0x54 - 0x48];
    f32 y;  // 0x54
    u8 pad_0x58[0x64 - 0x58];
    f32 z;  // 0x64
    u8 pad_0x68[0x200 - 0x68];
    UnkFlagged* flagged;  // 0x200
};

struct UnkDoorShape_l8d9b5c {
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
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void UpdateBounds();  // vf_0x98
    u8 pad_0x8[0x38];
    f32 minX;  // 0x40
    f32 minY;
    f32 maxX;
    f32 maxY;
    u8 pad_0x50[0x10];
    bool boundsDirty;  // 0x60
};

struct UnkDoorDef_l8d9b5c {
    u8 pad_0x0[0x11c];
    bool field_0x11c;
    u8 pad_0x11d[0x128 - 0x11d];
    bool field_0x128;
    u8 pad_0x129[0x12e - 0x129];
    bool field_0x12e;
};

struct UnkDoorOwner_l8d9b5c {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkDoorLife_l8d9b5c {
    u8 pad_0x0[0x30];
    UnkDoorOwner_l8d9b5c* owner;  // 0x30
    u8 pad_0x38[0x410 - 0x38];
    f32 field_0x410;
    u8 pad_0x414[0x418 - 0x414];
    bool field_0x418;
    u8 pad_0x419[0x41b - 0x419];
    bool field_0x41b;
    u8 pad_0x41c[0x420 - 0x41c];
    UnkDoorStateMachine_l8d0250 machine;  // 0x420
    u8 pad_0x4d0[0x620 - 0x4d0];
    f32 timer;  // 0x620
    u8 pad_0x624[0x634 - 0x624];
    bool field_0x634;
    u8 pad_0x635[0x638 - 0x635];
    f32 field_0x638;
    u8 pad_0x63c[0x698 - 0x63c];
    base::math::CVector3D center;  // 0x698
    f32 halfWidth;                 // 0x6a4
    f32 halfHeight;                // 0x6a8
    bool field_0x6ac;
    u8 pad_0x6ad[0x9f8 - 0x6ad];
    UnkDoorDef_l8d9b5c* def;  // 0x9f8
    u8 pad_0xa00[0xaee - 0xa00];
    bool field_0xaee;
};
static_assert(__builtin_offsetof(UnkDoorLife_l8d9b5c, machine) == 0x420, "layout");
static_assert(__builtin_offsetof(UnkDoorLife_l8d9b5c, field_0x6ac) == 0x6ac, "layout");
static_assert(__builtin_offsetof(UnkDoorLife_l8d9b5c, def) == 0x9f8, "layout");

void fn_71008d9f54(UnkDoorLife_b44a2* door);
struct UnkDoorLife_l8da2e4;
struct UnkDoorActor_l8da2e4;

static inline UnkDoorState_l8d0250* FindState(UnkDoorStateMachine_l8d0250* self, s32 id) {
    return base::FindState(self->states, id);
}

static inline void RequestState(UnkDoorStateMachine_l8d0250* self, s32 id) {
    self->pending = id;
    if (self->busy)
        return;
    UnkDoorState_l8d0250* current = self->current;
    if (!current || current->id != id) {
        if (UnkDoorState_l8d0250* next = FindState(self, id)) {
            if (current) {
                current->vf_0x18(id);
                self->vf_0x28(self->current, next);
            }
            self->previous = self->current;
            self->current = next;
            next->vf_0x10(self->previous ? self->previous->id : 0x7fffffff);
            self->vf_0x20(self->previous, next);
        }
    }
    self->pending = 0x7fffffff;
}

static inline UnkPlayerPos_l8d9b5c* GetPlayer() {
    return reinterpret_cast<UnkPlayerPos_l8d9b5c*>(fn_7100dec788(g_unk_7101d47310));
}

static inline base::math::CVector3D Position(const UnkPlayerPos_l8d9b5c* player) {
    base::math::CVector3D position = {player->x, player->y, player->z};
    return position;
}

// Tells everyone listening on a list about the door.
static inline void Notify(base::DeferredSet<base::DeferredCallback<u64>>* list, UnkDoorLife_l8d9b5c* self) {
    u64 door = reinterpret_cast<u64>(self);
    base::refl_DeferredInvoke<UnkClone_fn_710082d0ac, u64>(list, &door);
}

// Tells the unit's lists when the door starts or stops being blocked by the player.
static inline void SyncBlocked(UnkDoorLife_l8d9b5c* self) {
    bool blocked = false;
    if (UnkPlayerPos_l8d9b5c* player = GetPlayer())
        blocked = !fn_71008da2e4(reinterpret_cast<UnkDoorLife_l8da2e4*>(self),
                                 reinterpret_cast<UnkDoorActor_l8da2e4*>(player));
    if (self->field_0xaee != blocked) {
        self->field_0xaee = blocked;
        base::DeferredSet<base::DeferredCallback<u64>>* lists = &g_unk_7172731438.field_0x100;
        if (blocked)
            Notify(lists + 1, self);
        else
            Notify(lists + 2, self);
    }
}

void fn_71008d9b5c(UnkDoorLife_l8d9b5c* self, f32 dt) {
    if (self->def->field_0x12e)
        return;
    if (self->field_0x418) {
        if (self->def->field_0x128) {
            fn_71008d9f54(reinterpret_cast<UnkDoorLife_b44a2*>(self));
        } else if (self->field_0x634) {
            f32 before = self->timer;
            self->timer = before + dt;
            if (before < 0.3f && self->timer >= 0.3f)
                fn_71008d0c24(reinterpret_cast<UnkDoorLifeA5_b61*>(self), 0.0f, self->field_0x638);
        } else if (UnkAnimationComponent* animation = self->owner->animation) {
            if (fn_710117ae38(animation, GameManagerIdTable().field_0x1b40.data->Key(), false))
                self->field_0x634 = true;
        }
    } else {
        self->timer += dt;
        if (UnkPlayerPos_l8d9b5c* player = GetPlayer()) {
            base::math::CVector2D door;
            base::math::CVector2D other;
            fn_710007b430(&door, &self->center);
            {
                const base::math::CVector3D position = Position(player);
                fn_710007b430(&other, &position);
            }
            f32 doorX = door.x;
            f32 doorY = door.y;
            f32 otherX = other.x;
            f32 otherY = other.y;
            f32 width = self->halfWidth * 0.5f;
            f32 height = self->halfHeight * 0.5f;
            if (player->flagged) {
                if (UnkDoorShape_l8d9b5c* shape = reinterpret_cast<UnkDoorShape_l8d9b5c*>(fn_7100976588(player->flagged))) {
                    if (shape->boundsDirty)
                        shape->UpdateBounds();
                    width += (shape->maxX - shape->minX) * 0.5f + 1.0f;
                    height += (shape->maxY - shape->minY) * 0.5f + 1.0f;
                }
            }
            if (self->field_0x6ac) {
                if (__builtin_fabsf(doorY - otherY) > height || __builtin_fabsf(doorX - otherX) > width)
                    RequestState(&self->machine, 3);
            } else {
                fn_71008d9f54(reinterpret_cast<UnkDoorLife_b44a2*>(self));
                if (self->timer >= self->field_0x410 && !self->field_0x41b && self->def->field_0x11c)
                    fn_71008d498c(reinterpret_cast<UnkDoorLife_b44a2*>(self), 0, 0, 0);
            }
        }
    }
    SyncBlocked(self);
}
