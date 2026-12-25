// CEmmyAIComponent's unit (tools/tu_map.py unit 811): the E.M.M.I. AI component's destructor. It takes its two
// labels out of the render manager (fading out the sound that goes with the second), then its members go, last
// first, and the base AI component.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/snd/SoundSlot.h"
#include "base/snd/UnkSound.h"
#include "game/CAbilityGhostAura.h"
#include "game/CBehaviorTreeAIComponent.h"
#include "game/UnkMeshListener.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU363.h"
#include "game/UnkTU39.h"
#include "game/UnkTU811.h"
#include "game/navmesh/SNavMeshPath.h"
#include "game_s2/UnkOwnedList.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::UnkRefPtrMember;
using base::global::CRntVector;
using base::global::CStrId;

struct UnkComponentBase_b0194;
struct UnkWordRefPtrArray;
struct UnkGrabAttack_505744;
struct UnkEmmyNodeRecord_A3_b69;
struct UnkObject_71004f3584;
struct UnkObject_7100500614;

extern void* g_unk_7101a482c8[];
extern char g_unk_7101a48b80[];
void fn_710053f35c(UnkComponentBase_b0194* self);
void fn_7100573128(UnkComponentBase_b0194* self);
void fn_71002b24e8(void* node);
void fn_71007051f0(UnkWordRefPtrArray* self);
void fn_7100505744(UnkGrabAttack_505744* self);
void fn_710053ff9c(UnkEmmyNodeRecord_A3_b69* self);
void fn_71004f3584(UnkObject_71004f3584* self);
void fn_7100500614(UnkObject_7100500614* self);

// A member whose destructor is out of line: `Dtor` destroys it.
template <class T, void (*Dtor)(T*), u32 Size>
struct alignas(8) UnkMember_l53f510 {
    u8 raw[Size];
    ~UnkMember_l53f510() { Dtor(reinterpret_cast<T*>(this)); }
};

// A growable array that frees its elements and storage when destroyed.
template <class T>
struct UnkVector_l53f510 : CRntVector<T> {
    ~UnkVector_l53f510() { this->Free(); }
};

// A fixed-capacity array: the count, then room for N elements.
template <class T, u32 N>
struct UnkFixedVector_l53f510 {
    u32 count;
    u8 storage[N * sizeof(T)];

    T* items() { return reinterpret_cast<T*>(storage); }
    ~UnkFixedVector_l53f510() {
        for (u32 i = 0; i < count; ++i)
            items()[i].~T();
        count = 0;
    }
};

struct UnkNamedEntry_l53f510 {
    u8 pad_0x0[0x40];
    CStrId name;  // 0x40
};
static_assert(sizeof(UnkNamedEntry_l53f510) == 0x48, "UnkNamedEntry_l53f510 layout");

// An element with a virtual destructor.
struct UnkPolyEntry_l53f510 {
    virtual ~UnkPolyEntry_l53f510();
    u8 pad_0x8[0x38];
};

// A callback registered in a set; it takes itself off when destroyed. `Remove` is the set's Remove, whose
// out-of-line instances have parameter types of their own.
template <class Set, class Item, void (*Remove)(Set*, Item*)>
struct UnkCallback_l53f510 {
    base::DeferredSet<void>* owner;
    void* context;
    void* fn;

    void Detach() {
        if (owner) {
            Remove(reinterpret_cast<Set*>(owner), reinterpret_cast<Item*>(this));
            owner = nullptr;
        }
    }
    ~UnkCallback_l53f510() {
        Detach();
        fn = nullptr;
        context = nullptr;
    }
};
using UnkEventCallback_l53f510 = UnkCallback_l53f510<base::DeferredSet<void>, void, fn_71004f3ea4>;
using UnkTutoCallback_l53f510 = UnkCallback_l53f510<UnkTutoHandle, UnkTutoHandle*, fn_7100565ef0>;
using UnkMeshCallback_l53f510 = UnkCallback_l53f510<UnkMeshListeners, UnkMeshListener, fn_7100566080>;

// A set of callbacks: they forget the set when it is destroyed.
struct UnkCallbackSet_l53f510 : base::DeferredSet<base::DeferredCallback<f32>> {
    ~UnkCallbackSet_l53f510() {
        for (base::DeferredCallback<f32>**it = items.data, **end = it + items.count; it != end; ++it)
            (*it)->owner = nullptr;
        items.count = 0;
        pending_add.count = 0;
        pending_remove.count = 0;
        pending_remove.Free();
        pending_add.Free();
        items.Free();
    }
};
static_assert(sizeof(UnkCallbackSet_l53f510) == 0x80, "UnkCallbackSet_l53f510 layout");

