// CGameManager's unit: the game manager's destructor. It drops the scenario, the loaded objects and the modes,
// destroys the managers fn_7100deacd0 created (marking each as gone), then every member, last first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/BlockPool.h"
#include "base/UnkCloneHelpers.h"
#include "base/UnkLinkedList.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CBossAIComponent.h"
#include "game/CGameManager/CTunableGameManager.h"
#include "game/CLiquidSimulationComponent.h"
#include "game/CPlaythrough.h"
#include "game/PropertyBag.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkGameManager.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkModelManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2538.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2571.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU2732.h"
#include "game/UnkTU341.h"
#include "game_s2/UnkRefObject.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntSmallDictionary;
using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;

extern void* g_unk_7101aa99c0[];  // The game manager's vtable.
extern void* g_unk_7101aa9b00[];  // The mode list's.

// Set once the manager each belongs to has been destroyed.
extern bool g_unk_71727bed78;
extern bool g_unk_71727bed79;
extern bool g_unk_71727bed7a;
extern bool g_unk_71727bed7b;
extern bool g_unk_71727bed7c;
extern bool g_unk_71727bed7d;
extern bool g_unk_71727bed7e;
extern bool g_unk_71727bed7f;
extern bool g_unk_7172758b28;
extern bool g_unk_71727bed80;
extern bool g_unk_71727bed81;
extern bool g_unk_71727bec20;

// The managers' and members' destructors.
struct UnkScheduler_b0253;
struct UnkRefPtrArray;
struct UnkTunableAIManager_lda82cc;
struct UnkModelManager_l1a8f60;
struct UnkAmiiboSingleton_laf0d38;
struct UnkReflRecord_ovb0106;
struct UnkSlotTable_b0225;
struct UnkListSets_lde7984;
struct UnkRefListMap_de92e8;
struct UnkGameBlackboard_ovb0064;
struct UnkPlayerInfo_lf088c8;
struct UnkReleasedStrId;
template <class V>
struct UnkIdTable;
struct UnkResourceMap_lde60b0;

void fn_7100de70a8(UnkGameManager* self);
void fn_71011a514c(UnkScheduler_b0253* self);
void fn_7101061fb0(char* self);
void fn_7100da2060(UnkRefPtrArray* self);
char* fn_71011a68f8(char* p0);
void fn_7100da82cc(UnkTunableAIManager_lda82cc* self);
void fn_7100ddb6e0(UnkDoorRegistry_b61* self);
char* fn_7100ec6660(char* p0);
void fn_7100ec6608(u8* self);
void fn_71011a8f60(UnkModelManager_l1a8f60* self);
char* fn_710119c1d0(char* p0);
extern UnkAmiiboSingleton_laf0d38* g_unk_717275c378;
void fn_710002a028(UnkAmiiboSingleton_laf0d38* self);
char* fn_710002a050(char* p0);
void fn_7101193304();
void fn_71002f69f0();
char* fn_7100ae11ac(char* p0);
void fn_7100ad8864(UnkReflRecord_ovb0106* self);
void fn_7100de7894(void* map);
void fn_7100d8b7e4(UnkSlotTable_b0225* self);
void fn_7100242ff8(void* map);
void fn_7100de7984(UnkListSets_lde7984* self);
void fn_7100de92e8(UnkRefListMap_de92e8* self);
void fn_7100de7c70(char* self_);
void fn_7100de7d88(void* self);
char* fn_7100f04430(char* p0);
void fn_7100de89d4(UnkResourceMap_lde60b0* self);
char* fn_7101053820(char* p0);
void fn_7100c9bf10(void* self);
void fn_71000d99d0(UnkIdTable<UnkReleasedStrId>* self);
void fn_7100aebde8(UnkGameBlackboard_ovb0064* self);
void fn_7100f088c8(UnkPlayerInfo_lf088c8* self);

// The entity lists' nodes come from a pool of their own (as UnkTU2553_Registry_ovb0206.cpp declares them).
struct UnkPoolListTag_deb914;
template <>
struct base::UnkPoolListTraits<UnkPoolListTag_deb914> {
    static char* vtable() { return g_unk_7101a20a30; }
    static char* base_vtable() { return g_unk_7101a20a50; }
};
using UnkPoolList_deb914 = base::UnkPoolList<UnkPoolListTag_deb914, 0x8, 0x10>;

// An object deleted through its slot 0x8.
struct UnkDeletable_lde60b0 {
    virtual void vf_0x0();
    virtual void vf_0x8();  // the deleting destructor
};

