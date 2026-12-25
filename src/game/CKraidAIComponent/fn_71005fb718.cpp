// CKraidAIComponent's unit (tools/tu_map.py unit 921): the destructor. Its members go last first: the
// navigation links, the listener, the callback lists, the three parts with their own listeners and the
// plain objects between them, then the boss base destructor (fn_71003ac388).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAttack.h"
#include "game/CBossAIComponent.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CKraidAIComponent.h"
#include "game/UnkTU341.h"
#include "game/navmesh/SNavMeshPath.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

extern void* g_unk_7101a53d18[];
extern void* g_unk_7101a53e10[];
extern void* g_unk_7101a54100[];

struct UnkKraidCallbacksX_l5fb718;
template <>
struct base::UnkCallbackTraits<UnkKraidCallbacksX_l5fb718> {
    static char* vtable() { return reinterpret_cast<char*>(g_unk_7101a33fa0); }
    static char* base_vtable() { return reinterpret_cast<char*>(g_unk_7101a20998); }
};
using UnkKraidCallbackListX_l5fb718 = base::UnkCallbackListShort<UnkKraidCallbacksX_l5fb718>;

struct UnkKraidCallbacksY_l5fb718;
template <>
struct base::UnkCallbackTraits<UnkKraidCallbacksY_l5fb718> {
    static char* vtable() { return reinterpret_cast<char*>(g_unk_7101a20950); }
    static char* base_vtable() { return reinterpret_cast<char*>(g_unk_7101a20998); }
};
using UnkKraidCallbackListY_l5fb718 = base::UnkCallbackListShort<UnkKraidCallbacksY_l5fb718>;

// The counted link a listener holds; the object it is registered with is at +0x10.
struct UnkKraidLink_l5fb718 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Release();  // 0x10
    u32 ref_count;
    void* owner;
};

// A listener that unregisters from its link's owner (fn_710117b3f0) on destruction.
struct UnkKraidListener_l5fb718 {
    void** vtable;
    u8 pad_0x8[0x10];
    UnkKraidLink_l5fb718* link;

    ~UnkKraidListener_l5fb718() {
        vtable = &g_unk_7101a22d48[2];
        if (UnkKraidLink_l5fb718* l = link) {
            bool held = true;
            if (void* owner = l->owner) {
                fn_710117b3f0(static_cast<UnkWeakTarget*>(owner), this);
                l = link;
                held = l != nullptr;
            }
            if (held && --l->ref_count == 0)
                l->Release();
        }
    }
};

// A plain object destroyed by fn_71003606c0.
struct UnkKraidPlain_l5fb718 {
    u8 data[8];
    ~UnkKraidPlain_l5fb718() { fn_71003606c0(this); }
};

// The base of the three parts: destroyed by fn_71003606c0.
struct UnkKraidPartBase_l5fb718 {
    void** vtable;
    ~UnkKraidPartBase_l5fb718() { fn_71003606c0(this); }
};

// The part at +0x14a38.
struct UnkKraidPartC_l5fb718 : UnkKraidPartBase_l5fb718 {
    u8 pad_0x8[0x28];
    UnkKraidListener_l5fb718 listener;  // 0x30

    ~UnkKraidPartC_l5fb718() { vtable = g_unk_7101a54100 + 2; }
};

// The part at +0x14ad8.
struct UnkKraidPartB_l5fb718 : UnkKraidPartBase_l5fb718 {
    u8 pad_0x8[0x30];
    UnkKraidListener_l5fb718 listener;  // 0x38

    ~UnkKraidPartB_l5fb718() { vtable = g_unk_7101a53e10 + 2; }
};

// The part at +0x14c00.
struct UnkKraidPartA_l5fb718 : UnkKraidPartBase_l5fb718 {
    u8 pad_0x8[0x40];
    UnkKraidListener_l5fb718 listener;  // 0x48

    ~UnkKraidPartA_l5fb718() { vtable = g_unk_7101a53d18 + 2; }
};

// The boss's place in the navigation list, and the two pointers that go with it.
struct UnkKraidNavLink_l5fb718 {
    UnkLinkList* list;
    void* field_0x8;
    void* field_0x10;

    ~UnkKraidNavLink_l5fb718() {
        if (list) {
            fn_71002aeb9c(list, &list);
            list = nullptr;
        }
        field_0x10 = nullptr;
        field_0x8 = nullptr;
    }
};

struct UnkKraidItem_l5fb718 {
    u8 data[8];
};

