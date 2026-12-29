// CEmmyAIComponent's unit (tools/tu_map.py unit 811): the E.M.M.I. AI component's constructor. The base AI component,
// then its members in order (its two searches with their cone effects, the points it goes to, callbacks, sounds and
// lists), then the diamond marker it shows and the searches' start.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "base/math/Vector3.h"
#include "game/CAbilityGhostAura.h"
#include "game/CBehaviorTreeAIComponent.h"
#include "game/CEmmyOverrideDeathPositionDef.h"
#include "game/UnkNavMeshHit.h"
#include "game/UnkRenderManager.h"
#include "game/UnkSceneObject.h"
#include "game/UnkTU140.h"
#include "game/UnkTU363.h"
#include "game/UnkTU39.h"
#include "game/UnkTU55.h"
#include "game/UnkTU811.h"
#include "game/navmesh/SNavMeshPath.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntVector;
using base::global::CStrId;
using base::math::UnkVector4D;
using base::math::Vector3;

struct UnkComponentBase_b0194;
struct UnkComponent_5732dc;
struct UnkEntry_2b22ac;
struct UnkGrabAttack_l505190;

void fn_71004f3560(void* self, void* owner);
void fn_71005005f8(void* self, void* owner);
void fn_7100505190(UnkGrabAttack_l505190* self);
void fn_710053f35c(UnkComponentBase_b0194* self);
void fn_710055fe3c(void* self, u32 flags, u32 a, u32 b, void* c);
void fn_710055ff54(void* self, u32 flags, u32 a, u32 b, void* c);
void fn_71005725f8(void* self, void* owner);
void fn_71005732dc(UnkComponent_5732dc* self, void* arg, const CFilePathStrId* path);
void fn_710070519c(void* self);
void fn_71002b22ac(UnkEntry_2b22ac* self, const CStrId* name, f32 value, f32 scale);
char* fn_7100287904(char* p0, char* p1);
void fn_7100148128(UnkSceneObject* self, u32 mode, u32 count, const UnkSceneSpan& positions,
                   const UnkSceneSpan& colors, const UnkSceneSpan& indices);
void MoveConstructFloatCallbackSet(base::DeferredSet<base::DeferredCallback<f32>>* self,
                                   base::DeferredSet<base::DeferredCallback<f32>>* other);

// The callbacks the component registers.
u32 fn_7100565c90(char* p0, char* p1);
u32 fn_7100565ca8(char* p0, char* p1);
u32 fn_7100565cc4(char* p0, char* p1);
u32 fn_7100565ce0(char* p0, char* p1);
u32 fn_7100565cf8(char* p0, char* p1);
u32 fn_7100565d10(char* p0, char* p1);
u32 fn_7100565d24(char* p0, char* p1);

extern void* g_unk_7101a482c8[];
extern char g_unk_7101a48b80[];
extern CStrId g_unk_71726e2098[2] __attribute__((visibility("hidden")));

static const f32 kLowest_l53e5c0 = -3.40282347e+38f;

// The empty list and the object that owns it.
struct UnkList_l53e5c0 {
    const void* vtable = g_unk_7101a48bc0 + 0x10;
    u32 kind = 0;
    void* data = nullptr;
    u32 count = 0;
    u32 capacity = 0;
    base::IAllocator* allocator = GetDefaultAllocator();
    u32 flags = 0x13;
};

struct UnkListOwner_l53e5c0 {
    const void* vtable = g_unk_7101a48b80 + 0x10;
    UnkList_l53e5c0 list;
};

// Two lists the component keeps, with their counters.
struct UnkRequests_l53e5c0 {
    CRntVector<void*> items{0xf};
    u32 field_0x28 = 1;
    u32 pad_0x2c;
    u32 field_0x30 = 0;
    u64 field_0x38 = 0;
    u32 field_0x40 = 0;
    UnkListOwner_l53e5c0 list_owner;  // 0x48
    bool field_0x80 = false;
};
static_assert(sizeof(UnkRequests_l53e5c0) == 0x88, "layout");

// A point in the plane, set from a point in space.
struct UnkPlanePoint_l53e5c0 {
    f32 x = 0.0f;
    f32 y = 0.0f;