// One let go of through its slot 0x10.
struct UnkReleasable_lde60b0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
};

// The minimap manager is deleted through its slot 0x38.
struct UnkMinimap_lde60b0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
};

struct UnkObserverOwner_lde60b0 {
    UnkDeletable_lde60b0* object;

    void Reset() {
        UnkDeletable_lde60b0* old = object;
        object = nullptr;
        if (old)
            old->vf_0x8();
    }
    ~UnkObserverOwner_lde60b0() { Reset(); }
};

struct UnkMinimapOwner_lde60b0 {
    UnkMinimap_lde60b0* object;

    ~UnkMinimapOwner_lde60b0() {
        UnkMinimap_lde60b0* old = object;
        object = nullptr;
        if (old)
            old->vf_0x38();
    }
};

// A counted reference.
struct UnkRef_lde60b0 {
    UnkRefObject* object;

    ~UnkRef_lde60b0() {
        UnkRefObject* target = object;
        if (target && --target->ref_count == 0)
            target->vf_0x10();
    }
};

// A list of string ids.
struct UnkIdNode_lde60b0 {
    CStrId id;
    UnkIdNode_lde60b0* next;
};
struct UnkIdList_lde60b0 {
    void** vtable;
    base::UnkLinkedList<UnkIdNode_lde60b0> list;

    ~UnkIdList_lde60b0() {
        vtable = &g_unk_7101aa9ae0[2];
        list.ClearDestroying();
    }
};

// The list of the game's modes.
struct UnkModeNode_lde60b0 {
    UnkDeletable_lde60b0* mode;
    UnkModeNode_lde60b0* next;
};
struct UnkModeList_lde60b0 {
    void** vtable;
    base::UnkLinkedList<UnkModeNode_lde60b0> list;

    ~UnkModeList_lde60b0() {
        vtable = &g_unk_7101aa9b00[2];
        list.Clear();
    }
};

struct UnkPlayerInfoMember_lde60b0 {
    alignas(8) u8 storage[0x400];

    ~UnkPlayerInfoMember_lde60b0() { fn_7100f088c8(reinterpret_cast<UnkPlayerInfo_lf088c8*>(this)); }
};

struct UnkRecord_lde60b0 {
    alignas(8) u8 storage[0x128];

    ~UnkRecord_lde60b0() { fn_7100ad8864(reinterpret_cast<UnkReflRecord_ovb0106*>(this)); }
};

struct UnkCurve_lde60b0 {
    f32 values[6];
    CRntString modifiers;
    f32 end;
};
static_assert(sizeof(UnkCurve_lde60b0) == 0x50, "UnkCurve_lde60b0 layout");

struct UnkLoadList_lde60b0 {
    alignas(8) u8 storage[0xa8];

    ~UnkLoadList_lde60b0() { fn_7100de8ac4(reinterpret_cast<UnkProfileOpResult*>(this)); }
};

struct UnkGameBlackboard_lde60b0 {
    alignas(8) u8 storage[0x148];

    ~UnkGameBlackboard_lde60b0() { fn_7100aebde8(reinterpret_cast<UnkGameBlackboard_ovb0064*>(this)); }
};

// A named blackboard, and the four the scenarios keep.
struct UnkNamedBlackboard_lde60b0 {
    CRntString name;
    UnkGameBlackboard_lde60b0 blackboard;
};
struct UnkScenarioBlackboards_lde60b0 {
    UnkGameBlackboard_lde60b0 field_0x0;
    UnkGameBlackboard_lde60b0 field_0x148;
    UnkGameBlackboard_lde60b0 field_0x290;
    UnkGameBlackboard_lde60b0 field_0x3d8;
};

// The string ids replaced by others.
struct UnkIdMap_lde60b0 {
    CStrId* values;
    CStrId* keys;
    u32 count;
    u32 capacity;
    u64 field_0x18;
    base::IAllocator* allocator;

    ~UnkIdMap_lde60b0() {
        fn_71000d99d0(reinterpret_cast<UnkIdTable<UnkReleasedStrId>*>(this));
        if (keys)
            allocator->Free(keys);
        if (values)
            allocator->Free(values);
    }
};

struct UnkMember0x1028_lde60b0 {
    alignas(8) u8 storage[0x18];

    ~UnkMember0x1028_lde60b0() { fn_7100c9bf10(this); }
};

struct UnkFade_lde60b0 {
    alignas(8) u8 storage[0x30];

