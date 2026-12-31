// CGameManager's unit: the game manager's constructor. It builds every member in place, sizes its tables, and
// starts the behaviour tree observer.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/BlockPool.h"
#include "base/core/CBaseObject.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game/CGameManager/CTunableGameManager.h"
#include "game/CPhotoModeCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntSmallDictionary;
using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;

extern void* g_unk_7101aa99c0[];  // The game manager's vtable.
extern void* g_unk_7101aa9b00[];  // The mode list's.
extern void* g_unk_7101a978b8[];  // CGameBlackboard's.

// The members' constructors and the functions the constructor's body calls.
struct UnkPlayerInfo;
struct UnkReflRecord_ovb0106;
struct UnkStringListHolder_b49;
template <class K>
struct UnkKeyedArray_b62a1;
struct UnkMovedStrId_b62a1;
struct UnkScreenFade;
struct UnkSlotTable_lde58e4;
struct UnkSlotTable_ld8b888;
struct UnkBTObserver;
struct UnkAmiiboSingleton_laf0d38;
struct UnkUnit36Head_b65a1;
struct UnkEntryMap_lde4b98;
struct UnkEntityMap_lde4b98;
struct UnkPoolList_deb914;
struct UnkPooledMap_lde4b98;

void fn_7100f086c8(UnkPlayerInfo* self);
void fn_7100f08b18(UnkPlayerInfo* self);
void fn_7100ad8550(UnkReflRecord_ovb0106* record);
void CGameManager_ConstructLockedStringList(UnkStringListHolder_b49* self);
void fn_7101046974(CBlackboard* blackboard);
void fn_71000d97fc(UnkKeyedArray_b62a1<UnkMovedStrId_b62a1>* self, u32 capacity);
char* fn_7100c9bf00(char* p0);
void fn_7101053650(UnkScreenFade* self, u32 layer, bool enabled);
void fn_7100de5794(UnkEntryMap_lde4b98* self, u32 capacity, base::IAllocator* allocator, u32 flags);
char* fn_7100f0440c(char* p0);
void fn_7100de58e4(UnkSlotTable_lde58e4* self);
void fn_7100e05cf0(UnkPooledMap_lde4b98* self, u32 buckets, u32 nodes);
char* fn_7100de5d90(char* p0);
void fn_7100de5e48(UnkEntityMap_lde4b98* self, u32 capacity, base::IAllocator* allocator, u32 flags);
void fn_7100de5f98(UnkPoolList_deb914* self, u32 capacity, u32 unused, u32 flags, base::IAllocator* allocator);
void fn_7100d8b794(char* p0);
void fn_7100d8b888(UnkSlotTable_ld8b888* self, u32 id, u32 count);
void fn_7100ca6844(UnkBTObserver* self);
extern UnkAmiiboSingleton_laf0d38* g_unk_717275c378;
void fn_710002a028(UnkAmiiboSingleton_laf0d38* self);
void fn_710002a03c(UnkUnit36Head_b65a1* self, bool flag);

// An empty singly linked list with its own vtable.
struct UnkList_lde4b98 {
    void** vtable;
    u32 count = 0;
    void* head = nullptr;
    void* tail = nullptr;
    base::IAllocator* allocator = GetDefaultAllocator();
    u32 flags = 0x13;

    explicit UnkList_lde4b98(void** vtable) : vtable(vtable) {}
};

struct UnkPlayerInfoMember_lde4b98 {
    u8 storage[0x400];

    UnkPlayerInfo* Get() { return reinterpret_cast<UnkPlayerInfo*>(this); }
    UnkPlayerInfoMember_lde4b98() {
        fn_7100f086c8(Get());
        CBaseObject_ApplyDefaultValues(reinterpret_cast<UnkNode*>(this));
    }
};

struct UnkRecord_lde4b98 {
    alignas(8) u8 storage[0x128];

    UnkRecord_lde4b98() { fn_7100ad8550(reinterpret_cast<UnkReflRecord_ovb0106*>(this)); }
};