    UnkPlanePoint_l53e5c0& operator=(const UnkVec3& other) asm("fn_710007b444");
};

namespace {

// A search starts with its vtable, whose slot 0x28 starts it.
struct UnkSearchBase_l53e5c0 {
    void** vtable;

    UnkSearchBase_l53e5c0() {}
    UnkSearchBase_l53e5c0(UnkSearchBase_l53e5c0&&) {}
};

// Starts a search: its virtual function at slot 0x28.
template <class Search>
static inline void StartSearch_l53e5c0(Search* search) {
    void** vtable = *reinterpret_cast<void***>(search);
    reinterpret_cast<void (*)(Search*)>(vtable[0x28 / 8])(search);
}

// The state every search has.
struct UnkSearchState_l53e5c0 : UnkSearchBase_l53e5c0 {
    u64 field_0x8;
    u64 field_0x10;
    u64 field_0x18;
    u64 field_0x20;
    bool field_0x28;
    bool field_0x29;

    UnkSearchState_l53e5c0() {}
    UnkSearchState_l53e5c0(UnkSearchState_l53e5c0&&) = default;
};

struct UnkConeSearchBase_l53e5c0 : UnkSearchState_l53e5c0 {
    UnkConeSearchBase_l53e5c0() {}
    UnkConeSearchBase_l53e5c0(UnkConeSearchBase_l53e5c0&& other)
        : UnkSearchState_l53e5c0(static_cast<UnkSearchState_l53e5c0&&>(other)) {
        vtable = g_unk_7101a49310 + 2;
    }
};

// One setting of a cone effect.
struct UnkConeSetting_l53e5c0 {
    u32 value;

    UnkConeSetting_l53e5c0() {}
    UnkConeSetting_l53e5c0(const UnkConeSetting_l53e5c0& other) : value(other.value) {}
};

// The material a cone effect uses and the one it had.
struct UnkConeMaterials_l53e5c0 {
    base::global::FilePathStrIdBase path;
    base::global::FilePathStrIdBase path_alt;

    UnkConeMaterials_l53e5c0() {}
    UnkConeMaterials_l53e5c0(UnkConeMaterials_l53e5c0&& other) {
        path.data = other.path.data;
        base::global::StringPoolEntry* empty = &g_file_path_pool->empty;
        other.path.data = empty;
        base::global::StringPoolEntry* taken = other.path_alt.data;
        other.path_alt.data = empty;
        path_alt.data = taken;
    }
};

struct UnkFloatCallbacks_l53e5c0 {
    u64 raw[16];

    UnkFloatCallbacks_l53e5c0() {}
    UnkFloatCallbacks_l53e5c0(UnkFloatCallbacks_l53e5c0&& other) {
        MoveConstructFloatCallbackSet(reinterpret_cast<base::DeferredSet<base::DeferredCallback<f32>>*>(this),
                                      reinterpret_cast<base::DeferredSet<base::DeferredCallback<f32>>*>(&other));
    }
};

// A search with a cone effect, whose material it loads.
struct UnkConeSearch_l53e5c0 : UnkConeSearchBase_l53e5c0 {
    UnkConeSetting_l53e5c0 field_0x2c;
    UnkConeSetting_l53e5c0 field_0x30;
    UnkConeSetting_l53e5c0 field_0x34;
    UnkConeSetting_l53e5c0 field_0x38;
    f32 field_0x3c;
    f32 field_0x40;
    f32 field_0x44;
    UnkConeSetting_l53e5c0 field_0x48;
    UnkConeSetting_l53e5c0 field_0x4c;
    UnkConeSetting_l53e5c0 field_0x50;
    UnkConeSetting_l53e5c0 field_0x54;
    f32 field_0x58;
    f32 field_0x5c;
    bool field_0x60;
    UnkConeMaterials_l53e5c0 materials;  // 0x68
    bool field_0x78;
    bool field_0x79;
    UnkFloatCallbacks_l53e5c0 callbacks;  // 0x80

