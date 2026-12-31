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
struct alignas(8) UnkPathPoint {
    u8 pad_0x0[0x4c];
    u8 field_0x4c;
    u8 pad_0x4d[0x100 - 0x4d];

    UnkPathPoint() { fn_71002b57bc(Obj()); }
    ~UnkPathPoint() { fn_71002b6094(Obj()); }
    UnkObject_0x100* Obj() { return reinterpret_cast<UnkObject_0x100*>(this); }
};

struct UnkFollowEvent {
    u8 pad_0x0[0xd0];
    UnkObject_0x100 target;  // +0xd0
    u8 has_target;           // +0x1d0
    u8 pad_0x1d1[0x32];
    u8 field_0x203;
};

struct UnkFollowMovement {
    u8 pad_0x0[0x17a0];
    UnkFollowEvent event;  // +0x17a0

    // The event the actor moves by, when it is in that mode.
    UnkFollowEvent* Event() { return fn_71010cc3a4(this) == 4 ? &event : nullptr; }
};

struct UnkSpeedSource;
struct UnkFollowOwner;
struct UnkSpeedSourceVtbl {
    void* slots[0x16];
    f32 (*GetSpeed)(UnkSpeedSource* self, UnkFollowOwner* owner);  // +0xb0
};
struct UnkSpeedSource {
    const UnkSpeedSourceVtbl* vtable;
};

struct UnkSpeedOwner {
    u8 pad_0x0[0x1610];
    UnkSpeedSource* source;  // +0x1610
};

struct UnkFollowOwner {
    u8 pad_0x0[0x218];
    UnkFollowMovement* movement;       // +0x218
    UnkAnimationComponent* animation;  // +0x220
    u8 pad_0x228[0x18];
    UnkSpeedOwner* speed;  // +0x240
};

// The nodes sit 4 bytes past an 8-byte boundary, so their table pointer is only 4-aligned.
struct UnkPathNode;
struct UnkPathNodeVtbl {
    void* slots[3];
    const base::math::Vector3* (*GetPos)(UnkPathNode* self);  // +0x18
};
typedef const UnkPathNodeVtbl* __attribute__((aligned(4))) UnkPathNodeVtblPtr;

struct UnkPathNode {
    UnkPathNodeVtblPtr vtable;
    u8 pad_0x8[0x12];
    s16 cell;  // +0x1a
    u8 pad_0x1c[0x1a];
    s16 next_cell;  // +0x36
    u8 pad_0x38[0x120 - 0x38];
};
static_assert(sizeof(UnkPathNode) == 0x120, "UnkPathNode layout");

struct UnkPathList;
struct UnkPathListVtbl {
    void* slots[5];
    u32 (*Count)(UnkPathList* self);  // +0x28
};
struct UnkPathList {
    const UnkPathListVtbl* vtable;
    u32 count;
    UnkPathNode nodes[1];  // +0xc
};

struct UnkFollowPath {
    u8 pad_0x0[0x8];
    u8 valid;          // +0x8
    u8 pad_0x9[0x7];
    UnkPathList list;  // +0x10
};

struct UnkMover {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual bool Arrived(f32 dt, f32 limit);
    virtual void Step(f32 dt, bool flag, f32* limit);
    u8 pad_0x8[0x20];
};

struct UnkFollowState {
    s32 index;        // +0x0
    base::math::Vector3 target;  // +0x4
    f32 speed;        // +0x10
    u8 done;          // +0x14
    u8 pad_0x15[0x13];
    UnkMover* mover;  // +0x28
};

struct UnkFollower {
    u8 pad_0x0[0x8];
    UnkFollowOwner* owner;  // +0x8
    void* field_0x10;
    base::math::Vector3 pos;  // +0x18
    u8 pad_0x24[0x12ab8 - 0x24];
    UnkFollowPath path;  // +0x12ab8
    u8 pad_path[0x25540 - 0x12ab8 - sizeof(UnkFollowPath)];
    u8 saved_path[0x37fc8 - 0x25540];  // +0x25540
    UnkFollowState state;  // +0x37fc8
    UnkMover walker;       // +0x37ff8
    UnkMover runner;       // +0x38020

    void ResetPath() {
        if (path.valid)
            fn_71002ad420(saved_path, &path);
        fn_71002adc8c(&path);
        state.index = -1;
    }
};
static_assert(__builtin_offsetof(UnkFollower, path) == 0x12ab8, "UnkFollower layout");
static_assert(__builtin_offsetof(UnkFollower, state) == 0x37fc8, "UnkFollower layout");
static_assert(__builtin_offsetof(UnkFollower, runner) == 0x38020, "UnkFollower layout");

void fn_7100706b10(UnkFollower* self, bool flag);
bool fn_71007072a4(UnkFollower* self);

void fn_71007077c8(UnkFollower* self, f32 scale, f32 speed, f32 dt, bool step_flag, bool follow) {
    if (!self->owner || !self->field_0x10)
        return;
    UnkFollowState& state = self->state;
    if (state.done)
        return;
    UnkFollowMovement* movement = self->owner->movement;
    if (!movement)
        return;

    UnkFollowEvent* event = movement->Event();
    UnkAnimationComponent* animation = self->owner->animation;

    if (event && animation && !event->field_0x203) {
        if (!fn_710117b348(animation, fn_7100c0f988()))
            return;
    }

    UnkFollowOwner* owner = self->owner;
    state.speed = speed;
    UnkSpeedOwner* speed_owner = owner->speed;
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
    UnkMover* mover = &self->walker;
    if (mover_mode == 3)
        mover = &self->runner;
    state.mover = mover;
    UnkFollowPath* path = &self->path;
    if (follow) {
        if (!fn_71002adec8(reinterpret_cast<char*>(path)))
            fn_7100706b10(self, true);
        if (fn_71002adec8(reinterpret_cast<char*>(path)) && state.index == -1) {
            u32 count = path->list.vtable->Count(&path->list);
            for (u32 i = 0; i != count; i++) {
                state.index = i;
                UnkPathNode* node = &path->list.nodes[i];
                state.target = *node->vtable->GetPos(node);
                if (node->cell != -1 && node->next_cell != -1)
                    break;
            }
        }
    } else {
        self->ResetPath();
        state.target = self->pos;
    }

    f32 limit = 3.4028235e38f;
    state.mover->Step(dt, step_flag, &limit);

    if (event && !event->field_0x203 && path->valid) {
        UnkNavPathEntries_A2_b69* entries = reinterpret_cast<UnkNavPathEntries_A2_b69*>(&path->list);
        UnkPathPoint current;
        if (event->has_target)
            fn_71002b5c90(current.Obj(), &event->target);
        UnkPathPoint last;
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
                fn_71007072a4(self);
                UnkFollowEvent* next = movement->Event();
                UnkPathPoint current;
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