struct UnkCurve_lde4b98 {
    f32 start = 0.0f;
    f32 field_0x4 = 0.0f;
    f32 duration = 0.0f;
    f32 delta = 0.0f;
    f32 time = 0.0f;
    CRntString modifiers{""};
    f32 end = 0.0f;
};
static_assert(sizeof(UnkCurve_lde4b98) == 0x50, "UnkCurve_lde4b98 layout");

struct UnkLoadList_lde4b98 {
    alignas(8) u8 storage[0xa8];

    UnkLoadList_lde4b98() { CGameManager_ConstructLockedStringList(reinterpret_cast<UnkStringListHolder_b49*>(this)); }
};

struct UnkBlackboardBase_lde4b98 {
    void** vtable;
    u8 storage[0xe8];

    explicit UnkBlackboardBase_lde4b98(void** derived) {
        fn_7101046974(reinterpret_cast<CBlackboard*>(this));
        vtable = derived;
    }
};

struct UnkGameBlackboard_lde4b98 : UnkBlackboardBase_lde4b98 {
    CRntSmallDictionary<CStrId, void*> sets{2};      // 0xf0
    CRntSmallDictionary<CStrId, void*> tables{0xe};  // 0x118
    u64 field_0x140;

    UnkGameBlackboard_lde4b98() : UnkBlackboardBase_lde4b98(&g_unk_7101a978b8[2]) {}
};
static_assert(sizeof(UnkGameBlackboard_lde4b98) == 0x148, "UnkGameBlackboard_lde4b98 layout");

// The string ids replaced by others, with room for 0x20 from the start.
struct UnkIdMap_lde4b98 : CRntSmallDictionary<CStrId, CStrId> {
    UnkIdMap_lde4b98() : CRntSmallDictionary(5) {
        fn_71000d97fc(reinterpret_cast<UnkKeyedArray_b62a1<UnkMovedStrId_b62a1>*>(this), 0x20);
    }
};

struct UnkMember0x1028_lde4b98 {
    alignas(8) u8 storage[0x18];

    UnkMember0x1028_lde4b98() { fn_7100c9bf00(reinterpret_cast<char*>(this)); }
};

struct UnkFade_lde4b98 {
    alignas(8) u8 storage[0x30];

    UnkFade_lde4b98(s32 layer, bool enabled) { fn_7101053650(reinterpret_cast<UnkScreenFade*>(this), layer, enabled); }
};

struct UnkInput_lde4b98 {
    alignas(8) u8 pad_0x0[0x34];
    bool field_0x34;
    u8 pad_0x35[0x9a0 - 0x35];

    UnkInput_lde4b98(const char* name, u32 buttons) { fn_71009ca9fc(reinterpret_cast<base::input::InputListener*>(this), name, buttons); }
};

struct UnkEntryMap_lde4b98 {
    alignas(8) u8 storage[0x48];

    UnkEntryMap_lde4b98(u32 capacity, base::IAllocator* allocator, u32 flags) {
        fn_7100de5794(this, capacity, allocator, flags);
    }
};

// A function and what it is called with.
struct UnkCallback_lde4b98 {
    void* context;
    void (*fn)();

    UnkCallback_lde4b98(void* context, void (*fn)()) : context(context), fn(fn) {}
};

// CRntVector's layout, started over storage of the given capacity (null and 0: empty).
template <class T>
struct UnkArray_lde4b98 {
    T* data;
    u32 count = 0;
    u32 capacity;
    u32 step;
    bool grow_on_access = true;
    u32 flags;
    base::IAllocator* allocator = GetDefaultAllocator();

    UnkArray_lde4b98(T* storage, u32 capacity, u32 step, u32 flags)
        : data(storage), capacity(capacity), step(step), flags(flags) {}

    CRntVector<T>& Vector() { return *reinterpret_cast<CRntVector<T>*>(this); }
};
static_assert(sizeof(UnkArray_lde4b98<void*>) == sizeof(CRntVector<void*>), "UnkArray_lde4b98 layout");

// The saved load's strings, with room for one from the start.
struct UnkStrings_lde4b98 {
    UnkArray_lde4b98<CRntString> strings;

    UnkStrings_lde4b98(CRntString* storage, u32 capacity) : strings(storage, capacity, 1, 0xf) {
        strings.Vector().Reserve(1);
    }
};