    UnkConeSearch_l53e5c0(void* owner, const CFilePathStrId& material) {
        fn_71005732dc(reinterpret_cast<UnkComponent_5732dc*>(this), owner, &material);
    }
    UnkConeSearch_l53e5c0(UnkConeSearch_l53e5c0&&) = default;
    ~UnkConeSearch_l53e5c0() { fn_710053f35c(reinterpret_cast<UnkComponentBase_b0194*>(this)); }
};
static_assert(sizeof(UnkConeSearch_l53e5c0) == 0x100, "layout");
static_assert(__builtin_offsetof(UnkConeSearch_l53e5c0, field_0x2c) == 0x2c, "layout");
static_assert(__builtin_offsetof(UnkConeSearch_l53e5c0, materials) == 0x68, "layout");

struct UnkPlainSearch_l53e5c0 : UnkSearchState_l53e5c0 {
    u64 pad_0x30[8];

    explicit UnkPlainSearch_l53e5c0(void* owner) { fn_71005725f8(this, owner); }
};
static_assert(sizeof(UnkPlainSearch_l53e5c0) == 0x70, "layout");

struct UnkSearches_l53e5c0 {
    UnkConeSearch_l53e5c0 patrol;     // 0x0
    UnkConeSearch_l53e5c0 ice;        // 0x100
    UnkPlainSearch_l53e5c0 plain[3];  // 0x200
    UnkPlainSearch_l53e5c0 last;      // 0x350

    inline UnkSearches_l53e5c0(UnkConeSearch_l53e5c0&& a, UnkConeSearch_l53e5c0&& b, void* owner)
        : patrol(static_cast<UnkConeSearch_l53e5c0&&>(a)), ice(static_cast<UnkConeSearch_l53e5c0&&>(b)),
          plain{UnkPlainSearch_l53e5c0(owner), UnkPlainSearch_l53e5c0(owner), UnkPlainSearch_l53e5c0(owner)},
          last(owner) {}

    void Start() {
        StartSearch_l53e5c0(&patrol);
        StartSearch_l53e5c0(&ice);
        for (UnkPlainSearch_l53e5c0& search : plain)
            StartSearch_l53e5c0(&search);
        StartSearch_l53e5c0(&last);
    }
};
static_assert(sizeof(UnkSearches_l53e5c0) == 0x3c0, "layout");

// A point on the navigation mesh that the component goes to.
struct UnkGoal_l53e5c0 {
    void* handle = nullptr;
    f32 time;
    f32 distance;
    UnkPlanePoint_l53e5c0 point;  // 0x10
    u16 cell;                     // 0x18
    bool reached;
    bool empty = true;
    u32 field_0x1c = 0;

    UnkGoal_l53e5c0() {
        distance = kLowest_l53e5c0;
        time = 0.0f;
        Clear();
    }

    void Clear() {
        point = g_unk_7101649ed8;
        cell = 0xffff;
        field_0x1c = 0;
        empty = false;
        reached = false;
    }
};
static_assert(sizeof(UnkGoal_l53e5c0) == 0x20, "layout");

// A place on the mesh, as fn_7100287904 makes one of a hit.
struct UnkPlace_l53e5c0 {
    u16 cell;
    u8 side;
    Vector3 point;  // 0x4

    UnkPlace_l53e5c0() { fn_71002878dc(reinterpret_cast<UnkMsg_b152*>(this)); }
    explicit UnkPlace_l53e5c0(UnkNavMeshHit&& hit) {
        fn_7100287904(reinterpret_cast<char*>(this), reinterpret_cast<char*>(&hit));
    }
    ~UnkPlace_l53e5c0() { fn_7100287954(reinterpret_cast<UnkMsg_b152*>(this)); }
    UnkPlace_l53e5c0& operator=(const UnkPlace_l53e5c0& other) = default;
};
static_assert(sizeof(UnkPlace_l53e5c0) == 0x10, "layout");

struct UnkVelocity_l53e5c0 {
    f32 x, y, z;
};

// The goal it moves to now and how it moves there.
struct UnkMoveGoal_l53e5c0 {
    UnkGoal_l53e5c0 goal;
    bool field_0x20 = false;
    UnkVelocity_l53e5c0 velocity = UnkVelocity_l53e5c0();  // 0x24
};
static_assert(sizeof(UnkMoveGoal_l53e5c0) == 0x30, "layout");

// A point and its place on the mesh.
struct UnkMeshPoint_l53e5c0 {
    Vector3 point;
    u64 field_0x10;
    UnkPlace_l53e5c0 place;  // 0x18