// A counted reference to a weak handle.
struct UnkWeakPtr_l53f510 {
    WeakHandle* handle;

    UnkWeakTarget* Get() const { return handle ? handle->target : nullptr; }
    ~UnkWeakPtr_l53f510() {
        if (WeakHandle* h = handle)
            if (--h->ref_count == 0)
                h->vf_0x10();
    }
};

// A listener linked into its owner's list; it unlinks itself when destroyed.
struct UnkListener_l53f510 {
    void** vtable;
    u8 pad_0x8[0x10];
    UnkWeakPtr_l53f510 owner;  // 0x18

    ~UnkListener_l53f510() {
        vtable = g_unk_7101a22d48 + 2;
        if (UnkWeakTarget* target = owner.Get())
            fn_710117b3f0(target, this);
    }
};

// A list of nodes linked at +0x20, freed through its allocator.
struct UnkListNode_l53f510 {
    u8 pad_0x0[0x20];
    UnkListNode_l53f510* next;  // 0x20
};

struct UnkList_l53f510 {
    void** vtable;
    u32 count;
    UnkListNode_l53f510* head;
    UnkListNode_l53f510* tail;
    base::IAllocator* allocator;

    // CLEANUP(steering): offset-form: two vtables that their other users declare as char arrays
    ~UnkList_l53f510() {
        vtable = reinterpret_cast<void**>(g_unk_7101a48bc0) + 2;
        for (UnkListNode_l53f510* node = head; node;) {
            UnkListNode_l53f510* next = node->next;
            allocator->Free(node);
            node = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
};

struct UnkListOwner_l53f510 {
    void** vtable;
    UnkList_l53f510 list;
    // CLEANUP(steering): offset-form: two vtables that their other users declare as char arrays
    ~UnkListOwner_l53f510() { vtable = reinterpret_cast<void**>(g_unk_7101a48b80) + 2; }
};

// What a label adds to the render manager: the item at +8.
struct UnkRenderLabel_l53f510 {
    void** vtable;
    u8 item[8];
    UnkItemBase_71011a91c4* Item() { return reinterpret_cast<UnkItemBase_71011a91c4*>(item); }
};

// The base AI component.
struct UnkAIComponentBase_l53f510 {
    void** vtable;
    u8 pad_0x8[0x146d0 - 0x8];
    ~UnkAIComponentBase_l53f510() { fn_7100369380(this); }
};

using UnkSearch_l53f510 = UnkMember_l53f510<UnkComponentBase_b0194, fn_710053f35c, 0x100>;
using UnkSearchBase_l53f510 = UnkMember_l53f510<UnkComponentBase_b0194, fn_7100573128, 0x70>;
using UnkKeyList_l53f510 = UnkMember_l53f510<void, fn_710002f67c, 0xb0>;
using UnkMoveSlot_l53f510 = UnkMember_l53f510<UnkMoveSlot_0xb0, fn_7100030a50, 0xb0>;
using UnkPathNode_l53f510 = UnkMember_l53f510<void, fn_71002b24e8, 0x68>;

// The component's searches: two of the derived kind and four of the base one.
struct UnkSearches_l53f510 {
    UnkSearch_l53f510 field_0x0;
    UnkSearch_l53f510 field_0x100;
    UnkSearchBase_l53f510 field_0x200;
    UnkSearchBase_l53f510 field_0x270;
    UnkSearchBase_l53f510 field_0x2e0;
    UnkSearchBase_l53f510 field_0x350;
};
static_assert(sizeof(UnkSearches_l53f510) == 0x3c0, "UnkSearches_l53f510 layout");

struct UnkEmmyAI_l53f510 : UnkAIComponentBase_l53f510 {
    UnkVector_l53f510<UnkVector_l53f510<u32>> lists;  // 0x146d0
    u8 pad_0x146f8[0x20];
    UnkListOwner_l53f510 list_owner;  // 0x14718
    u8 pad_0x14748[0x18];
    u64 field_0x14760;
    u64 field_0x14768;
    CStrId name;  // 0x14770
    u8 pad_0x14778[0x8];
    UnkSearches_l53f510 searches;  // 0x14780
    UnkRefPtrMember field_0x14b40;
    u8 pad_0x14b48[0x18];
    UnkRefPtrMember field_0x14b60;
    u8 pad_0x14b68[0x58];
    UnkMember_l53f510<UnkMsg_b152, fn_7100287954, 0x10> place;  // 0x14bc0
    UnkRefPtrMember field_0x14bd0;
    u8 pad_0x14bd8[0x10];
    UnkRenderLabel_l53f510* label_a;  // 0x14be8
    UnkRenderLabel_l53f510* label_b;  // 0x14bf0
    u8 pad_0x14bf8[0x68];
    UnkRefPtrMember field_0x14c60;
    UnkMeshCallback_l53f510 mesh_callbacks[2];                           // 0x14c68
    UnkMember_l53f510<UnkObject_71002ad0dc, fn_71002ad0dc, 0x8> path;  // 0x14c98
    u8 pad_0x14ca0[0x27724 - 0x14ca0];
    UnkFixedVector_l53f510<UnkNamedEntry_l53f510, 100> entries;  // 0x27724
    u8 pad_0x29348[0x8];
    UnkKeyList_l53f510 field_0x29350;
    UnkEventCallback_l53f510 callback_a;  // 0x29400
    UnkKeyList_l53f510 field_0x29418;
    UnkEventCallback_l53f510 callback_b;  // 0x294c8
    u8 pad_0x294e0[0x48];
    base::snd::SoundHandle sound;  // 0x29528
    u8 pad_0x29538[0x20];
    UnkRefPtrMember field_0x29558;
    UnkMoveSlot_l53f510 field_0x29560;
    UnkMoveSlot_l53f510 field_0x29610;
    u8 pad_0x296c0[0x20];
    UnkVector_l53f510<u32> field_0x296e0;
    UnkMember_l53f510<UnkGrabAttack_505744, fn_7100505744, 0x828> grab_attack;  // 0x29708
    UnkTutoCallback_l53f510 tuto_callbacks[4];                                  // 0x29f30
    UnkCallbackSet_l53f510 callbacks;                                           // 0x29f90
    u8 pad_0x2a010[0x28];
    UnkMember_l53f510<UnkEmmyNodeRecord_A3_b69, fn_710053ff9c, 0x198> nodes;  // 0x2a038
    UnkMember_l53f510<UnkObject_7100500614, fn_7100500614, 0x48> field_0x2a1d0;
    UnkMember_l53f510<UnkObject_71004f3584, fn_71004f3584, 0x50> field_0x2a218;
    UnkMember_l53f510<UnkWordRefPtrArray, fn_71007051f0, 0x30> field_0x2a268;
    UnkPathNode_l53f510 field_0x2a298;
    UnkPathNode_l53f510 field_0x2a300;
    u8 pad_0x2a368[0x10];
    UnkKeyList_l53f510 field_0x2a378;
    UnkListener_l53f510 listener;  // 0x2a428
    UnkMoveSlot_l53f510 field_0x2a448;
    UnkKeyList_l53f510 field_0x2a4f8;
    UnkFixedVector_l53f510<CStrId, 12> names;  // 0x2a5a8
    UnkOwnedList owned_a;                      // 0x2a610
    UnkOwnedList owned_b;                      // 0x2a638
    UnkOwnedList owned_c;                      // 0x2a660
    UnkOwnedList owned_d;                      // 0x2a688
    u8 pad_0x2a6b0[0x18];
    UnkVector_l53f510<UnkPolyEntry_l53f510> field_0x2a6c8;

    ~UnkEmmyAI_l53f510();
};
static_assert(__builtin_offsetof(UnkEmmyAI_l53f510, name) == 0x14770, "UnkEmmyAI_l53f510 layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l53f510, label_a) == 0x14be8, "UnkEmmyAI_l53f510 layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l53f510, entries) == 0x27724, "UnkEmmyAI_l53f510 layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l53f510, sound) == 0x29528, "UnkEmmyAI_l53f510 layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l53f510, callbacks) == 0x29f90, "UnkEmmyAI_l53f510 layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l53f510, listener) == 0x2a428, "UnkEmmyAI_l53f510 layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l53f510, names) == 0x2a5a8, "UnkEmmyAI_l53f510 layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l53f510, field_0x2a6c8) == 0x2a6c8, "UnkEmmyAI_l53f510 layout");

// The derived destructors reach this one by its address's name; the alias gives it to the definition below
// (as src/base/res/CRes.cpp does for its destructor).
void fn_710053f510(UnkEmmyAIComponent*) __attribute__((alias("_ZN17UnkEmmyAI_l53f510D2Ev")));

// CLEANUP(steering): offset-form: two vtables that their other users declare as char arrays
UnkEmmyAI_l53f510::~UnkEmmyAI_l53f510() {
    vtable = g_unk_7101a482c8 + 2;
    if (label_b) {
        fn_71002199d8(g_unk_7101d47300, label_b->Item(), 0);
        label_b = nullptr;
        if (UnkSound* playing = sound.Get())
            fn_7100105a80(playing, 0.2f, 0.0f);
    }
    if (label_a) {
        fn_71002199d8(g_unk_7101d47300, label_a->Item(), 0);
        label_a = nullptr;
    }
    field_0x14760 = 0;
    field_0x14768 = 0;
}