// The callbacks to run at a step, none at first.
struct UnkStepCallbacks_lde4b98 {
    struct Storage {
        UnkCallback_lde4b98* data;
        u32 count;
        u32 capacity;
    };

    Storage storage;
    u32 step;
    bool grow_on_access;
    u32 flags;
    base::IAllocator* allocator;

    UnkStepCallbacks_lde4b98()
        : storage(), step(10), grow_on_access(true), flags(0xf), allocator(GetDefaultAllocator()) {}
};
static_assert(sizeof(UnkStepCallbacks_lde4b98) == 0x28, "UnkStepCallbacks_lde4b98 layout");

struct UnkMember0x1b00_lde4b98 {
    alignas(8) u8 storage[0xa8];

    UnkMember0x1b00_lde4b98() { fn_7100f0440c(reinterpret_cast<char*>(this)); }
};

struct UnkCallbackTable_lde4b98 {
    alignas(8) u8 storage[0x680];

    UnkCallbackTable_lde4b98() { fn_7100de58e4(reinterpret_cast<UnkSlotTable_lde58e4*>(this)); }
};

// A counted reference, empty at first.
struct UnkRef_lde4b98 {
    void* object = nullptr;
};

// A chained hash map: its buckets and the list its nodes are on.
struct UnkHashMap_lde4b98 {
    base::IAllocator* allocator = GetDefaultAllocator();
    u32 flags = 0xe;
    u32 count = 0;
    CRntVector<void*> buckets{0xe};
    void* head = nullptr;
    void* tail = nullptr;

    UnkHashMap_lde4b98() {}
    explicit UnkHashMap_lde4b98(u32 bucket_count) { buckets.Resize(bucket_count); }
};
static_assert(sizeof(UnkHashMap_lde4b98) == 0x48, "UnkHashMap_lde4b98 layout");

// The same with its own pool of nodes.
struct UnkPooledMap_lde4b98 {
    UnkHashMap_lde4b98 map;
    base::BlockPool pool;

    UnkPooledMap_lde4b98(u32 buckets, u32 nodes) { fn_7100e05cf0(this, buckets, nodes); }
};
static_assert(sizeof(UnkPooledMap_lde4b98) == 0x88, "UnkPooledMap_lde4b98 layout");

struct UnkMember0x2328_lde4b98 {
    alignas(8) u8 storage[0x118];

    UnkMember0x2328_lde4b98() { fn_7100de5d90(reinterpret_cast<char*>(this)); }
};

// Three arrays of callbacks and whether they are being run.
struct UnkCallbackLists_lde4b98 {
    CRntVector<void*> field_0x0{0xf};
    CRntVector<void*> field_0x28{0xf};
    CRntVector<void*> field_0x50{0xf};
    bool field_0x78 = false;
};
static_assert(sizeof(UnkCallbackLists_lde4b98) == 0x80, "UnkCallbackLists_lde4b98 layout");

struct UnkEntityMap_lde4b98 {
    alignas(8) u8 storage[0x48];

    UnkEntityMap_lde4b98(u32 capacity, base::IAllocator* allocator, u32 flags) {
        fn_7100de5e48(this, capacity, allocator, flags);
    }
};

struct UnkEntityPoolList_lde4b98 {
    alignas(8) u8 storage[0x70];

    explicit UnkEntityPoolList_lde4b98(u32 capacity) {
        fn_7100de5f98(reinterpret_cast<UnkPoolList_deb914*>(this), capacity, 0, 5, nullptr);
    }
};

struct UnkCharClassTable_lde4b98 {
    alignas(8) u8 storage[0x100];

    UnkCharClassTable_lde4b98() { fn_7100d8b794(reinterpret_cast<char*>(this)); }
};

struct UnkObserver_lde4b98 {
    virtual void vf_0x0();
    virtual void vf_0x8();  // the deleting destructor
};

