// Unit 2702 (hint CAIComponent): the AI component's constructor: the component base, the vtable, then every
// member in order (lists, bounds, the blackboard at +0x1260, callback sets, pools and the navigation path).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkParentPoolList.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityGhostAura.h"
#include "game/CComponent.h"
#include "game/UnkNavMeshHit.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU341.h"
#include "game/UnkTU39.h"
#include "game/navmesh/SNavMeshPath.h"
#include "types.h"

using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;

struct CBlackboard;
void fn_7101046974(CBlackboard* blackboard);

extern void* g_unk_7101cb1dd0[];  // the AI component's vtable
void fn_71010f8804(UnkParentPoolList* self, u32 n, u32 unused, u32 flags, base::IAllocator* allocator);
void fn_71010f8930(void* self, u32 n, u32 a, u32 flags, base::IAllocator* allocator);
void fn_71010f8a48(void* self, u32 n, base::IAllocator* allocator, u32 flags);
void fn_7101115fb8(void* self);
void fn_7101115f48(void* self);

// The component's base part: its constructor (fn_71010c4148), then the vtable.
struct UnkComponentPart_l0f813c {
    void** vtable;
    u8 pad_0x8[0x30];

    explicit UnkComponentPart_l0f813c(void** table) {
        fn_71010c4148(reinterpret_cast<UnkStateObject*>(this));
        vtable = table;
    }
};

// A list with the bounds of what it holds (empty: the minimum above the maximum).
struct UnkBoundsList_l0f813c {
    CRntVector<void*> items{7};
    u32 field_0x28 = 0;
    bool field_0x2c = false;
    bool field_0x2d = true;
    f32 min_x = __FLT_MAX__;
    f32 min_y = __FLT_MAX__;
    f32 max_x = -__FLT_MAX__;
    f32 max_y = -__FLT_MAX__;
    u32 field_0x40 = 0;
};
static_assert(sizeof(UnkBoundsList_l0f813c) == 0x48, "");

// A point at the origin.
struct UnkPoint_l0f813c {
    f32 x = 0.0f;
    f32 y = 0.0f;
};

// A position at the origin.
struct UnkPosition_l0f813c {
    f32 x;
    f32 y;
    f32 z;

    UnkPosition_l0f813c() : x(0.0f), y(0.0f), z(0.0f) {}
};

// A flag and the position it goes with.
struct UnkFlaggedPosition_l0f813c {
    bool field_0x0 = false;
    u8 pad_0x1[0x23];
    UnkPosition_l0f813c position;  // 0x24
};
static_assert(sizeof(UnkFlaggedPosition_l0f813c) == 0x30, "");

// A callback set: its base keeps one list, the class a second.
struct UnkCallbackSetBase_l0f813c {  // vtable g_unk_7101a20998
    virtual void vf_0x0();
    CRntVector<void*> items{0xf};  // 0x8
    u32 field_0x30 = 0;
};

struct UnkCallbackSet_l0f813c : UnkCallbackSetBase_l0f813c {  // vtable g_unk_7101a20950
    void vf_0x0() override;
    u64 field_0x38 = 0;
    CRntVector<void*> pending{0xf};  // 0x40
    u32 field_0x68 = 0;
};
static_assert(sizeof(UnkCallbackSet_l0f813c) == 0x70, "");

// A method bound to an object.
struct UnkBoundCall_l0f813c {
    void* object;
    void (*method)(void* self);
};

// Three lists and a flag.
struct UnkListGroup_l0f813c {
    CRntVector<void*> a{0xf};
    CRntVector<void*> b{0xf};
    CRntVector<void*> c{0xf};
    bool field_0x78 = false;
};
static_assert(sizeof(UnkListGroup_l0f813c) == 0x80, "");

// A pool of 10 nodes (fn_71010f8804), and one of 150 (fn_71010f8930).
struct UnkSmallPool_l0f813c {
    alignas(UnkParentPoolList) u8 data[sizeof(UnkParentPoolList)];