    ~UnkFade_lde60b0() { fn_7101053820(reinterpret_cast<char*>(this)); }
};

struct UnkInput_lde60b0 {
    alignas(8) u8 storage[0x9a0];

    ~UnkInput_lde60b0() { fn_710119ad3c(this); }
};

// Objects by string id: a chained hash map whose nodes are also on one list.
struct UnkResourceNode_lde60b0 {
    CStrId id;
    UnkReleasable_lde60b0* object;
    UnkResourceNode_lde60b0* next;
};
struct UnkResourceMap_lde60b0 {
    base::IAllocator* allocator;
    u32 flags;
    u32 count;
    CRntVector<UnkResourceNode_lde60b0*> buckets;
    UnkResourceNode_lde60b0* tail;
    UnkResourceNode_lde60b0* first;

    ~UnkResourceMap_lde60b0() { fn_7100de89d4(this); }

    // Destroys and frees `node` and those after it.
    static void FreeNodes(base::IAllocator* const& allocator, UnkResourceNode_lde60b0* node) {
        while (node) {
            UnkResourceNode_lde60b0* next = node->next;
            node->~UnkResourceNode_lde60b0();
            allocator->Free(node);
            node = next;
        }
    }

    void ReleaseObjects() {
        for (UnkResourceNode_lde60b0* node = first; node; node = node->next) {
            if (node->object) {
                node->object->vf_0x10();
                node->object = nullptr;
            }
        }
    }
    void Clear() {
        if (!count)
            return;
        FreeNodes(allocator, first);
        __builtin_memset(buckets.data, 0, static_cast<u64>(buckets.capacity) * sizeof(buckets.data[0]));
        count = 0;
        tail = nullptr;
        first = nullptr;
    }
};
static_assert(sizeof(UnkResourceMap_lde60b0) == 0x48, "UnkResourceMap_lde60b0 layout");

// An array that frees its storage.
template <class T>
struct UnkOwnedVector_lde60b0 : CRntVector<T> {
    ~UnkOwnedVector_lde60b0() { this->Free(); }
};

struct UnkMember0x1b00_lde60b0 {
    alignas(8) u8 storage[0xa8];

    ~UnkMember0x1b00_lde60b0() { fn_7100f04430(reinterpret_cast<char*>(this)); }
};

struct UnkCallbackTable_lde60b0 {
    alignas(8) u8 storage[0x680];

    ~UnkCallbackTable_lde60b0() { fn_7100de7d88(this); }
};

struct UnkPooledMap_lde60b0 {
    alignas(8) u8 storage[0x88];

    ~UnkPooledMap_lde60b0() { fn_7100de7c70(reinterpret_cast<char*>(this)); }
};

struct UnkRequestMember_lde60b0 {
    alignas(8) u8 storage[0x100];

    ~UnkRequestMember_lde60b0() { fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(this)); }
};
struct UnkMember0x2328_lde60b0 {
    u64 field_0x0;
    CStrId id;
    u32 field_0x10;
    UnkRequestMember_lde60b0 request;  // 0x18
};
static_assert(sizeof(UnkMember0x2328_lde60b0) == 0x118, "UnkMember0x2328_lde60b0 layout");

// Lists of counted objects by string id.
struct UnkObjectLists_lde60b0 {
    void* values;
    void* keys;
    u32 count;
    u32 capacity;
    u64 field_0x18;
    base::IAllocator* allocator;

    ~UnkObjectLists_lde60b0() {
        fn_7100de92e8(reinterpret_cast<UnkRefListMap_de92e8*>(this));
        if (keys)
            allocator->Free(keys);
        if (values)
            allocator->Free(values);
    }
};

struct UnkCallbackLists_lde60b0 {
    alignas(8) u8 storage[0x180];

    ~UnkCallbackLists_lde60b0() { fn_7100de7984(reinterpret_cast<UnkListSets_lde7984*>(this)); }
};

struct UnkEntityMap_lde60b0 {
    alignas(8) u8 storage[0x48];

    ~UnkEntityMap_lde60b0() { fn_7100242ff8(this); }
};

struct UnkCharClassTable_lde60b0 {
    alignas(8) u8 storage[0x100];

    ~UnkCharClassTable_lde60b0() { fn_7100d8b7e4(reinterpret_cast<UnkSlotTable_b0225*>(this)); }
};

struct UnkMember0x29c8_lde60b0 {
    alignas(8) u8 storage[0x48];