// The game manager as its constructor builds it.
struct UnkGameManagerInit_lde4b98 {
    void** vtable = &g_unk_7101aa99c0[2];
    UnkList_lde4b98 field_0x8{&g_unk_7101aa9ae0[2]};
    UnkPlayerInfoMember_lde4b98 player_info;       // 0x38
    CRntString field_0x438{""};
    UnkList_lde4b98 modes{&g_unk_7101aa9b00[2]};  // 0x468
    void* field_0x498 = nullptr;
    UnkRecord_lde4b98 field_0x4a0;
    bool field_0x5c8 = false;
    CRntString field_0x5d0{""};
    u64 field_0x600;
    void* field_0x608 = nullptr;
    CFilePathStrId field_0x610;
    bool field_0x618 = false;
    CRntString field_0x620{""};
    UnkCurve_lde4b98 field_0x650;
    f32 field_0x6a0 = 1.0f;
    f32 field_0x6a4 = 1.0f;
    f32 field_0x6a8 = 0.0f;
    f32 field_0x6ac = 0.0f;
    f32 field_0x6b0 = 0.0f;
    f32 field_0x6b4 = 1.0f;
    CRntString field_0x6b8{""};
    CRntString field_0x6e8{""};
    void* field_0x718 = nullptr;
    void* field_0x720 = nullptr;
    void* field_0x728 = nullptr;
    f32 field_0x730 = 0.0f;
    f32 field_0x734 = 0.0f;
    void* field_0x738 = nullptr;
    UnkLoadList_lde4b98 field_0x740;
    UnkRef_lde4b98 field_0x7e8;
    CRntString field_0x7f0{""};
    UnkGameBlackboard_lde4b98 field_0x820;
    UnkGameBlackboard_lde4b98 field_0x968;
    UnkGameBlackboard_lde4b98 field_0xab0;
    UnkGameBlackboard_lde4b98 field_0xbf8;
    UnkGameBlackboard_lde4b98 field_0xd40;
    CRntString field_0xe88{g_empty_rnt_string};
    UnkGameBlackboard_lde4b98 field_0xeb8;
    UnkIdMap_lde4b98 field_0x1000;
    UnkMember0x1028_lde4b98 field_0x1028;
    UnkFade_lde4b98 field_0x1040{-25000, false};
    f32 field_0x1070 = 0.0f;
    f32 field_0x1074 = -1.0f;
    UnkFade_lde4b98 field_0x1078{-20000, true};
    void* field_0x10a8 = nullptr;
    bool field_0x10b0 = true;
    UnkInput_lde4b98 input{"GameManager", 0xb010ff};  // 0x10b8
    bool field_0x1a58 = false;
    bool field_0x1a59 = false;
    UnkEntryMap_lde4b98 field_0x1a60{0x13, nullptr, 0xe};
    bool field_0x1aa8 = false;
    bool field_0x1aa9 = false;
    bool field_0x1aaa = false;
    bool field_0x1aab = false;
    UnkCallback_lde4b98 field_0x1ab0{nullptr, nullptr};  // the saved load's callback
    UnkStrings_lde4b98 field_0x1ac0{nullptr, 0};         // and its strings
    bool field_0x1ae8 = false;
    f32 field_0x1aec = 1.0f;
    bool field_0x1af0 = true;
    UnkObserver_lde4b98* observer = nullptr;  // 0x1af8
    UnkMember0x1b00_lde4b98 field_0x1b00;
    UnkCallbackTable_lde4b98 field_0x1ba8;
    void* field_0x2228 = nullptr;
    CStrId field_0x2230;
    CStrId field_0x2238;
    UnkRef_lde4b98 field_0x2240;
    UnkRef_lde4b98 field_0x2248;
    UnkRef_lde4b98 field_0x2250;
    UnkRef_lde4b98 field_0x2258;
    UnkRef_lde4b98 field_0x2260;
    UnkRef_lde4b98 field_0x2268;
    UnkRef_lde4b98 field_0x2270;
    UnkRef_lde4b98 field_0x2278;
    u32 field_0x2280 = 0;
    u32 field_0x2284 = 0;
    void* field_0x2288 = nullptr;
    UnkPooledMap_lde4b98 field_0x2290{0x20, 0x20};
    f32 field_0x2318 = 0.64f;
    bool field_0x231c = false;
    u64 field_0x2320;
    UnkMember0x2328_lde4b98 field_0x2328;
    bool field_0x2440 = false;
    bool field_0x2441 = false;
    bool field_0x2442 = false;
    f32 field_0x2444 = 0.0f;
    f32 field_0x2448 = 0.0f;
    CRntSmallDictionary<CStrId, void*> field_0x2450{0xe};
    UnkCallbackLists_lde4b98 field_0x2478;
    UnkCallbackLists_lde4b98 field_0x24f8;
    UnkCallbackLists_lde4b98 field_0x2578;
    UnkEntityMap_lde4b98 field_0x25f8{0x300, nullptr, 0xe};
    UnkEntityMap_lde4b98 field_0x2640{0x300, nullptr, 0xe};
    UnkEntityPoolList_lde4b98 field_0x2688{0xc00};
    UnkEntityPoolList_lde4b98 field_0x26f8{0xc00};
    UnkEntityPoolList_lde4b98 field_0x2768{0xc00};
    UnkEntityPoolList_lde4b98 field_0x27d8{0xc00};
    UnkCharClassTable_lde4b98 field_0x2848;
    UnkStepCallbacks_lde4b98 field_0x2948;
    UnkStepCallbacks_lde4b98 field_0x2970;
    UnkRef_lde4b98 field_0x2998;
    UnkRef_lde4b98 field_0x29a0;
    UnkRef_lde4b98 field_0x29a8;
    UnkRef_lde4b98 field_0x29b0;
    UnkRef_lde4b98 field_0x29b8;
    bool field_0x29c0 = false;
    UnkHashMap_lde4b98 field_0x29c8{11};
    UnkRecord_lde4b98 field_0x2a10;