    UnkMeshPoint_l53e5c0() : point(0.0f, 0.0f, 0.0f) { Clear(); }

    void Clear() {
        point = Vector3(0.0f, 0.0f, 0.0f);
        field_0x10 = 0;
        place = UnkPlace_l53e5c0(UnkNavMeshHit());
    }
};
static_assert(sizeof(UnkMeshPoint_l53e5c0) == 0x28, "layout");

}  // namespace

// An object and the function to call on it.
struct UnkDelegate_l53e5c0 {
    void* object;
    void* function;

    UnkDelegate_l53e5c0(void* self, u32 (*callback)(char*, char*))
        : object(self), function(reinterpret_cast<void*>(callback)) {}
};

// What the component watches the navigation mesh with: counters, flags, then the set its callback is in and the
// callback.
struct UnkMeshWatch_l53e5c0 {
    u32 field_0x0 = g_unk_71726e1ee8;
    u32 field_0x4 = 0;
    u32 field_0x8 = 0;
    s32 field_0xc = -1;
    bool field_0x10 = false;
    bool field_0x11 = false;
    bool field_0x12 = false;
    void* field_0x18 = nullptr;
    void* set = nullptr;  // 0x20
    UnkDelegate_l53e5c0 callback;

    explicit UnkMeshWatch_l53e5c0(void* self) : callback(self, fn_7100565c90) {}
};

// A sound and the id it was started with.
struct UnkSoundRef_l53e5c0 {
    void* sound = nullptr;
    s64 id = -1;
};

struct UnkKeyList_l53e5c0 {
    u64 raw[22];
    UnkKeyList_l53e5c0() { fn_710002f4e4(this); }
};

struct UnkMoveSlot_l53e5c0 {
    u64 raw[22];
    UnkMoveSlot_l53e5c0() { fn_71000309ac(reinterpret_cast<UnkMoveSlot_0xb0*>(this)); }
};

struct UnkPath_l53e5c0 {
    u64 raw[(0x27720 - 0x14c98) / 8];
    UnkPath_l53e5c0() { fn_71002acfe4(this); }
};

struct UnkGrab_l53e5c0 {
    u64 raw[0x7b8 / 8];
    UnkGrab_l53e5c0() { fn_7100505190(reinterpret_cast<UnkGrabAttack_l505190*>(this)); }
};

struct UnkCallbackSet_l53e5c0 {
    CRntVector<void*> items{0xf};
    CRntVector<void*> pending_add{0xf};
    CRntVector<void*> pending_remove{0xf};
    bool running = false;  // 0x78
};
static_assert(sizeof(UnkCallbackSet_l53e5c0) == 0x80, "layout");

struct UnkNodeListA_l53e5c0 {
    u64 raw[14];
    explicit UnkNodeListA_l53e5c0(u32 flags) { fn_710055fe3c(this, flags, 0, 0x13, nullptr); }
};

struct UnkNodeListB_l53e5c0 {
    u64 raw[14];
    explicit UnkNodeListB_l53e5c0(u32 flags) { fn_710055ff54(this, flags, 0, 0x13, nullptr); }
};

