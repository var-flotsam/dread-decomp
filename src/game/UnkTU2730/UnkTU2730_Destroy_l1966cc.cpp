// Unit 2730 (the cutscene manager): the manager's destructor: deletes the visor singleton, stops the running
// scene, puts the changed volumes back, gives its listed item back and destroys the members.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CInputComponent.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2661.h"
#include "game/UnkTU2732.h"
#include "game/UnkTU852.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;

extern char g_unk_7101cb5300[];
extern char* g_unk_7172a0bca8;  // A singleton of 0x30 bytes, created on first use.
extern bool g_unk_7172a0bcb0;   // Set once that singleton is gone.

char* fn_7100ddbcec(char* p0);
void fn_7100ddbd14(void* self);
void* fn_7100ddbf58(void* self);
void fn_7101196ccc(void* self);
void fn_7100141e6c(void* deleter, void* object);

struct UnkRefObj_011a78a8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 ref_count;
};

struct UnkRef_011a78a8 {
    UnkRefObj_011a78a8* ptr;
    ~UnkRef_011a78a8() {
        if (auto* held = ptr; held && --held->ref_count == 0)
            held->vf_0x10();
    }
};

struct UnkRefNode_0x10 {
    UnkRef_011a78a8 ref;
    UnkRefNode_0x10* next;
};

// Pad: the bytes between the tail and the allocator.
template <class Node, u32 Pad>
struct UnkRefList {
    u32 count;
    Node* head;
    Node* tail;
    u8 unk_0x18[Pad];
    base::IAllocator* allocator;

    ~UnkRefList() {
        for (Node* n = head; n;) {
            Node* next = n->next;
            n->ref.~UnkRef_011a78a8();
            allocator->Free(n);
            n = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
};

template <void** Vtable, class Node, u32 Pad>
struct UnkRefListOwner {
    void** vtable;
    UnkRefList<Node, Pad> list;

    ~UnkRefListOwner() { vtable = &Vtable[2]; }
};

using UnkOwnerD = UnkRefListOwner<g_unk_7101a4d918, UnkRefNode_0x10, 0>;

// A counted reference whose count is changed atomically.
struct UnkSceneRef_l1966cc {
    base::RefCounted* scene;

    ~UnkSceneRef_l1966cc() {
        if (base::RefCounted* held = scene) {
            __atomic_fetch_sub(&held->ref_count, 1, __ATOMIC_SEQ_CST);
            if (__atomic_load_n(&held->ref_count, __ATOMIC_SEQ_CST) == 0)
                held->Delete();
        }
    }
};

// One actor whose volume was changed: a counted reference to its weak handle and its earlier volumes.
struct UnkSavedVolume_l1966cc {
    base::RefCounted* ref;
    f32 volumes[12];

    ~UnkSavedVolume_l1966cc() {
        if (base::RefCounted* held = ref)
            if (--held->ref_count == 0)
                held->Delete();
    }
};
static_assert(sizeof(UnkSavedVolume_l1966cc) == 0x38, "layout");

struct UnkListener_l1966cc {
    void* object;
    void (*function)();
};

// An array that frees its storage when destroyed.
template <class T>
struct UnkOwnedArray_l1966cc : CRntVector<T> {
    ~UnkOwnedArray_l1966cc() { this->Free(); }
};

// The full-screen quad the manager owns.
struct UnkOwnedQuad_l1966cc {
    void* quad;

    ~UnkOwnedQuad_l1966cc() {
        void* old = quad;
        quad = nullptr;
        if (old)
            fn_7100141e6c(this, old);
    }
};

struct UnkManagerItem_l1966cc {
    u64 data[0x9a0 / 8];

    ~UnkManagerItem_l1966cc() { fn_710119ad3c(this); }
};

struct UnkCutsceneManager_l1966cc {
    void** vtable;
    UnkOwnedArray_l1966cc<CFilePathStrId> paths;           // 0x8
    UnkOwnedArray_l1966cc<UnkListener_l1966cc> listeners;  // 0x30
    UnkSceneRef_l1966cc current;                           // 0x58
    UnkOwnerD list_a;                                      // 0x60
    u64 pad_0x88;
    UnkOwnerD list_b;  // 0x90
    u8 pad_0xb8[0xe0 - 0xb8];
    UnkOwnedArray_l1966cc<UnkSceneRef_l1966cc> scenes;  // 0xe0
    UnkOwnedQuad_l1966cc white;                         // 0x108
    u32 item_listed;                                    // 0x110
    CRntString name;                                    // 0x118
    UnkManagerItem_l1966cc item;                        // 0x148
    UnkOwnedArray_l1966cc<CStrId> unplayed;             // 0xae8
    u8 pad_0xb10[0xb18 - 0xb10];
    CStrId section;                                        // 0xb18
    UnkOwnedArray_l1966cc<UnkSavedVolume_l1966cc> volumes;  // 0xb20

    ~UnkCutsceneManager_l1966cc() asm("fn_71011966cc");

    void ReleaseScenes() {
        for (u64 i = 0; i < scenes.count; i++)
            scenes.data[i].~UnkSceneRef_l1966cc();
        scenes.count = 0;
    }
};
static_assert(__builtin_offsetof(UnkCutsceneManager_l1966cc, scenes) == 0xe0, "layout");
static_assert(__builtin_offsetof(UnkCutsceneManager_l1966cc, item) == 0x148, "layout");
static_assert(__builtin_offsetof(UnkCutsceneManager_l1966cc, volumes) == 0xb20, "layout");

static inline void* Visor() {
    char* visor = g_unk_7172a0bca8;
    if (!visor) {
        visor = static_cast<char*>(AllocateObject(0x30, 0x3f));
        fn_7100ddbcec(visor);
        g_unk_7172a0bca8 = visor;
    }
    return visor;
}

static inline void DeleteVisor() {
    if (void* visor = g_unk_7172a0bca8) {
        fn_7100ddbd14(visor);
        operator delete(visor);
        g_unk_7172a0bca8 = nullptr;
    }
    g_unk_7172a0bcb0 = true;
}

static inline void* ItemList() {
    void* items = g_unk_7172729910;
    if (!items) {
        items = AllocateObject(0x2208, 0x3f);
        fn_710119aee8(items);
        g_unk_7172729910 = items;
    }
    return items;
}

UnkCutsceneManager_l1966cc::~UnkCutsceneManager_l1966cc() {
    vtable = reinterpret_cast<void**>(g_unk_7101cb5300 + 0x10);
    fn_7100ddbf58(Visor());
    DeleteVisor();
    if (current.scene)
        fn_710106838c(current.scene);
    fn_7101196ccc(this);
    static_cast<UnkCutsceneManager_l1966cc*>(g_unk_7101d47330)->ReleaseScenes();
    if (item_listed) {
        fn_710119ae24(ItemList(), &item, true);
        item_listed = 0;
    }
}
