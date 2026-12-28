// Unit 1130: an actor that walks a navmesh path has reached a node that links two cells. When the actor's component
// lets it take the link, moves the walk's index on to the next link (or the last node) and sends the link to the
// actor's movement, with whether the path goes on against the link's exit direction.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/IsNear.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CEnemyMovement.h"
#include "game/UnkObject_0x100.h"
#include "game/UnkTU1130.h"
#include "game/UnkTU376.h"
#include "game/UnkTU54.h"
#include "game/UnkTU55.h"
#include "game/UnkVec3.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;

// The two ends of a link between cells, as its record keeps them.
struct UnkLinkEnd_l7072a4 {
    u8 pad_0x0[2];
    s16 cell;  // 0x2, -1 for none
    CVector2D position;
    CVector3D angles;
};

// The nodes sit 4 bytes past an 8-byte boundary, so their table pointer is only 4-aligned.
struct UnkPathNode_l7072a4;
struct UnkPathNodeVtbl_l7072a4 {
    void* slots[3];
    const Vector3* (*GetPos)(UnkPathNode_l7072a4* self);  // 0x18
};
typedef const UnkPathNodeVtbl_l7072a4* __attribute__((aligned(4))) UnkPathNodeVtblPtr_l7072a4;

struct UnkPathNode_l7072a4 {
    UnkPathNodeVtblPtr_l7072a4 vtable;
    u8 pad_0x8[0x10];
    UnkLinkEnd_l7072a4 enter;  // 0x18: the link's record (UnkObject_0x100) starts here
    u8 pad_0x30[4];
    UnkLinkEnd_l7072a4 exit;   // 0x34
    u8 pad_0x4c[0x120 - 0x4c];

    const Vector3* GetPos() { return vtable->GetPos(this); }
    bool IsLink() const { return enter.cell != -1 && exit.cell != -1; }
    const UnkObject_0x100* Link() const { return reinterpret_cast<const UnkObject_0x100*>(&enter); }
};

struct UnkPathList_l7072a4;
struct UnkPathListVtbl_l7072a4 {
    void* slots[5];
    u32 (*Count)(UnkPathList_l7072a4* self);  // 0x28
};
struct UnkPathList_l7072a4 {
    const UnkPathListVtbl_l7072a4* vtable;
    u32 count;
    u8 storage[sizeof(UnkPathNode_l7072a4)];  // 0xc: the nodes, one after another

    u32 Count() { return vtable->Count(this); }
    UnkPathNode_l7072a4& At(u32 index) { return reinterpret_cast<UnkPathNode_l7072a4*>(storage)[index]; }
};

// The actor's component: what it says about a link.
struct UnkLinkUser_l7072a4;
struct UnkLinkUserVtbl_l7072a4 {
    void* pad_0x0[0x5b0 / 8];
    bool (*CanTakeLink)(UnkLinkUser_l7072a4* self, const UnkObject_0x100* link);  // 0x5b0
    void* pad_0x5b8[(0x658 - 0x5b8) / 8];
    bool (*HandlesLink)(UnkLinkUser_l7072a4* self, const UnkObject_0x100* link);  // 0x658
};
struct UnkLinkUser_l7072a4 {
    const UnkLinkUserVtbl_l7072a4* vtable;
};

struct UnkPathActor_l7072a4 {
    u8 pad_0x0[0x218];
    UnkEffectSink* movement;  // 0x218
    u8 pad_0x220[0x20];
    UnkLinkUser_l7072a4* user;  // 0x240
};

struct UnkPathWalk_l7072a4 {
    u32 index;       // the node the actor walks to
    Vector3 target;  // its position
};

struct UnkPathWalker_l7072a4 {
    u8 pad_0x0[8];
    UnkPathActor_l7072a4* owner;  // 0x8
    u8 pad_0x10[0x12ac8 - 0x10];
    UnkPathList_l7072a4 list;  // 0x12ac8
    u8 pad_list[0x37fc8 - 0x12ac8 - sizeof(UnkPathList_l7072a4)];
    UnkPathWalk_l7072a4 walk;  // 0x37fc8
};
static_assert(__builtin_offsetof(UnkPathNode_l7072a4, exit) == 0x34, "layout");
static_assert(sizeof(UnkPathNode_l7072a4) == 0x120, "layout");
static_assert(__builtin_offsetof(UnkPathWalker_l7072a4, walk) == 0x37fc8, "layout");

