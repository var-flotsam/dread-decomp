// CHydrogigaAIComponent's unit (tools/tu_map.py unit 883): the destructor. Its members go last first: the
// navigation links, the listeners, the parts holding string id arrays, the callback lists, the reflected
// values, the dictionary and two counted pointers, then the boss base destructor. Names and layouts are placeholders.
#include "base/UnkCloneHelpers.h"
#include "base/UnkDestructors.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAttack.h"
#include "game/CBossAIComponent.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/UnkTU341.h"
#include "game/UnkTU883.h"
#include "game/navmesh/SNavMeshPath.h"
#include "game_s2/UnkWeakHandle.h"
#include "types.h"

using base::global::CStrId;

extern void* g_unk_7101a50bc0[];  // the component's vtable
extern void* g_unk_7101a504d0[];
extern void* g_unk_7101a505c8[];
extern void* g_unk_7101a514b8[];
extern void* g_unk_7101a51460[];

struct UnkHydrogigaEntry_l5baa34;
void fn_71005bdf1c(UnkHydrogigaEntry_l5baa34* self);

struct UnkHydrogigaCallbacks_l5baa34;
template <>
struct base::UnkCallbackTraits<UnkHydrogigaCallbacks_l5baa34> {
    static char* vtable() { return reinterpret_cast<char*>(g_unk_7101a33fa0); }
    static char* base_vtable() { return reinterpret_cast<char*>(g_unk_7101a20998); }
};
using UnkHydrogigaCallbackList_l5baa34 = base::UnkCallbackListShort<UnkHydrogigaCallbacks_l5baa34>;

// The counted link a listener holds; the object it is registered with is at +0x10.
struct UnkHydrogigaLink_l5baa34 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Release();  // 0x10
    u32 ref_count;
    void* owner;
};

// A listener that unregisters from its link's owner (fn_710117b3f0) on destruction.
struct UnkHydrogigaListener_l5baa34 {
    void** vtable;
    u8 pad_0x8[0x10];
    UnkHydrogigaLink_l5baa34* link;