struct UnkNodes_l53e5c0 {
    u32 flags = 0xf;
    UnkNodeListA_l53e5c0 open{flags};    // 0x8
    UnkNodeListB_l53e5c0 closed{flags};  // 0x78
    UnkNodeListA_l53e5c0 found{flags};   // 0xe8
    f32 field_0x158 = 15.0f;
    f32 field_0x15c = 7.5f;
    f32 field_0x160 = 1000000.0f;
    f32 field_0x164 = 1600000.0f;
    f32 field_0x168 = 0.5f;
    f32 field_0x16c[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    f32 field_0x17c = 5.0f;
    f32 field_0x180 = 10.0f;
    f32 field_0x184 = 0.0f;
    bool field_0x188 = false;
    Vector3 field_0x18c = Vector3(0.0f, 0.0f, 0.0f);
};
static_assert(sizeof(UnkNodes_l53e5c0) == 0x198, "layout");

struct UnkBlockA_l53e5c0 {
    u64 raw[9];
    explicit UnkBlockA_l53e5c0(void* owner) { fn_71005005f8(this, owner); }
};

struct UnkBlockB_l53e5c0 {
    u64 raw[7];
    explicit UnkBlockB_l53e5c0(void* owner) { fn_71004f3560(this, owner); }
};

struct UnkRefArray_l53e5c0 {
    u64 raw[6];
    UnkRefArray_l53e5c0() { fn_710070519c(this); }
};

struct UnkRange_l53e5c0 {
    u64 raw[13];
    UnkRange_l53e5c0(const CStrId& name, f32 value, f32 scale) {
        fn_71002b22ac(reinterpret_cast<UnkEntry_2b22ac*>(this), &name, value, scale);
    }
};

struct UnkListener_l53e5c0 {
    void** vtable = g_unk_7101a22d48 + 2;
    void* object = nullptr;
    void* function = nullptr;
    void* owner = nullptr;
};

struct UnkFourFlags_l53e5c0 {
    u32 bits;
} __attribute__((packed));

// The base AI component.
struct UnkEmmyAIBase_l53e5c0 {
    void** vtable;
    u8 pad_0x8[0x146c8 - 0x8];

