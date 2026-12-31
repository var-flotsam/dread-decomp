// Unit 1130: one step of an actor walking a navmesh path: picks the next path node (or the actor's own spot),
// lets the active mover step toward it and marks the walk done once the mover arrives at the last node.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkObject_0x100.h"
#include "game/UnkTU1444.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU376.h"
#include "game/UnkXformNode.h"
#include "game/navmesh/SNavMeshPath.h"
#include "base/reflection/UnkClassGetters.h"
#include "types.h"

struct UnkLinkRecord_2a6f34;
struct UnkNavPathEntries_A2_b69;
bool fn_71002a6f34(const UnkLinkRecord_2a6f34* a, const UnkLinkRecord_2a6f34* b);
bool fn_71002acce0(UnkNavPathEntries_A2_b69* self, UnkObject_0x100* out);
bool fn_71002adec8(char* path);  // whether the path is usable
void fn_71002addd4(void* self);

// A path point payload built and destroyed in place.
struct alignas(8) UnkPathPoint_l7077c8 {
    u8 pad_0x0[0x4c];
    u8 field_0x4c;
    u8 pad_0x4d[0x100 - 0x4d];

    UnkPathPoint_l7077c8() { fn_71002b57bc(Obj()); }
    ~UnkPathPoint_l7077c8() { fn_71002b6094(Obj()); }
    UnkObject_0x100* Obj() { return reinterpret_cast<UnkObject_0x100*>(this); }
};

struct UnkFollowEvent_l7077c8 {
    u8 pad_0x0[0xd0];
    UnkObject_0x100 target;  // +0xd0
    u8 has_target;           // +0x1d0
    u8 pad_0x1d1[0x32];
    u8 field_0x203;
};

struct UnkFollowMovement_l7077c8 {
    u8 pad_0x0[0x17a0];
    UnkFollowEvent_l7077c8 event;  // +0x17a0

    // The event the actor moves by, when it is in that mode.
    UnkFollowEvent_l7077c8* Event() { return fn_71010cc3a4(this) == 4 ? &event : nullptr; }
};

struct UnkSpeedSource_l7077c8;
struct UnkFollowOwner_l7077c8;
struct UnkSpeedSourceVtbl_l7077c8 {
    void* slots[0x16];
    f32 (*GetSpeed)(UnkSpeedSource_l7077c8* self, UnkFollowOwner_l7077c8* owner);  // +0xb0
};
struct UnkSpeedSource_l7077c8 {
    const UnkSpeedSourceVtbl_l7077c8* vtable;
};

struct UnkSpeedOwner_l7077c8 {
    u8 pad_0x0[0x1610];
    UnkSpeedSource_l7077c8* source;  // +0x1610
};

struct UnkFollowOwner_l7077c8 {
    u8 pad_0x0[0x218];
    UnkFollowMovement_l7077c8* movement;       // +0x218
    UnkAnimationComponent* animation;  // +0x220
    u8 pad_0x228[0x18];
    UnkSpeedOwner_l7077c8* speed;  // +0x240
};

// The nodes sit 4 bytes past an 8-byte boundary, so their table pointer is only 4-aligned.
struct UnkPathNode_l7077c8;
struct UnkPathNodeVtbl_l7077c8 {
    void* slots[3];
    const base::math::Vector3* (*GetPos)(UnkPathNode_l7077c8* self);  // +0x18
};
typedef const UnkPathNodeVtbl_l7077c8* __attribute__((aligned(4))) UnkPathNodeVtblPtr;

struct UnkPathNode_l7077c8 {
    UnkPathNodeVtblPtr vtable;
    u8 pad_0x8[0x12];
    s16 cell;  // +0x1a
    u8 pad_0x1c[0x1a];
    s16 next_cell;  // +0x36
    u8 pad_0x38[0x120 - 0x38];
};
static_assert(sizeof(UnkPathNode_l7077c8) == 0x120, "UnkPathNode_l7077c8 layout");

struct UnkPathList_l7077c8;
struct UnkPathListVtbl_l7077c8 {
    void* slots[5];
    u32 (*Count)(UnkPathList_l7077c8* self);  // +0x28
};
struct UnkPathList_l7077c8 {
    const UnkPathListVtbl_l7077c8* vtable;
    u32 count;
    UnkPathNode_l7077c8 nodes[1];  // +0xc
};

struct UnkFollowPath_l7077c8 {
    u8 pad_0x0[0x8];
    u8 valid;          // +0x8
    u8 pad_0x9[0x7];
    UnkPathList_l7077c8 list;  // +0x10
};

struct UnkMover_l7077c8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual bool Arrived(f32 dt, f32 limit);
    virtual void Step(f32 dt, bool flag, f32* limit);
    u8 pad_0x8[0x20];
};

struct UnkFollowState_l7077c8 {
    s32 index;        // +0x0
    base::math::Vector3 target;  // +0x4
    f32 speed;        // +0x10
    u8 done;          // +0x14
    u8 pad_0x15[0x13];
    UnkMover_l7077c8* mover;  // +0x28
};

struct UnkFollower_l7077c8 {
    u8 pad_0x0[0x8];
    UnkFollowOwner_l7077c8* owner;  // +0x8
    void* field_0x10;
    base::math::Vector3 pos;  // +0x18
    u8 pad_0x24[0x12ab8 - 0x24];
    UnkFollowPath_l7077c8 path;  // +0x12ab8
    u8 pad_path[0x25540 - 0x12ab8 - sizeof(UnkFollowPath_l7077c8)];
    u8 saved_path[0x37fc8 - 0x25540];  // +0x25540
    UnkFollowState_l7077c8 state;  // +0x37fc8
    UnkMover_l7077c8 walker;       // +0x37ff8
    UnkMover_l7077c8 runner;       // +0x38020

