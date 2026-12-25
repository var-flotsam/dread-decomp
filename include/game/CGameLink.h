#pragma once

// A link to an object of the scene (reflection: CGameLink<CActor>, the type of every wp* member of the spawn
// point component; 0x40 bytes). It names its target by a key and resolves it once: while `state` is 1 the
// key is looked up into a counted reference to the target's weak handle, which is stored in `handle`, and the
// state becomes 2. The handle's object (+0x10) is the target. Several units resolve links with their own
// copies of the same two functions (the spawn point's unit with fn_710023b580 and fn_7100234f78).
// The link is polymorphic: reflection destroys one through its vtable (refl_Destroy, DestroyDestructorFirst)
// and so does an array of links (CRntVector<CGameLink<CActor>>::Free in fn_7101125c90); a member link is
// destroyed inline, the link's part (the handle) first, then its base's (the callback array). The base,
// CBaseGameLink, is reflection's name: it registers the class "CBaseGameLink" (fn_7100da54b0) and gives its
// type as the base of every CGameLink<T> it registers (CActor, CEntity, CLogicCamera, CSpawnPointComponent). The member names
// are inferred from what the lookup and the destructors do with them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/ErasedValueVector.h"
#include "base/CountedRef.h"
#include "base/reflection/ReflectedValue.h"
#include "types.h"

// The base of every link (reflection's name; it was UnkGameLinkBase): the callback array the lookup
// reads (+0x8).
struct CBaseGameLink {  // vtable g_unk_7101a20998
    virtual ~CBaseGameLink() {}
    OwnedErasedValueVector callbacks;  // 0x8: what the lookup reads
};

// The weak handle a resolved link holds (base::RefCounted's layout): its target at +0x10.
template <class T>
struct CGameLinkHandle : base::RefCounted {
    T* target;  // 0x10
};

// The vtable is CGameLink<CActor>'s; another instance has its own (UnkSpawnHolder's g_unk_7101cb2880 is
// likely CGameLink<CSpawnPointComponent>'s), which check.py would report as a RELOC where one is used.
template <class T>
struct CGameLink : CBaseGameLink {  // vtable g_unk_7101a20950
    // 0x30: 1 until resolved, then 2. The four bytes after it are alignment padding: CGameLink<CActor>'s
    // construct, copy and assignments (0x7100245688 to 0x7100245814) read and write only these 32 bits,
    // and nothing in main reads or writes them on their own.
    u32 state;
    base::CountedRef handle;  // 0x38

    virtual ~CGameLink() {
        if (base::RefCounted* p = handle.ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }

    // Reflection's value operations of each instance it describes (CGameLink<CActor> and others),
    // src/reflection/class_values_*.cpp.
    DREAD_REFLECTED_VALUE_MEMBERS;

    // The resolved target, or null; the link must have been resolved.
    T* Target() const {
        CGameLinkHandle<T>* h = static_cast<CGameLinkHandle<T>*>(handle.ptr);
        return h ? h->target : nullptr;
    }
};