    UnkSmallPool_l0f813c() { fn_71010f8804(reinterpret_cast<UnkParentPoolList*>(this), 10, 0, 4, nullptr); }
};
struct UnkLargePool_l0f813c {
    u8 data[0x70];

    UnkLargePool_l0f813c() { fn_71010f8930(this, 0x96, 0, 4, nullptr); }
};

struct UnkBlackboardPart_l0f813c {
    alignas(8) u8 data[0xf0];

    UnkBlackboardPart_l0f813c() { fn_7101046974(reinterpret_cast<CBlackboard*>(this)); }
};

struct UnkPathPart_l0f813c {
    alignas(8) u8 data[0x14450 - 0x19c8];

    UnkPathPart_l0f813c() { fn_71002acfe4(this); }
};

struct UnkMapPart_l0f813c {
    alignas(8) u8 data[0x50];

    UnkMapPart_l0f813c() { fn_71010f8a48(this, 4, nullptr, 0xe); }
};

struct UnkHoldsPart_l0f813c {
    alignas(8) u8 data[0xb0];

    UnkHoldsPart_l0f813c() { fn_710002f4e4(this); }
};

// A place on the navigation mesh and the position it stands for.
struct UnkNavPlace_l0f813c {
    UnkNavMeshHit hit;
    CVector2D position{0.0f, 0.0f};
};

// An entry of the named table (0x1c bytes).
struct UnkNamedEntry_l0f813c {
    u8 pad_0x0[0x1c];
};

// A named table of 20 entries.
struct UnkNamedTableBase_l0f813c {
    void** vtable = g_unk_7101a22878 + 2;
    CRntString name;                // 0x8
    u64 capacity = 20;              // 0x38
    UnkNamedEntry_l0f813c* items;   // 0x40

    explicit UnkNamedTableBase_l0f813c(const char* text) : name(text) {
        // The entries, with their count in front of them.
        u64* block = static_cast<u64*>(AllocateArray(sizeof(u64) + 20 * sizeof(UnkNamedEntry_l0f813c), 5));
        *block = 20;
        items = reinterpret_cast<UnkNamedEntry_l0f813c*>(block + 1);
    }
};
struct UnkNamedTable_l0f813c : UnkNamedTableBase_l0f813c {
    void* target;  // 0x48

    explicit UnkNamedTable_l0f813c(const char* text) : UnkNamedTableBase_l0f813c(text) {
        vtable = g_unk_7101a22858 + 2;
        target = nullptr;
    }
};
static_assert(sizeof(UnkNamedTable_l0f813c) == 0x50, "");

// A slot in a callback set, with the object and callback it runs.
struct UnkLink_l0f813c {
    void* set;
    UnkBoundCall_l0f813c call;

    UnkLink_l0f813c(void* object, void (*method)(void*)) : set(nullptr), call{object, method} {}
};

struct UnkListener_l0f813c {
    void** vtable = g_unk_7101a22d48 + 2;
    u64 field_0x8 = 0;
    u64 field_0x10 = 0;
    void* link = nullptr;
};