    ~UnkHydrogigaListener_l5baa34() {
        vtable = &g_unk_7101a22d48[2];
        if (UnkHydrogigaLink_l5baa34* l = link) {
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

// A part holding an array of string ids; its base is destroyed by fn_71003606c0.
struct UnkHydrogigaIdPart_l5baa34 {
    void** vtable;
    u8 pad_0x8[0x20];
    base::global::CRntVector<CStrId> ids;  // 0x28

    ~UnkHydrogigaIdPart_l5baa34() {
        vtable = g_unk_7101a504d0 + 2;
        ids.Free();
        fn_71003606c0(this);
    }
};

// The id part with a listener at +0x70.
struct UnkHydrogigaListenedPart_l5baa34 : UnkHydrogigaIdPart_l5baa34 {
    u8 pad_0x50[0x20];
    UnkHydrogigaListener_l5baa34 listener;  // 0x70

    ~UnkHydrogigaListenedPart_l5baa34() { vtable = g_unk_7101a505c8 + 2; }
};

// A registration with its list (fn_71005c4828 unregisters it), and two pointers with it.
struct UnkHydrogigaRegistration_l5baa34 {
    void* list;
    void* field_0x8;
    void* field_0x10;

    ~UnkHydrogigaRegistration_l5baa34() {
        if (list) {
            fn_71005c4828(list, &list);
            list = nullptr;
        }
        field_0x10 = nullptr;
        field_0x8 = nullptr;
    }
};

// A reflected value with eight pointers after it (0x70 bytes).
struct UnkHydrogigaValueBase_l5baa34 {
    void** vtable;
    u8 pad_0x8[0x10];
    u8 value[0x18];  // 0x18: destroyed by fn_71000a1c60

    ~UnkHydrogigaValueBase_l5baa34() {
        vtable = g_unk_7101a51460 + 2;
        fn_71000a1c60(reinterpret_cast<base::reflection::UnkReflValue*>(value));
    }
};

struct UnkHydrogigaValue_l5baa34 : UnkHydrogigaValueBase_l5baa34 {
    void* field_0x30;
    void* field_0x38;
    void* field_0x40;
    void* field_0x48;
    void* field_0x50;
    void* field_0x58;
    void* field_0x60;
    void* field_0x68;

    ~UnkHydrogigaValue_l5baa34() {
        field_0x68 = nullptr;
        field_0x60 = nullptr;
        field_0x58 = nullptr;
        field_0x50 = nullptr;
        field_0x48 = nullptr;
        field_0x40 = nullptr;
        field_0x38 = nullptr;
        field_0x30 = nullptr;
    }
};

struct UnkHydrogigaState_l5baa34 {
    void** vtable;
    u8 pad_0x8[0x8];
    void* field_0x10;
    void* field_0x18;
    u32 field_0x20;
    u8 pad_0x24[0x8c];

    ~UnkHydrogigaState_l5baa34() {
        vtable = g_unk_7101a514b8 + 2;
        field_0x18 = nullptr;
        field_0x10 = nullptr;
        field_0x20 = 0;
    }
};

// A dictionary entry (0x58 bytes), destroyed out of line.
struct UnkHydrogigaEntry_l5baa34 {
    u8 data[0x58];
    ~UnkHydrogigaEntry_l5baa34() { fn_71005bdf1c(this); }
};

// The entries by id, owning both arrays.
struct UnkHydrogigaEntries_l5baa34 : base::global::CRntSmallDictionary<CStrId, UnkHydrogigaEntry_l5baa34> {
    ~UnkHydrogigaEntries_l5baa34() {
        Clear();
        if (keys)
            allocator->Free(keys);
        if (values)
            allocator->Free(values);
    }
};

// The boss's place in the navigation list, and the two pointers that go with it.
struct UnkHydrogigaNavLink_l5baa34 {
    UnkLinkList* list;
    void* field_0x8;
    void* field_0x10;

    ~UnkHydrogigaNavLink_l5baa34() {
        if (list) {
            fn_71002aeb9c(list, &list);
            list = nullptr;
        }
        field_0x10 = nullptr;
        field_0x8 = nullptr;
    }
};

struct UnkHydrogigaAIComponent_l5baa34 {
    void** vtable;
    u8 pad_0x8[0x149a0];
    base::UnkRefPtrMember field_0x149a8;
    base::UnkRefPtrMember field_0x149b0;
    u8 pad_0x149b8[0x28];
    UnkHydrogigaEntries_l5baa34 entries;  // 0x149e0
    UnkHydrogigaValue_l5baa34 value_a;    // 0x14a08
    UnkHydrogigaValue_l5baa34 value_b;
    UnkHydrogigaValue_l5baa34 value_c;
    UnkHydrogigaValue_l5baa34 value_d;
    UnkHydrogigaValue_l5baa34 value_e;
    UnkHydrogigaValue_l5baa34 value_f;
    UnkHydrogigaState_l5baa34 state;                      // 0x14ca8
    UnkHydrogigaCallbackList_l5baa34 callbacks_a;         // 0x14d58
    UnkHydrogigaCallbackList_l5baa34 callbacks_b;         // 0x14d98
    UnkHydrogigaRegistration_l5baa34 registration;        // 0x14dd8
    u8 pad_0x14df0[0x10];
    UnkHydrogigaListenedPart_l5baa34 part_a;              // 0x14e00
    UnkHydrogigaIdPart_l5baa34 part_b;                    // 0x14e90
    u8 pad_0x14ee0[0x18];
    UnkHydrogigaIdPart_l5baa34 part_c;                    // 0x14ef8
    u8 pad_0x14f48[0x28];
    UnkHydrogigaIdPart_l5baa34 part_d;                    // 0x14f70
    u8 pad_0x14fc0[0x18];
    UnkHydrogigaIdPart_l5baa34 part_e;                    // 0x14fd8
    u8 pad_0x15028[0x18];
    UnkHydrogigaListener_l5baa34 listener;                // 0x15040
    UnkHydrogigaNavLink_l5baa34 nav;                      // 0x15060
};
static_assert(__builtin_offsetof(UnkHydrogigaAIComponent_l5baa34, entries) == 0x149e0, "layout");
static_assert(__builtin_offsetof(UnkHydrogigaAIComponent_l5baa34, state) == 0x14ca8, "layout");
static_assert(__builtin_offsetof(UnkHydrogigaAIComponent_l5baa34, registration) == 0x14dd8, "layout");
static_assert(__builtin_offsetof(UnkHydrogigaAIComponent_l5baa34, part_a) == 0x14e00, "layout");
static_assert(__builtin_offsetof(UnkHydrogigaAIComponent_l5baa34, part_d) == 0x14f70, "layout");
static_assert(__builtin_offsetof(UnkHydrogigaAIComponent_l5baa34, nav) == 0x15060, "layout");

void fn_71005baa34(UnkHydrogigaAIComponent_l5baa34* self) {
    self->vtable = g_unk_7101a50bc0 + 2;
    self->nav.~UnkHydrogigaNavLink_l5baa34();
    self->listener.~UnkHydrogigaListener_l5baa34();
    self->part_e.~UnkHydrogigaIdPart_l5baa34();
    self->part_d.~UnkHydrogigaIdPart_l5baa34();
    self->part_c.~UnkHydrogigaIdPart_l5baa34();
    self->part_b.~UnkHydrogigaIdPart_l5baa34();
    self->part_a.~UnkHydrogigaListenedPart_l5baa34();
    self->registration.~UnkHydrogigaRegistration_l5baa34();
    self->callbacks_b.~UnkHydrogigaCallbackList_l5baa34();
    self->callbacks_a.~UnkHydrogigaCallbackList_l5baa34();
    self->state.~UnkHydrogigaState_l5baa34();
    self->value_f.~UnkHydrogigaValue_l5baa34();
    self->value_e.~UnkHydrogigaValue_l5baa34();
    self->value_d.~UnkHydrogigaValue_l5baa34();
    self->value_c.~UnkHydrogigaValue_l5baa34();
    self->value_b.~UnkHydrogigaValue_l5baa34();
    self->value_a.~UnkHydrogigaValue_l5baa34();
    self->entries.~UnkHydrogigaEntries_l5baa34();
    self->field_0x149b0.~UnkRefPtrMember();
    self->field_0x149a8.~UnkRefPtrMember();
    fn_71003ac388(reinterpret_cast<UnkBossAI_l3ac388*>(self));
}