    // Builds the base component, then gives the object its own class's vtable.
    explicit UnkEmmyAIBase_l53e5c0(void** table) {
        fn_710036932c(reinterpret_cast<UnkComponent_71004076e4*>(this));
        vtable = table;
    }
};

struct UnkEmmyAI_l53e5c0 : UnkEmmyAIBase_l53e5c0 {
    s64 field_0x146c8;
    UnkRequests_l53e5c0 requests;  // 0x146d0
    void* field_0x14758 = this;
    u64 field_0x14760 = 0;
    u64 field_0x14768 = 0;
    CStrId name;  // 0x14770
    bool field_0x14778 = true;
    bool field_0x14779 = false;
    UnkSearches_l53e5c0 searches;    // 0x14780
    UnkGoal_l53e5c0 goal;            // 0x14b40
    UnkMoveGoal_l53e5c0 move_goal;   // 0x14b60
    Vector3 field_0x14b90 = Vector3(kLowest_l53e5c0, kLowest_l53e5c0, kLowest_l53e5c0);
    Vector3 field_0x14b9c = Vector3(0.0f, 0.0f, 0.0f);
    UnkMeshPoint_l53e5c0 position;  // 0x14ba8
    u64 field_0x14bd0 = 0;
    u64 field_0x14bd8 = 0;
    u32 field_0x14be0 = 0;
    UnkSceneObject* marker = nullptr;  // 0x14be8
    void* label = nullptr;             // 0x14bf0
    u64 field_0x14bf8 = 0;
    u64 field_0x14c00 = 0;
    f32 field_0x14c08 = 1.0f;
    f32 field_0x14c0c = 1.0f;
    f32 field_0x14c10 = -1.0f;
    bool field_0x14c14 = true;
    f32 field_0x14c18 = 1.0f;
    f32 field_0x14c1c = 0.3f;
    bool field_0x14c20 = false;
    bool field_0x14c21 = false;
    f32 field_0x14c24 = kLowest_l53e5c0;
    f32 field_0x14c28 = 0.9f;
    f32 field_0x14c2c = 750.0f;
    f32 field_0x14c30 = 0.3f;
    bool field_0x14c34 = false;
    bool field_0x14c35 = false;
    u64 field_0x14c38 = 0;
    f32 field_0x14c40 = 1.0f;
    u32 pad_0x14c44;
    UnkMeshWatch_l53e5c0 mesh_watch{this};  // 0x14c48
    // Each callback: the set it is in, then what it calls.
    void* mesh_owner = nullptr;  // 0x14c80
    UnkDelegate_l53e5c0 mesh_callback{this, fn_7100565c90};
    UnkPath_l53e5c0 path;                                      // 0x14c98
    bool field_0x27720 = false;
    u32 entry_count = 0;  // 0x27724
    u8 entries[0x1c20];   // 0x27728
    s32 field_0x29348 = -1;
    u32 field_0x2934c = 0;
    UnkKeyList_l53e5c0 field_0x29350;
    void* owner_a = nullptr;  // 0x29400
    UnkDelegate_l53e5c0 callback_a{this, fn_7100565ca8};
    UnkKeyList_l53e5c0 field_0x29418;
    void* owner_b = nullptr;  // 0x294c8
    UnkDelegate_l53e5c0 callback_b{this, fn_7100565cc4};
    u32 field_0x294e0 = 0;
    UnkSoundRef_l53e5c0 sounds[7];  // 0x294e8
    u64 field_0x29558 = 0;
    UnkMoveSlot_l53e5c0 field_0x29560;
    UnkMoveSlot_l53e5c0 field_0x29610;
    u64 field_0x296c0 = 0;
    bool field_0x296c8 = false;
    u32 field_0x296cc = 1;
    u64 field_0x296d0 = 0;
    bool field_0x296d8 = false;
    CRntVector<u32> field_0x296e0{0xf};
    UnkGrab_l53e5c0 grab;  // 0x29708
    u64 pad_0x29ec0;
    bool field_0x29ec8 = false;
    u32 field_0x29ecc = 1;
    u32 field_0x29ed0 = 1;
    u32 field_0x29ed4 = 1;
    u32 field_0x29ed8 = 0;
    u32 field_0x29edc = 0;
    void* tunable_source;  // 0x29ee0
    u32 field_0x29ee8 = 2;
    u32 field_0x29eec = 0;
    u32 field_0x29ef0 = 0;
    bool field_0x29ef4 = false;
    bool field_0x29ef5 = false;
    f32 field_0x29ef8 = 10000.0f;
    Vector3 field_0x29efc = Vector3(0.0f, 0.0f, 0.0f);
    Vector3 field_0x29f08 = Vector3(0.0f, 0.0f, 0.0f);
    bool field_0x29f14 = false;
    u32 field_0x29f18 = 0;
    u32 field_0x29f1c = 0;
    f32 field_0x29f20 = 0.5f;
    bool field_0x29f24 = false;
    bool field_0x29f25 = false;
    bool field_0x29f26 = false;
    u64 pad_0x29f28;
    void* tuto_owner_a = nullptr;  // 0x29f30
    UnkDelegate_l53e5c0 tuto_callback_a{this, fn_7100565ce0};
    void* tuto_owner_b = nullptr;  // 0x29f48
    UnkDelegate_l53e5c0 tuto_callback_b{this, fn_7100565cf8};
    void* tuto_owner_c = nullptr;  // 0x29f60
    UnkDelegate_l53e5c0 tuto_callback_c{this, fn_7100565d10};
    void* tuto_owner_d = nullptr;  // 0x29f78
    UnkDelegate_l53e5c0 tuto_callback_d{this, fn_7100565d24};
    UnkCallbackSet_l53e5c0 callbacks;  // 0x29f90
    s32 field_0x2a010 = -1;
    f32 field_0x2a014 = 1.0f;
    u32 field_0x2a018 = 0;
    bool field_0x2a01c = false;
    f32 field_0x2a020[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    s32 field_0x2a030 = -1;
    bool field_0x2a034 = false;
    UnkNodes_l53e5c0 nodes;                                    // 0x2a038
    UnkBlockA_l53e5c0 field_0x2a1d0{this};
    UnkBlockB_l53e5c0 field_0x2a218{this};
    u32 field_0x2a250 = 0;
    u32 field_0x2a254 = 0;
    bool field_0x2a258 = false;
    Vector3 field_0x2a25c = Vector3(0.0f, 0.0f, 0.0f);
    UnkRefArray_l53e5c0 field_0x2a268;
    UnkRange_l53e5c0 field_0x2a298{g_unk_71726e2098[0], 1000.0f, 2.5f};
    UnkRange_l53e5c0 field_0x2a300{g_unk_71726e2098[1], 2000.0f, 5.0f};
    bool field_0x2a368 = false;
    bool field_0x2a369 = false;
    f32 field_0x2a36c = 0.0f;
    f32 field_0x2a370 = 200.0f;
    UnkKeyList_l53e5c0 field_0x2a378;
    UnkListener_l53e5c0 listener;  // 0x2a428
    UnkMoveSlot_l53e5c0 field_0x2a448;
    UnkKeyList_l53e5c0 field_0x2a4f8;
    u32 name_count = 0;  // 0x2a5a8
    u32 names[16];
    u32 field_0x2a5ec[4] = {0, 0, 0, 0};
    f32 field_0x2a5fc = 1.0f;
    f32 field_0x2a600 = 1.0f;
    f32 field_0x2a604 = 1.0f;
    u64 field_0x2a608 = 0;
    CRntVector<void*> owned_a{0xf};  // 0x2a610
    CRntVector<void*> owned_b{0xf};  // 0x2a638
    CRntVector<void*> owned_c{0xf};  // 0x2a660
    CRntVector<void*> owned_d{0xf};  // 0x2a688
    f32 field_0x2a6b0 = 1.0f;
    u32 pad_0x2a6b4;
    bool field_0x2a6b8 = false;
    u32 field_0x2a6bc = 0;
    bool field_0x2a6c0 = false;
    CRntVector<void*> field_0x2a6c8{0xf};
    bool field_0x2a6f0 = false;
    UnkFourFlags_l53e5c0 field_0x2a6f1 = UnkFourFlags_l53e5c0();

    UnkEmmyAI_l53e5c0();
};
static_assert(__builtin_offsetof(UnkEmmyAI_l53e5c0, name) == 0x14770, "layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l53e5c0, goal) == 0x14b40, "layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l53e5c0, marker) == 0x14be8, "layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l53e5c0, path) == 0x14c98, "layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l53e5c0, field_0x29348) == 0x29348, "layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l53e5c0, grab) == 0x29708, "layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l53e5c0, tunable_source) == 0x29ee0, "layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l53e5c0, callbacks) == 0x29f90, "layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l53e5c0, field_0x2a218) == 0x2a218, "layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l53e5c0, name_count) == 0x2a5a8, "layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l53e5c0, field_0x2a6f1) == 0x2a6f1, "layout");