struct UnkAIComponent_l0f813c : UnkComponentPart_l0f813c {
    u8 pad_0x38[5];
    bool field_0x3d = false;
    u8 pad_0x3e;
    bool field_0x3f = false;
    bool field_0x40 = false;
    bool field_0x41 = false;
    bool field_0x42 = false;
    bool field_0x43 = false;
    bool field_0x44 = false;
    bool field_0x45 = false;
    bool field_0x46 = false;
    bool field_0x47 = false;
    bool field_0x48 = false;
    u8 pad_0x49[3];
    s32 field_0x4c = -1;
    u64 field_0x50 = 0;
    u64 field_0x58 = 0;
    bool field_0x60 = false;
    bool field_0x61 = false;
    bool field_0x62 = false;
    u8 pad_0x63[5];
    UnkBoundsList_l0f813c bounds_0x68;
    CRntVector<void*> field_0xb0{0xf};
    CRntVector<void*> field_0xd8{0xf};
    u32 field_0x100 = 0;
    u8 pad_0x104[0x1108 - 0x104];
    u64 field_0x1108 = 0;
    u64 field_0x1110 = 0;
    bool field_0x1118 = true;
    u8 pad_0x1119[3];
    CVector2D field_0x111c{0.0f, 0.0f};
    CVector2D field_0x1124{-1.0f, -1.0f};
    CVector2D field_0x112c{-1.0f, -1.0f};
    CVector2D field_0x1134{-1.0f, -1.0f};
    f32 field_0x113c = -1.0f;
    f32 field_0x1140 = 0.0f;
    u8 pad_0x1144[4];
    u64 field_0x1148 = 0;
    bool field_0x1150 = false;
    u8 pad_0x1151[3];
    u32 field_0x1154 = 0;
    bool field_0x1158 = false;
    u8 pad_0x1159[3];
    f32 field_0x115c = 0.0f;
    f32 field_0x1160 = 1.0f;
    u8 pad_0x1164[4];
    UnkSmallPool_l0f813c pool_0x1168;
    UnkFlaggedPosition_l0f813c field_0x11e0;
    UnkPosition_l0f813c field_0x1210;
    bool field_0x121c = false;
    bool field_0x121d = true;
    bool field_0x121e = false;
    bool field_0x121f = false;
    bool field_0x1220 = false;
    bool field_0x1221 = false;
    u8 pad_0x1222[2];
    u32 field_0x1224 = 0;
    u8 pad_0x1228[0x20];
    bool field_0x1248 = false;
    u8 pad_0x1249[3];
    u32 field_0x124c = 0;
    u32 field_0x1250 = 0;
    u32 field_0x1254 = 0;
    u32 field_0x1258 = 0;
    u32 field_0x125c = 0;
    UnkBlackboardPart_l0f813c blackboard;  // 0x1260
    UnkCallbackSet_l0f813c callbacks_0x1350;
    u64 field_0x13c0 = 0;
    CVector2D field_0x13c8{-1.0f, -1.0f};
    bool field_0x13d0 = false;
    bool field_0x13d1 = false;
    bool field_0x13d2 = false;
    u8 pad_0x13d3;
    CVector2D field_0x13d4{-1.0f, -1.0f};
    f32 field_0x13dc = -1.0f;
    u32 id_group_count = 0;  // 0x13e0
    u8 pad_0x13e4[0x14b0 - 0x13e4];
    u32 id_count = 0;  // 0x14b0
    u8 pad_0x14b4[0x14f4 - 0x14b4];
    u32 field_0x14f4[10] = {};
    u8 pad_0x151c[4];
    alignas(8) UnkLargePool_l0f813c pool_0x1520;
    void* field_0x1590[8] = {};
    bool field_0x15d0 = false;
    bool field_0x15d1 = false;
    u8 pad_0x15d2[2];
    u32 field_0x15d4 = 5;
    bool field_0x15d8 = false;
    u8 pad_0x15d9[3];
    u32 field_0x15dc[5] = {};
    UnkBoundCall_l0f813c on_update{this, fn_7101115fb8};  // 0x15f0
    UnkNavMeshHit hit_0x1600;
    u8 pad_0x160c[4];
    void* tunable = nullptr;  // 0x1610
    u32 field_0x1618 = 0;
    u8 pad_0x161c[0x16e4 - 0x161c];
    bool field_0x16e4 = false;
    bool field_0x16e5 = false;
    UnkBoundsList_l0f813c bounds_0x16e8;
    UnkBoundsList_l0f813c bounds_0x1730;
    u32 field_0x1778 = 0;
    u8 pad_0x177c[4];
    CStrId name{g_empty_text, true};  // 0x1780
    u32 field_0x1788 = 0;
    bool field_0x178c = false;
    bool field_0x178d = false;
    u32 field_0x1790 = 0;
    bool field_0x1794 = false;
    u8 pad_0x1795[3];
    f32 field_0x1798 = -1.0f;
    bool field_0x179c = false;
    bool field_0x179d = false;
    u8 pad_0x179e[2];
    bool field_0x17a0 = false;
    bool field_0x17a1 = false;
    UnkNamedTable_l0f813c table_0x17a8{"IA"};
    UnkLink_l0f813c deferred_a{this, fn_7101115f48};  // 0x17f8
    UnkLink_l0f813c deferred_b{this, fn_7101115f48};  // 0x1810
    UnkListGroup_l0f813c lists_0x1828;
    UnkListGroup_l0f813c lists_0x18a8;
    UnkListGroup_l0f813c lists_0x1928;
    u64 field_0x19a8 = 0;
    u64 field_0x19b0 = 0;
    u64 field_0x19b8 = 0;
    bool field_0x19c0 = false;
    u8 pad_0x19c1[7];
    UnkPathPart_l0f813c path;  // 0x19c8
    UnkNavPlace_l0f813c place_0x14450;
    UnkNavPlace_l0f813c place_0x14464;
    UnkNavPlace_l0f813c place_0x14478;
    CVector2D field_0x1448c{0.0f, 0.0f};
    bool field_0x14494 = false;
    u8 pad_0x14495[3];
    UnkListener_l0f813c listener;  // 0x14498
    UnkMapPart_l0f813c map;        // 0x144b8
    UnkPoint_l0f813c field_0x14508;
    bool field_0x14510 = false;
    u8 pad_0x14511[3];
    u32 field_0x14514 = 0;
    u8 pad_0x14518[4];
    f32 field_0x1451c = -1.0f;
    CRntVector<void*> field_0x14520{0xf};
    CRntVector<void*> field_0x14548{0xf};
    u64 field_0x14570 = 0;
    UnkHoldsPart_l0f813c holds;  // 0x14578
    CVector3D field_0x14628{0.0f, 0.0f, 0.0f};
    CVector3D death_position{0.0f, 0.0f, 0.0f};   // 0x14634: these are what the death handler fills
    CVector3D death_offset{0.0f, 0.0f, 0.0f};     // 0x14640
    CVector3D death_direction{0.0f, 0.0f, 0.0f};  // 0x1464c
    f32 field_0x14658 = 0.0f;
    f32 field_0x1465c = 0.0f;
    f32 field_0x14660 = 0.0f;
    f32 field_0x14664 = 0.0f;
    f32 field_0x14668 = 0.0f;
    u8 pad_0x1466c[0x10];
    u32 field_0x1467c = 0;
    u32 field_0x14680 = 0;
    u32 field_0x14684 = 0;
    u8 pad_0x14688;
    bool field_0x14689 = false;
    u8 pad_0x1468a[0x1469c - 0x1468a];
    u32 field_0x1469c = 0;
    u32 field_0x146a0 = 0;
    u32 field_0x146a4 = 0;
    u32 field_0x146a8 = 0;

    UnkAIComponent_l0f813c();  // fn_71010f813c
};
static_assert(__builtin_offsetof(UnkAIComponent_l0f813c, field_0x1210) == 0x1210, "");
static_assert(__builtin_offsetof(UnkAIComponent_l0f813c, callbacks_0x1350) == 0x1350, "");
static_assert(__builtin_offsetof(UnkAIComponent_l0f813c, table_0x17a8) == 0x17a8, "");
static_assert(__builtin_offsetof(UnkAIComponent_l0f813c, place_0x14450) == 0x14450, "");
static_assert(__builtin_offsetof(UnkAIComponent_l0f813c, holds) == 0x14578, "");
static_assert(__builtin_offsetof(UnkAIComponent_l0f813c, field_0x1469c) == 0x1469c, "");

UnkAIComponent_l0f813c::UnkAIComponent_l0f813c() : UnkComponentPart_l0f813c(g_unk_7101cb1dd0 + 2) {}

// The constructor under the name its callers use (game/UnkTU2702.h).
#if defined(__clang__)
void fn_71010f813c(UnkBtAI_A2_b76*) __attribute__((alias("_ZN22UnkAIComponent_l0f813cC1Ev")));
#endif
