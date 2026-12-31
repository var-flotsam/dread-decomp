// From unit 2505 of data/tu_map.csv (0x7100d45df0-0x7100d46804, no class hint), in the 2D collision
// code (game::logic::collision): fn_7100d462b4 reads a collision shape from a stream, creating the
// shape its type name names (an aligned or oriented box, a segment, a circle, a capsule, a compound
// or a polygon collection), handing it to its owner and letting it read the rest.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/UnkNoArg.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU2514.h"
#include "game/UnkTU2517.h"
#include "game/UnkTU56.h"
#include "game/logic/collision/CAABoxShape2D.h"
#include "game/logic/collision/CCapsuleShape2D.h"
#include "game/logic/collision/CCircleShape2D.h"
#include "game/logic/collision/CCollider.h"
#include "game/logic/collision/COBoxShape2D.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "types.h"

struct UnkCollisionShape_d462b4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(void* stream);  // reads the shape
};

struct UnkShapeOwner;

template <class T, void (*Construct)(T*)>
static inline UnkCollisionShape_d462b4* NewShape(u64 size) {
    void* p = AllocateObject(size, 7);
    Construct(static_cast<T*>(p));
    return static_cast<UnkCollisionShape_d462b4*>(p);
}

// Reads a shape of the type named in the stream into `owner`; an unknown name reads nothing more.
void fn_7100d462b4(UnkNoArg, UnkShapeOwner* owner, void* stream) {
    const char* type;
    CRntFile_ReadCString(stream, &type);
    UnkCollisionShape_d462b4* shape;
    if (strcmp(type, "AABOX2D") == 0)
        shape = NewShape<void, fn_7100d5e1b4>(0xc0);
    else if (strcmp(type, "SEGMENT2D") == 0)
        shape = NewShape<void, fn_7100d6936c>(0xc0);
    else if (strcmp(type, "CIRCLE") == 0)
        shape = NewShape<void, fn_7100d61664>(0xb0);
    else if (strcmp(type, "CAPSULE2D") == 0)
        shape = NewShape<void, fn_7100d5ff7c>(0xc0);
    else if (strcmp(type, "COMPOUND2D") == 0)
        shape = NewShape<void, fn_7100d61d90>(0xd0);
    else if (strcmp(type, "OBOX2D") == 0)
        shape = NewShape<void, fn_7100d682dc>(0xd8);
    else if (strcmp(type, "POLYCOLLECTION2D") == 0)
        shape = NewShape<UnkPolygonCollectionShape_b42a3, fn_7100d62b04>(0x120);
    else
        return;
    // The owner gets the shape, and owns it.
    CCollider_SetShape(reinterpret_cast<UnkColliderShapeHolder_b46a3*>(owner), reinterpret_cast<UnkColliderShape_b46a3*>(shape), true);
    shape->vf_0x20(stream);
}
