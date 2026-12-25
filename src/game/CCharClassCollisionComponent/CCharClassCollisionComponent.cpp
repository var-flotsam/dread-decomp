// Destructors (complete and deleting) of an object in the CCharClassCollisionComponent unit
// (vtable 0x7101a6fd78): its keyed string ids at +0xa0 (fn_710079b944), the string at +0x58, then
// the base destructor fn_71011acd74.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkKeyedStrIds.h"
#include "base/global/CRntString.h"
#include "game/CCharClassCollisionComponent.h"
#include "game/CCharClassComponent.h"
#include "types.h"

using base::global::CRntString;

struct UnkObject_71011ace00;
struct UnkIdObject_8da5c0;
void fn_710079b944(UnkKeyedStrIds* self);

struct UnkCollisionBase {
    void** vtable;
    u8 unk_0x8[0x50];
    ~UnkCollisionBase() {
        fn_71011acd74(reinterpret_cast<UnkIdObject_8da5c0*>(this));
    }
};

struct UnkCollisionKeyedIds {
    UnkKeyedStrIds ids;
    ~UnkCollisionKeyedIds() { fn_710079b944(&ids); }
};

struct UnkCollisionDef : UnkCollisionBase {
    CRntString name;
    u8 unk_0x88[0x18];
    UnkCollisionKeyedIds keyed;

    ~UnkCollisionDef() { vtable = g_unk_7101a6fd78 + 2; }
};

void CCharClassCollisionComponent_Destroy(UnkCollisionDef* self) { self->~UnkCollisionDef(); }
void CCharClassCollisionComponent_DestroyAndDelete(UnkCollisionDef* self) {
    self->~UnkCollisionDef();
    operator delete(self);
}