    void ResetPath() {
        if (path.valid)
            fn_71002ad420(saved_path, &path);
        fn_71002adc8c(&path);
        state.index = -1;
    }
};
static_assert(__builtin_offsetof(UnkFollower_l7077c8, path) == 0x12ab8, "UnkFollower_l7077c8 layout");
static_assert(__builtin_offsetof(UnkFollower_l7077c8, state) == 0x37fc8, "UnkFollower_l7077c8 layout");
static_assert(__builtin_offsetof(UnkFollower_l7077c8, runner) == 0x38020, "UnkFollower_l7077c8 layout");

struct UnkPathPlanner;
struct UnkPathWalker_l7072a4;
void fn_7100706b10(UnkPathPlanner* self, bool snap);
bool fn_71007072a4(UnkPathWalker_l7072a4* self);

void fn_71007077c8(UnkFollower_l7077c8* self, f32 scale, f32 speed, f32 dt, bool step_flag, bool follow) {
    if (!self->owner || !self->field_0x10)
        return;
    UnkFollowState_l7077c8& state = self->state;
    if (state.done)
        return;
    UnkFollowMovement_l7077c8* movement = self->owner->movement;
    if (!movement)
        return;

    UnkFollowEvent_l7077c8* event = movement->Event();
    UnkAnimationComponent* animation = self->owner->animation;

    if (event && !event->field_0x203 && animation) {
        if (!fn_710117b348(animation, fn_7100c0f988()))
            return;
    }

    UnkFollowOwner_l7077c8* owner = self->owner;
    state.speed = speed;
    UnkSpeedOwner_l7077c8* speed_owner = owner->speed;
    if (speed_owner && speed_owner->source) {
        f32 source_speed = speed_owner->source->vtable->GetSpeed(speed_owner->source, self->owner);
        if (source_speed > 0.0f) {
            f32 reach = scale * speed;
            base::math::CVector2D from;
            {
                base::math::Vector3 owner_pos = fn_7100d7c7a0(reinterpret_cast<const UnkEntityCollided*>(self->owner));
                fn_710007b430(&from, reinterpret_cast<const base::math::CVector3D*>(&owner_pos));
            }
            base::math::CVector2D to;
            fn_710007b430(&to, reinterpret_cast<const base::math::CVector3D*>(&self->pos));
            f32 dx = to.x - from.x;
            f32 dy = to.y - from.y;
            f32 dist = sqrtf(dx * dx + dy * dy);
            if (reach * source_speed > dist)
                state.speed = dist / scale / source_speed;
        }
    }

    u32 mover_mode = fn_71010cc3a4(self->owner->movement);
    UnkMover_l7077c8* mover = &self->walker;
    if (mover_mode == 3)
        mover = &self->runner;
    state.mover = mover;
    UnkFollowPath_l7077c8* path = &self->path;
    if (follow) {
        if (!fn_71002adec8(reinterpret_cast<char*>(path)))
            fn_7100706b10(reinterpret_cast<UnkPathPlanner*>(self), true);
        if (fn_71002adec8(reinterpret_cast<char*>(path)) && state.index == -1) {
            u32 count = path->list.vtable->Count(&path->list);
            for (u32 i = 0; i != count; i++) {
                state.index = i;
                UnkPathNode_l7077c8* node = &path->list.nodes[i];
                state.target = *node->vtable->GetPos(node);
                if (node->cell != -1 && node->next_cell != -1)
                    break;
            }
        }
    } else {
        if (path->valid)
            fn_71002ad420(self->saved_path, path);
        fn_71002adc8c(path);
        state.index = -1;
        state.target = self->pos;
    }

    f32 limit = 3.4028235e38f;
    state.mover->Step(dt, step_flag, &limit);

    if (event && !event->field_0x203 && path->valid) {
        UnkNavPathEntries_A2_b69* entries = reinterpret_cast<UnkNavPathEntries_A2_b69*>(&path->list);
        UnkPathPoint_l7077c8 current;
        if (event->has_target)
            fn_71002b5c90(current.Obj(), &event->target);
        UnkPathPoint_l7077c8 last;
        if (!fn_71002acce0(entries, last.Obj()) ||
            !fn_71002a6f34(reinterpret_cast<const UnkLinkRecord_2a6f34*>(&current),
                           reinterpret_cast<const UnkLinkRecord_2a6f34*>(&last))) {
            self->ResetPath();
            fn_7100974798(reinterpret_cast<UnkUnit1444_Event*>(event), 1);
            state.done = false;
        }
    }

    if (state.mover->Arrived(dt, limit) && !fn_710117b348(animation, fn_7100d2b3a8())) {
        if (!follow) {
            state.done = true;
        } else if (path->valid) {
            u32 count = path->list.vtable->Count(&path->list);
            if (state.index == (s32)(count - 1)) {
                state.done = true;
            } else {
                fn_71007072a4(reinterpret_cast<UnkPathWalker_l7072a4*>(self));
                UnkFollowEvent_l7077c8* next = movement->Event();
                UnkPathPoint_l7077c8 current;
                if (next && next->has_target) {
                    fn_71002b5c90(current.Obj(), &next->target);
                    if (next->has_target && current.field_0x4c)
                        state.done = true;
                }
            }
        }
    }

    fn_71002ad420(self->saved_path, path);
    fn_71002addd4(self->saved_path);
}
