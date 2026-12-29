// A component of the CDemolitionBlockComponent unit (the one UnkDemolitionBlockCtor.cpp constructs):
// its destructor. The two arrays at +0x108 and +0xe0, the listener at +0xc0, the string-id table at
// +0x90 and the name at +0x88, then the activatable component's destructor (fn_71007b00cc).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/UnkStrIdTable.h"
#include "base/global/CRntVector.h"
#include "game/CAbilityGhostAura.h"
#include "game/CDemolitionBlockComponent.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

// An array element (0x40 bytes) destroyed through its vtable.
struct UnkDemolitionBlockEntry_l7afecc {
    virtual ~UnkDemolitionBlockEntry_l7afecc();
    u8 pad_0x8[0x38];
};

// A listener that unregisters from its link's target (fn_710117b3f0) on destruction.
struct UnkDemolitionBlockListener_l7afecc {
    void** vtable;
    u8 pad_0x8[0x10];
    WeakHandle* link;

    ~UnkDemolitionBlockListener_l7afecc() {
        vtable = &g_unk_7101a22d48[2];
        if (WeakHandle* l = link) {
            bool held = true;
            if (UnkWeakTarget* target = l->target) {
                fn_710117b3f0(target, this);
                l = link;
                held = l != nullptr;
            }
            if (held && --l->ref_count == 0)
                l->vf_0x10();
        }
    }
};

struct UnkDemolitionBlock_l7afecc {
    void** vtable;
    u8 pad_0x8[0x80];
    base::UnkStrIdMember name;                                            // 0x88
    UnkOwnedStrIdTable table;                                             // 0x90
    u8 pad_0xb8[0x8];
    UnkDemolitionBlockListener_l7afecc listener;                          // 0xc0
    base::global::CRntVector<UnkDemolitionBlockEntry_l7afecc> entries_a;  // 0xe0
    base::global::CRntVector<UnkDemolitionBlockEntry_l7afecc> entries_b;  // 0x108
};
static_assert(__builtin_offsetof(UnkDemolitionBlock_l7afecc, table) == 0x90, "layout");
static_assert(__builtin_offsetof(UnkDemolitionBlock_l7afecc, listener) == 0xc0, "layout");
static_assert(__builtin_offsetof(UnkDemolitionBlock_l7afecc, entries_b) == 0x108, "layout");

void fn_71007afecc(UnkDemolitionBlock_l7afecc* self) {
    self->vtable = g_unk_7101a70380 + 2;
    self->entries_b.Free();
    self->entries_a.Free();
    self->listener.~UnkDemolitionBlockListener_l7afecc();
    self->table.~UnkOwnedStrIdTable();
    using base::UnkStrIdMember;
    self->name.~UnkStrIdMember();
    fn_71007b00cc(reinterpret_cast<UnkActivatable_b44a2<0x48>*>(self));
}