    UnkGameManagerInit_lde4b98();  // fn_7100de4b98

    void SetObserver(UnkObserver_lde4b98* object) {
        UnkObserver_lde4b98* old = observer;
        observer = object;
        if (old)
            old->vf_0x8();
    }
};
static_assert(sizeof(UnkGameManagerInit_lde4b98) == 0x2b38, "UnkGameManagerInit_lde4b98 layout");
static_assert(__builtin_offsetof(UnkGameManagerInit_lde4b98, modes) == 0x468, "layout");
static_assert(__builtin_offsetof(UnkGameManagerInit_lde4b98, field_0x740) == 0x740, "layout");
static_assert(__builtin_offsetof(UnkGameManagerInit_lde4b98, field_0x1000) == 0x1000, "layout");
static_assert(__builtin_offsetof(UnkGameManagerInit_lde4b98, input) == 0x10b8, "layout");
static_assert(__builtin_offsetof(UnkGameManagerInit_lde4b98, observer) == 0x1af8, "layout");
static_assert(__builtin_offsetof(UnkGameManagerInit_lde4b98, field_0x2318) == 0x2318, "layout");
static_assert(__builtin_offsetof(UnkGameManagerInit_lde4b98, field_0x2450) == 0x2450, "layout");
static_assert(__builtin_offsetof(UnkGameManagerInit_lde4b98, field_0x2998) == 0x2998, "layout");

static inline UnkUnit36Head_b65a1* Worker() {
    if (!g_unk_717275c378) {
        auto* worker = static_cast<UnkAmiiboSingleton_laf0d38*>(AllocateObject(0x18, 0x3f));
        fn_710002a028(worker);
        g_unk_717275c378 = worker;
    }
    return reinterpret_cast<UnkUnit36Head_b65a1*>(g_unk_717275c378);
}

UnkGameManagerInit_lde4b98::UnkGameManagerInit_lde4b98() {
    fn_7100d8b888(reinterpret_cast<UnkSlotTable_ld8b888*>(&field_0x2848), 0, 4);
    fn_7100f08b18(player_info.Get());

    void* tree_observer = operator new(0x150);
    fn_7100ca6844(static_cast<UnkBTObserver*>(tree_observer));
    SetObserver(static_cast<UnkObserver_lde4b98*>(tree_observer));
    input.field_0x34 = true;
    fn_710002a03c(Worker(), true);
}

// The constructor under its address, for the code that calls it as a plain function.
void fn_7100de4b98(UnkGameManager* self) __attribute__((alias("_ZN26UnkGameManagerInit_lde4b98C1Ev")));
