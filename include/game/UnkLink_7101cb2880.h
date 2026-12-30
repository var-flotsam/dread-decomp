#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/ErasedValueVector.h"
#include "game/UnkCallbackBase.h"

// A game link (vtable g_unk_7101cb2880, CGameLink<CSpawnPointComponent>'s: game/CGameLink.h). Another view of
// UnkSpawnHolder (game/UnkSpawnHolder.h).
struct UnkLink_7101cb2880 : UnkCallbackBase {  // vtable g_unk_7101cb2880
    virtual void vf8();
    UnkRefCounted* field_0x38;

    UnkLink_7101cb2880(const UnkLink_7101cb2880& other) : field_0x38(nullptr) {
        UnkRefCounted* p = other.field_0x38;
        if (p != field_0x38) {
            if (p)
                ++p->ref_count;
            if (UnkRefCounted* old = field_0x38) {
                if (--old->ref_count == 0)
                    old->Delete();
            }
            field_0x38 = p;
        }
        field_0x30 = other.field_0x30;
        fn_710023b29c(&path, &other.path);
    }

    UnkLink_7101cb2880(UnkLink_7101cb2880&& other);  // fn_710111fd80

    ~UnkLink_7101cb2880() {
        if (UnkRefCounted* p = field_0x38) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};