    ~UnkMember0x29c8_lde60b0() { fn_7100de7894(this); }
};

struct UnkGameManagerDtor_lde60b0 {
    void** vtable;
    UnkIdList_lde60b0 field_0x8;
    UnkPlayerInfoMember_lde60b0 player_info;  // 0x38
    CRntString field_0x438;
    UnkModeList_lde60b0 modes;  // 0x468
    void* field_0x498;
    UnkRecord_lde60b0 field_0x4a0;
    u64 field_0x5c8;
    CRntString field_0x5d0;
    u64 field_0x600;
    UnkReleasable_lde60b0* scenario;  // 0x608
    CFilePathStrId field_0x610;
    u64 field_0x618;
    CRntString field_0x620;
    UnkCurve_lde60b0 field_0x650;
    u8 pad_0x6a0[0x18];
    CRntString field_0x6b8;
    CRntString field_0x6e8;
    PropertyBag* properties;  // 0x718
    u8 pad_0x720[0x20];
    UnkLoadList_lde60b0 field_0x740;
    UnkRef_lde60b0 field_0x7e8;
    UnkNamedBlackboard_lde60b0 field_0x7f0;
    UnkScenarioBlackboards_lde60b0 field_0x968;
    CRntString field_0xe88;
    UnkGameBlackboard_lde60b0 field_0xeb8;
    UnkIdMap_lde60b0 field_0x1000;
    UnkMember0x1028_lde60b0 field_0x1028;
    UnkFade_lde60b0 field_0x1040;
    u64 field_0x1070;
    UnkFade_lde60b0 field_0x1078;
    char* field_0x10a8;
    u64 field_0x10b0;
    UnkInput_lde60b0 field_0x10b8;
    u64 field_0x1a58;
    UnkResourceMap_lde60b0 resources;  // 0x1a60
    u8 pad_0x1aa8[0x18];
    UnkOwnedVector_lde60b0<CRntString> field_0x1ac0;
    u8 pad_0x1ae8[0x10];
    UnkObserverOwner_lde60b0 observer;  // 0x1af8
    UnkMember0x1b00_lde60b0 field_0x1b00;
    UnkCallbackTable_lde60b0 field_0x1ba8;
    UnkMinimapOwner_lde60b0 minimap;  // 0x2228
    CStrId field_0x2230;
    CStrId field_0x2238;
    UnkRef_lde60b0 field_0x2240;
    UnkRef_lde60b0 field_0x2248;
    UnkRef_lde60b0 field_0x2250;
    UnkRef_lde60b0 field_0x2258;
    UnkRef_lde60b0 field_0x2260;
    UnkRef_lde60b0 field_0x2268;
    UnkRef_lde60b0 field_0x2270;
    UnkRef_lde60b0 field_0x2278;
    u8 pad_0x2280[0x10];
    UnkPooledMap_lde60b0 field_0x2290;
    u8 pad_0x2318[0x10];
    UnkMember0x2328_lde60b0 field_0x2328;
    u8 pad_0x2440[0x10];
    UnkObjectLists_lde60b0 field_0x2450;
    UnkCallbackLists_lde60b0 field_0x2478;
    UnkEntityMap_lde60b0 field_0x25f8;
    UnkEntityMap_lde60b0 field_0x2640;
    UnkPoolList_deb914 field_0x2688;
    UnkPoolList_deb914 field_0x26f8;
    UnkPoolList_deb914 field_0x2768;
    UnkPoolList_deb914 field_0x27d8;
    UnkCharClassTable_lde60b0 field_0x2848;
    UnkOwnedVector_lde60b0<void*> field_0x2948;
    UnkOwnedVector_lde60b0<void*> field_0x2970;
    UnkRef_lde60b0 field_0x2998;
    UnkRef_lde60b0 field_0x29a0;
    UnkRef_lde60b0 field_0x29a8;
    UnkRef_lde60b0 field_0x29b0;
    UnkRef_lde60b0 field_0x29b8;
    u64 field_0x29c0;
    UnkMember0x29c8_lde60b0 field_0x29c8;
    UnkRecord_lde60b0 field_0x2a10;