// The event that hands a link to the actor's movement.
struct UnkLinkEvent_l7072a4 {
    void** vtable;
    u8 pad_0x8[4];
    bool field_0xc;
    u8 pad_0xd[7];
    bool field_0x14;
    u8 pad_0x15[3];
    CVector3D field_0x18;
    u8 field_0x24;
    u8 pad_0x25[3];
    CVector3D field_0x28;
    u8 field_0x34;
    u8 pad_0x35[3];
    u32 mode;  // 0x38
    u8 pad_0x3c[4];
    alignas(8) u8 object[0x100];  // 0x40
    bool has_link;                // 0x140
    u8 reversed;                  // 0x141
    bool field_0x142;
    bool field_0x143;
    bool field_0x144;

    UnkLinkEvent_l7072a4() {
        field_0xc = false;
        field_0x14 = false;
        mode = 0;
        field_0x18 = {};
        field_0x24 = 0;
        field_0x28 = {};
        field_0x34 = 0;
        vtable = g_unk_7101a6bff8 + 2;
        fn_71002b57bc(Object());
    }
    ~UnkLinkEvent_l7072a4() {
        vtable = g_unk_7101a6bff8 + 2;
        fn_71002b6094(Object());
    }
    UnkObject_0x100* Object() { return reinterpret_cast<UnkObject_0x100*>(object); }
};

inline bool IsNearPoint(const CVector2D& a, const CVector2D& b) {
    return IsNear(a.x, b.x) && IsNear(a.y, b.y);
}

static inline void SetIdentity(Matrix44* m) {
    *m = Matrix44();
    m->m[15] = 1.0f;
    m->m[10] = 1.0f;
    m->m[5] = 1.0f;
    m->m[0] = 1.0f;
}

// Turns m by the rotation angles.
static inline void Rotate(Matrix44* m, const CVector3D& angles) {
    base::math::CopyMatrix(m, fn_71000127c8(fn_7100078e54(angles.x, angles.y, angles.z), *m));
}

// The matrix's third column: where it turns the z axis to.
static inline CVector3D Forward(const Matrix44& m) {
    return CVector3D{m.m[2], m.m[6], m.m[10]};
}

bool fn_71007072a4(UnkPathWalker_l7072a4* self) {
    UnkPathWalk_l7072a4& walk = self->walk;
    UnkPathNode_l7072a4& start = self->list.At(walk.index);
    const UnkObject_0x100* link = start.Link();
    if (!start.IsLink())
        return false;
    if (UnkLinkUser_l7072a4* user = self->owner->user) {
        if (!user->vtable->CanTakeLink(user, link))
            return false;
    }
    if (UnkLinkUser_l7072a4* user = self->owner->user) {
        if (user->vtable->HandlesLink(user, link))
            return false;
    }

    bool side_known = false;
    u8 reversed = 0;  // 1 when the path goes on against the exit
    u32 count = self->list.Count();
    for (u32 i = walk.index + 1; i < count; ++i) {
        UnkPathNode_l7072a4& node = self->list.At(i);
        walk.target = *node.GetPos();
        if (!side_known && i >= walk.index + 2) {
            Matrix44 exit_matrix;
            SetIdentity(&exit_matrix);
            Rotate(&exit_matrix, start.exit.angles);
            CVector2D exit_direction;
            {
                CVector3D forward = Forward(exit_matrix);
                fn_710007b430(&exit_direction, &forward);
            }
            CVector2D position;
            fn_710007b430(&position, reinterpret_cast<const CVector3D*>(node.GetPos()));
            if (!IsNearPoint(position, start.exit.position) || node.IsLink()) {
                CVector2D onward = position - start.exit.position;
                if (node.IsLink()) {
                    Matrix44 enter_matrix;
                    SetIdentity(&enter_matrix);
                    Rotate(&enter_matrix, node.enter.angles);
                    CVector3D forward = Forward(enter_matrix);
                    fn_710007b444(&onward, reinterpret_cast<const UnkVec3*>(&forward));
                }
                if (Dot(exit_direction, onward) < 0.0f)
                    reversed = 1;
                side_known = true;
            }
        }
        bool is_link = node.IsLink();
        if (i == count - 1 || is_link) {
            walk.index = i;
            if (node.IsLink())
                break;
        }
    }

    UnkLinkEvent_l7072a4 event;
    event.has_link = false;
    event.field_0x142 = false;
    event.field_0x144 = false;
    event.mode = 4;
    fn_71002b5c90(event.Object(), link);
    event.has_link = true;
    event.field_0x142 = true;
    event.reversed = reversed;
    fn_71010c7e6c(self->owner->movement, &event, 1);
    return true;
}