// Adds a scene object without a name to the manager's first layer.
static inline UnkSceneObject* AddObject_l53e5c0(UnkRenderManager* manager) {
    UnkSceneObject* object = nullptr;
    fn_7100149930(manager->field_0x218, nullptr, &object, &g_empty_str_id);
    fn_7100219ae0(manager, object ? &object->field_0x8 : nullptr, 0);
    return object;
}

static inline void SetPosition_l53e5c0(UnkSceneObject* object, const Vector3& position) {
    fn_7100149460(object, &position);
}

// The derived constructors reach this one by its address's name; the alias gives it to the definition below.
void fn_710053e5c0(UnkComponent_71004faad4*) __attribute__((alias("_ZN17UnkEmmyAI_l53e5c0C2Ev")));

UnkEmmyAI_l53e5c0::UnkEmmyAI_l53e5c0()
    : UnkEmmyAIBase_l53e5c0(g_unk_7101a482c8 + 2), field_0x146c8(-1),
      searches(UnkConeSearch_l53e5c0(
                   this, CFilePathStrId("actors/characters/emmy/fx/imats/conepatrolsearch_material.bsmat", true)),
               UnkConeSearch_l53e5c0(
                   this, CFilePathStrId("actors/characters/emmy/fx/imats/coneice_material.bsmat", true)),
               this) {
    // The marker: a flat green diamond of 50 a side around the origin, hidden for now.
    marker = AddObject_l53e5c0(g_unk_7101d47300);
    {
        UnkVector4D color(0.0f, 1.0f, 0.0f, 0.6f);
        CRntVector<Vector3> corners(0xf);
        corners.Reserve(4);
        corners.PushBackCopy(Vector3(0.0f, 50.0f, 0.0f));
        corners.PushBackCopy(Vector3(50.0f, 0.0f, 0.0f));
        corners.PushBackCopy(Vector3(0.0f, -50.0f, 0.0f));
        corners.PushBackCopy(Vector3(-50.0f, 0.0f, 0.0f));
        fn_7100148128(marker, 6, 3, UnkSceneSpan{corners.data, corners.count}, UnkSceneSpan{&color, 1},
                      UnkSceneSpan{nullptr, 0});
        SetPosition_l53e5c0(marker, Vector3(0.0f, 0.0f, 0.0f));
        fn_7100149490(marker, false);
        corners.Free();
    }
    searches.Start();
}
