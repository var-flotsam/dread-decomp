// CDoorLifeComponent unit (unit 1376): tells whether the door may close on an actor: not when the actor's
// shape touches the door's box, nor when the actor's path crosses a cell the door's navmesh item blocks.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/IsNear.h"
#include "game/CEnemyMovement.h"
#include "game/CNavMeshItemComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkObject_0x100.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU372.h"
#include "game/UnkTU376.h"
#include "game/malloc.h"
#include "types.h"

namespace base { namespace reflection { struct ReflectedObject; } }
using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkBox2D;
struct UnkContactPointA5_b61;
template <u32 N>
struct UnkContactBuffer;

bool fn_71009c5ca0(ReflectedObject* item, u16 cell);

// A contact buffer: only the count is set here.
struct UnkDoorContacts_l8da2e4 {
    u32 count;
    u8 points[0xfc];
};

// A cell the path crosses.
struct UnkDoorPathCell_l8da2e4 {
    u16 cell;
    u8 pad_0x2[2];
};

// A navigation path: the cells it starts and ends in (-1 for none) and the cells it crosses.
struct UnkDoorPath_l8da2e4 {
    u8 pad_0x0[2];
    s16 from;  // 0x2
    u8 pad_0x4[0x1e - 0x4];
    s16 to;  // 0x1e
    u8 pad_0x20[0x80 - 0x20];
    UnkDoorPathCell_l8da2e4* cells;  // 0x80
    u32 count;                       // 0x88
    u8 pad_0x8c[0x100 - 0x8c];

    UnkDoorPath_l8da2e4() { fn_71002b57bc(Object()); }
    ~UnkDoorPath_l8da2e4() { fn_71002b6094(Object()); }
    UnkDoorPath_l8da2e4& operator=(const UnkDoorPath_l8da2e4& other) {
        fn_71002b5c90(Object(), other.Object());
        return *this;
    }
    UnkDoorPathCell_l8da2e4* begin() { return cells; }
    UnkDoorPathCell_l8da2e4* end() { return cells + count; }
    UnkObject_0x100* Object() { return reinterpret_cast<UnkObject_0x100*>(this); }
    const UnkObject_0x100* Object() const { return reinterpret_cast<const UnkObject_0x100*>(this); }
};
static_assert(sizeof(UnkDoorPath_l8da2e4) == 0x100, "layout");

struct UnkDoorMovement_l8da2e4 {
    u8 pad_0x0[0x1870];
    UnkDoorPath_l8da2e4 path;  // 0x1870
    bool has_path;             // 0x1970
};

struct UnkDoorShape_l8da2e4 {
    virtual void vf_0x0();
    u8 pad_0x8[0x40 - 0x8];
    u8 geometry[0x20];  // 0x40
    bool dirty;         // 0x60
    void Update() {
        typedef void (*Fn)(UnkDoorShape_l8da2e4*);
        (*reinterpret_cast<Fn**>(this))[0x98 / 8](this);
    }
};

struct UnkDoorCollision_l8da2e4 {
    UnkDoorShape_l8da2e4* Shape() {
        typedef UnkDoorShape_l8da2e4* (*Fn)(UnkDoorCollision_l8da2e4*);
        return (*reinterpret_cast<Fn**>(this))[0x2a8 / 8](this);
    }
};

struct UnkDoorActor_l8da2e4 {
    u8 pad_0x0[0x1f8];
    UnkDoorCollision_l8da2e4* collision;  // 0x1f8
    u8 pad_0x200[0x218 - 0x200];
    UnkDoorMovement_l8da2e4* movement;  // 0x218
};

struct UnkDoorBox_l8da2e4 {
    f32 min_x, min_y;
    f32 max_x, max_y;
};

struct UnkDoorLife_l8da2e4 {
    u8 pad_0x0[0x30];
    UnkWeakTarget* owner;  // 0x30
    u8 pad_0x38[0x7a4 - 0x38];
    UnkDoorBox_l8da2e4 box;  // 0x7a4
};

bool fn_71008da2e4(UnkDoorLife_l8da2e4* self, UnkDoorActor_l8da2e4* actor) {
    if (!actor)
        return true;
    UnkDoorBox_l8da2e4& box = self->box;
    if (!(IsNear(box.max_x - box.min_x, 0.0f) && IsNear(box.max_y - box.min_y, 0.0f)) &&
        g_unk_7101d47310->field_0x608 && g_unk_7101d47310->field_0x608->field_0x820 && actor->collision) {
        if (UnkDoorShape_l8da2e4* shape = actor->collision->Shape()) {
            if (shape->dirty)
                shape->Update();
            UnkDoorContacts_l8da2e4 contacts;
            contacts.count = 0;
            if (fn_710012b330(reinterpret_cast<const UnkBox2D*>(&box), shape->geometry,
                              reinterpret_cast<UnkContactBuffer<4>*>(&contacts), true))
                return false;
        }
    }
    UnkDoorMovement_l8da2e4* movement = actor->movement;
    if (!movement || fn_71010cc3a4(movement) != 4)
        return true;
    UnkDoorPath_l8da2e4 path;
    if (movement->has_path)
        path = movement->path;
    if (!movement->has_path || path.from == -1 || path.to == -1 || path.count == 0)
        return true;
    void* target = fn_71002b3b84(self->owner);
    if (!target)
        return true;
    ReflectedObject* item = fn_71009c0e24(target, g_unk_7172731778[0].data->Key());
    if (!item)
        return true;
    bool free = true;
    for (const UnkDoorPathCell_l8da2e4& p : path) {
        const bool blocked = fn_71009c5ca0(item, p.cell);
        free &= !blocked;
        if (blocked)
            break;
    }
    return free;
}