    ~UnkGameManagerDtor_lde60b0();  // fn_7100de60b0
};
static_assert(sizeof(UnkGameManagerDtor_lde60b0) == 0x2b38, "UnkGameManagerDtor_lde60b0 layout");
static_assert(__builtin_offsetof(UnkGameManagerDtor_lde60b0, modes) == 0x468, "layout");
static_assert(__builtin_offsetof(UnkGameManagerDtor_lde60b0, field_0x7f0) == 0x7f0, "layout");
static_assert(__builtin_offsetof(UnkGameManagerDtor_lde60b0, field_0x1000) == 0x1000, "layout");
static_assert(__builtin_offsetof(UnkGameManagerDtor_lde60b0, observer) == 0x1af8, "layout");
static_assert(__builtin_offsetof(UnkGameManagerDtor_lde60b0, field_0x2450) == 0x2450, "layout");
static_assert(__builtin_offsetof(UnkGameManagerDtor_lde60b0, field_0x2998) == 0x2998, "layout");

// The manager, created on first use.
template <class T, class R, class C>
static inline T* Singleton(T*& instance, u64 size, R (*ctor)(C*)) {
    if (!instance) {
        void* object = AllocateObject(size, 0x3f);
        ctor(static_cast<C*>(object));
        instance = static_cast<T*>(object);
    }
    return instance;
}

// Destroys an object by its destructor function and frees it.
template <class T, class R, class C>
static inline void Destroy(T*& instance, R (*dtor)(C*)) {
    if (T* object = instance) {
        dtor(reinterpret_cast<C*>(object));
        operator delete(object);
        instance = nullptr;
    }
}

// Deletes an object through its vtable.
template <class T>
static inline void Delete(T*& instance) {
    if (instance) {
        reinterpret_cast<UnkDeletable_lde60b0*>(instance)->vf_0x8();
        instance = nullptr;
    }
}

UnkGameManagerDtor_lde60b0::~UnkGameManagerDtor_lde60b0() {
    auto* manager = reinterpret_cast<UnkGameManager*>(this);
    vtable = &g_unk_7101aa99c0[2];
    observer.Reset();
    Destroy(properties, fn_710050e8e4);
    fn_7101196bf4(static_cast<UnkOwner_b0188*>(g_unk_7101d47330), false);
    if (scenario) {
        scenario->vf_0x10();
        scenario = nullptr;
    }
    fn_7100de6ee8(manager);
    fn_7100de70a8(manager);

    resources.ReleaseObjects();
    resources.Clear();
    for (UnkModeNode_lde60b0* node = modes.list.head; node; node = node->next) {
        if (node->mode) {
            node->mode->vf_0x8();
            node->mode = nullptr;
        }
    }
    modes.list.Clear();

    Destroy(g_unk_71727bc260, fn_71011a514c);
    g_unk_71727bed78 = true;
    Destroy(field_0x10a8, fn_7101061fb0);
    field_0x2948.Clear();
    field_0x2970.Clear();
    Destroy(g_unk_71727344a8, fn_7100da2060);
    g_unk_71727bed79 = true;
    Destroy(g_unk_71726b2398, fn_71011a68f8);
    g_unk_71727bed7a = true;
    Delete(g_unk_71726af0a8);
    g_unk_71727bed7b = true;
    Destroy(g_unk_71726af468, fn_7100da82cc);
    g_unk_71727bed7c = true;
    Destroy(g_unk_71726bee10, fn_7100ddb6e0);
    g_unk_71727bed7d = true;
    fn_7100ec6660(reinterpret_cast<char*>(Singleton(g_unk_71726bc558, 0x10, fn_7100ec65fc)));
    Destroy(g_unk_71726bc558, fn_7100ec6608);
    g_unk_71727bed7e = true;
    Destroy(g_unk_71726b0cd8, fn_71011a8f60);
    g_unk_71727bed7f = true;
    Destroy(g_unk_7101d47358, fn_710119c1d0);
    g_unk_7172758b28 = true;
    Delete(g_unk_7101d47330);
    g_unk_71727bed80 = true;
    fn_710002a050(reinterpret_cast<char*>(Singleton(g_unk_717275c378, 0x18, fn_710002a028)));
    if (g_unk_717275c378) {
        operator delete(g_unk_717275c378);
        g_unk_717275c378 = nullptr;
    }
    g_unk_71727bed81 = true;
    fn_7101193304();
    fn_71002f69f0();
    fn_7100ae11ac(static_cast<char*>(g_unk_71726ad550));
    Delete(g_unk_71726ad550);
    g_unk_71727bec20 = true;
}

// The destructor under its address, for the code that calls it as a plain function.
void fn_7100de60b0(UnkGameManager* self) __attribute__((alias("_ZN26UnkGameManagerDtor_lde60b0D2Ev")));