struct UnkKraidAIComponentD_l5fb718 {
    void** vtable;
    u8 pad_0x8[0x149e0];
    base::global::CRntVector<UnkKraidItem_l5fb718> items;  // 0x149e8
    u8 pad_0x14a10[0x8];
    UnkKraidNavLink_l5fb718 nav_c;                         // 0x14a18
    u8 pad_0x14a30[0x8];
    UnkKraidPartC_l5fb718 part_c;                          // 0x14a38
    u8 pad_0x14a88[0x18];
    UnkKraidPlain_l5fb718 plain_e;                         // 0x14aa0
    u8 pad_0x14aa8[0x30];
    UnkKraidPartB_l5fb718 part_b;                          // 0x14ad8
    u8 pad_0x14b30_[0x0];
    UnkKraidPlain_l5fb718 plain_d;                         // 0x14b30
    u8 pad_0x14b38[0x48];
    UnkKraidPlain_l5fb718 plain_c;                         // 0x14b80
    u8 pad_0x14b88[0x38];
    UnkKraidPlain_l5fb718 plain_b;                         // 0x14bc0
    u8 pad_0x14bc8[0x38];
    UnkKraidPartA_l5fb718 part_a;                          // 0x14c00
    u8 pad_0x14c68_[0x0];
    UnkKraidPlain_l5fb718 plain_a;                         // 0x14c68
    u8 pad_0x14c70[0x30];
    UnkKraidCallbackListY_l5fb718 callbacks_e;             // 0x14ca0
    u8 pad_0x14ce0[0x10];
    UnkKraidCallbackListY_l5fb718 callbacks_d;             // 0x14cf0
    u8 pad_0x14d30[0x10];
    UnkKraidCallbackListX_l5fb718 callbacks_c;             // 0x14d40
    UnkKraidCallbackListX_l5fb718 callbacks_b;             // 0x14d80
    UnkKraidCallbackListX_l5fb718 callbacks_a;             // 0x14dc0
    u8 pad_0x14e00[0x8];
    UnkKraidListener_l5fb718 listener;                     // 0x14e08
    u8 pad_0x14e28[0x10];
    UnkKraidNavLink_l5fb718 nav_b;                         // 0x14e38
    UnkKraidNavLink_l5fb718 nav_a;                         // 0x14e50
};
static_assert(__builtin_offsetof(UnkKraidAIComponentD_l5fb718, items) == 0x149e8, "layout");
static_assert(__builtin_offsetof(UnkKraidAIComponentD_l5fb718, part_c) == 0x14a38, "layout");
static_assert(__builtin_offsetof(UnkKraidAIComponentD_l5fb718, part_b) == 0x14ad8, "layout");
static_assert(__builtin_offsetof(UnkKraidAIComponentD_l5fb718, plain_d) == 0x14b30, "layout");
static_assert(__builtin_offsetof(UnkKraidAIComponentD_l5fb718, part_a) == 0x14c00, "layout");
static_assert(__builtin_offsetof(UnkKraidAIComponentD_l5fb718, plain_a) == 0x14c68, "layout");
static_assert(__builtin_offsetof(UnkKraidAIComponentD_l5fb718, callbacks_e) == 0x14ca0, "layout");
static_assert(__builtin_offsetof(UnkKraidAIComponentD_l5fb718, callbacks_a) == 0x14dc0, "layout");
static_assert(__builtin_offsetof(UnkKraidAIComponentD_l5fb718, listener) == 0x14e08, "layout");
static_assert(__builtin_offsetof(UnkKraidAIComponentD_l5fb718, nav_a) == 0x14e50, "layout");

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71005fb718(UnkKraidAIComponentD_l5fb718* self) {
    self->vtable = g_unk_7101a54408 + 2;
    self->nav_a.~UnkKraidNavLink_l5fb718();
    self->nav_b.~UnkKraidNavLink_l5fb718();
    self->listener.~UnkKraidListener_l5fb718();
    self->callbacks_a.~UnkKraidCallbackListX_l5fb718();
    self->callbacks_b.~UnkKraidCallbackListX_l5fb718();
    self->callbacks_c.~UnkKraidCallbackListX_l5fb718();
    self->callbacks_d.~UnkKraidCallbackListY_l5fb718();
    self->callbacks_e.~UnkKraidCallbackListY_l5fb718();
    self->plain_a.~UnkKraidPlain_l5fb718();
    self->part_a.~UnkKraidPartA_l5fb718();
    self->plain_b.~UnkKraidPlain_l5fb718();
    self->plain_c.~UnkKraidPlain_l5fb718();
    self->plain_d.~UnkKraidPlain_l5fb718();
    self->part_b.~UnkKraidPartB_l5fb718();
    self->plain_e.~UnkKraidPlain_l5fb718();
    self->part_c.~UnkKraidPartC_l5fb718();
    self->nav_c.~UnkKraidNavLink_l5fb718();
    self->items.Free();
    fn_71003ac388(reinterpret_cast<UnkBossAI_l3ac388*>(self));
}
