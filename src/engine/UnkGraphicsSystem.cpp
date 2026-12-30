// The graphics system: the 0x3183718-byte object behind g_unk_710b372a98 (game/UnkGlobal_710b372a98.h),
// created by fn_7100150b70 (constructor fn_71001c8294, set-up fn_71001c9718) and reached through
// one-line wrappers at 0x7100150bxx-0x7100150fxx. It wraps the device layer (fn_7100159xxx-fn_7100160xxx):
// render states, the viewport, the display modes the device offers, a table of named vectors and
// per-frame state. tools/tu_map.py: unit 259 (0x71001c6960-0x71001d948c, initialiser fn_71001d9350).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <nn/os.h>

#include "base/core/CAsset.h"
#include "base/UnkDefaultAllocator.h"
#include "base/math/Matrix44.h"
#include "base/UnkParallelFind.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/color/CColor4F.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/global/StrIdInline.h"
#include "base/global/timeline/CEvent.h"
#include "base/math/CVector4D.h"
#include "base/math/CVectorOps.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/tunable/CTunable.h"
#include "engine/UnkGfxCamera.h"
#include "engine/UnkGfxPairEntry.h"
#include "engine/UnkGfxResolutionScale.h"
#include "engine/UnkGfxSettings.h"
#include "engine/UnkGraphicsSystem.h"
#include "game/UnkGfxFrameSource.h"
#include "game/UnkGfxSceneRegistry.h"
#include "game/UnkGraphicsSystem_l1cc608.h"
#include "game/UnkTU0.h"
#include "game/UnkTU174.h"
#include "game/UnkTU177.h"
#include "game/UnkTU178.h"
#include "game/UnkTU179.h"
#include "game/UnkTU180.h"
#include "game/UnkTU181.h"
#include "game/UnkTU182.h"
#include "game/UnkTU194.h"
#include "game/UnkTU204.h"
#include "game/UnkTU211.h"
#include "game/UnkTU223.h"
#include "game/UnkTU225.h"
#include "game/UnkTU230.h"
#include "game/UnkTU259.h"
#include "game/UnkTU27.h"
#include "types.h"

using base::color::CColor4F;
using base::global::StringPoolEntry;
using base::global::StringPool;
using base::math::CVector4D;
using base::math::UnkVector4D;

// A string id moved bitwise (the moved-from id gets the pool's empty string) and released in two
// steps (the original reloads the id after the decrement).
struct UnkGfxStrId {
    StringPoolEntry* data;

    UnkGfxStrId(UnkGfxStrId&& other) {
        data = other.data;
        other.data = &g_string_pool->empty;
    }
    ~UnkGfxStrId() {
        if (StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
    }
};

// A named vector (0x18 bytes). Its move copies the vector component by component, bitwise: the
// original reloads the moved-from name afterwards.
struct UnkGfxNamedVector {
    UnkGfxStrId name;
    CVector4D value;  // 0x8

    UnkGfxNamedVector(UnkGfxNamedVector&& other) : name(static_cast<UnkGfxStrId&&>(other.name)) {
        value.x = other.value.x;
        value.y = other.value.y;
        value.z = other.value.z;
        value.w = other.value.w;
    }
};
static_assert(sizeof(UnkGfxNamedVector) == 0x18, "named vector size");

// Named vectors in an array parallel to their 64-bit keys, with a shared count.
// keys: 0x8
// count: 0x10
// flags: 0x1c
// allocator: 0x20
using UnkGfxNamedVectors = base::global::CRntSmallDictionary<u64, UnkGfxNamedVector>;
static_assert(sizeof(UnkGfxNamedVectors) == 0x28, "named vectors size");

// One display mode the device reports (fn_710015be10): a name and three words.
struct UnkGfxDisplayMode {
    char name[0x80];
    u32 field_0x80;
    u32 field_0x84;
    u32 field_0x88;

};

// A copy of a display mode, its name copied as a string.
static inline UnkGfxDisplayMode CopyDisplayMode(const UnkGfxDisplayMode& mode) {
    UnkGfxDisplayMode copy;
    __builtin_strcpy(copy.name, mode.name);
    copy.field_0x80 = mode.field_0x80;
    copy.field_0x84 = mode.field_0x84;
    copy.field_0x88 = mode.field_0x88;
    return copy;
}
static_assert(sizeof(UnkGfxDisplayMode) == 0x8c, "display mode size");

// One of two 0x14-byte entries (both {1, 0, 0, 0, 1} after construction).
struct UnkGfxScaleEntry {
    f32 value = 0.0f;  // clamped to [0, 1] (fn_71001d2dcc)
    f32 field_0x4 = 0.0f;
    f32 field_0x8 = 0.0f;
    f32 field_0xc = 0.0f;
    u32 field_0x10 = 0x3f800000;  // the bits of 1.0f; copied to g_unk_7101a1dbcc each frame
};
static_assert(sizeof(UnkGfxScaleEntry) == 0x14, "scale entry size");

// A 0x50-byte slot of the two slot arrays (8192 at +0x128, 128 at +0x3178178).
struct UnkGfxSlot {
    s32 id;  // -1 when free
    u8 unk_0x4[0xc];
    u32 field_0x10;
    u8 unk_0x14[0x4];
    u64 field_0x18;
    u64 field_0x20;
    u32 field_0x28;
    u8 unk_0x2c[0x4];
    u64 field_0x30;
    u32 field_0x38;
    u8 unk_0x3c[0x4];
    u64 field_0x40;
    bool field_0x48;
    u8 unk_0x49[0x7];

    UnkGfxSlot() {
        id = -1;
        field_0x10 = 0;
        field_0x30 = 0;
        field_0x38 = 0;
        field_0x40 = 0;
        field_0x48 = false;
        field_0x28 = 0;
        field_0x18 = 0;
        field_0x20 = 0;
    }
};
static_assert(sizeof(UnkGfxSlot) == 0x50, "slot size");

// A 0xc18-byte batch of the two batch arrays (8192 each at +0x118168 and +0x1948170).
struct UnkGfxBatch {
    u64 field_0x0;
    u64 field_0x8;
    u8 unk_0x10[0xc00];
    u32 field_0xc10;
    u8 unk_0xc14[0x4];

    UnkGfxBatch() {
        field_0xc10 = 0;
        field_0x0 = 0;
        field_0x8 = 0;
    }
};
static_assert(sizeof(UnkGfxBatch) == 0xc18, "batch size");

// A word followed by 0x10004 bytes the constructor leaves alone (seven of them from +0xa0128).
struct UnkGfxCountedBlock {
    u32 count = 0;
    u8 unk_0x4[0x10004];
};
static_assert(sizeof(UnkGfxCountedBlock) == 0x10008, "counted block size");

// A pointer and a count (two arrays of them at +0x317ab40 and +0x317abb8).
struct UnkGfxCountedRef {
    u64 ptr = 0;
    u32 count = 0;
    u8 unk_0xc[0x4];
};

// A 0x158-byte record (100 of them from +0x317afb0): two zeroed blocks around a word the
// constructor leaves alone.
struct UnkGfxRecord {
    u64 field_0x0[10];
    u8 unk_0x50[0x8];
    u64 field_0x58[32];

    UnkGfxRecord() {
        for (u32 i = 0; i < 10; ++i)
            field_0x0[i] = 0;
        for (u32 i = 0; i < 32; ++i)
            field_0x58[i] = 0;
    }
};
static_assert(sizeof(UnkGfxRecord) == 0x158, "record size");

// An entry of the array at +0x317a9e0 (fn_71001cdba4 in src/game_lo/fn_71001cdba4.cpp appends to
// it): a count-prefixed list of up to 16 pairs of words and one 64-bit value.
struct UnkGfxPairList {
    u32 count;
    u32 items[16][2];  // 0x4
    u64 field_0x88;

    UnkGfxPairList(UnkGfxPairList&& other) {
        __builtin_memcpy(items, other.items, (u64)other.count * sizeof(items[0]));
        count = other.count;
        field_0x88 = other.field_0x88;
    }
    ~UnkGfxPairList() { count = 0; }
};
static_assert(sizeof(UnkGfxPairList) == 0x90, "pair list size");

extern void* unk_7101a1e6e0[];
void fn_7100168f10(void* self);
void fn_7100216dfc(void* self);

// A vector with a fixed capacity: no growth step, and GrowAt does not grow it.
template <class T, u32 N>
struct UnkGfxFixedVector : base::global::CRntVector<T> {
    explicit UnkGfxFixedVector(u32 flags) : base::global::CRntVector<T>(flags, 0, false) {
        this->Reserve(N);
    }
};

struct UnkGfxVectorB0 : base::global::CRntVector<u8> {
    UnkGfxVectorB0() : CRntVector(0x38) { fn_71000231f4(this, 0x18); }
};

struct UnkGfxMember_7100168f10 {
    u8 unk_0x0[0x10];

    UnkGfxMember_7100168f10() { fn_7100168f10(this); }
};

struct UnkGfxMember_7100216dfc {
    u8 unk_0x0[0x40];

    UnkGfxMember_7100216dfc() { fn_7100216dfc(this); }
};

// A hash map with 11 buckets.
struct UnkGfxMap {
    base::IAllocator* allocator = GetDefaultAllocator();
    u32 flags;
    u32 count = 0;
    base::global::CRntVector<u64> buckets;
    u64 field_0x38;
    u64 field_0x40;

    explicit UnkGfxMap(u32 flags) : flags(flags), buckets(flags) { Reset(11); }

    // Empties the map and gives it `n` buckets.
    void Reset(u32 n) {
        const u32 old = buckets.count;
        field_0x38 = 0;
        field_0x40 = 0;
        if (old < n) {
            if (buckets.capacity < n) {
                u64* p = static_cast<u64*>(buckets.allocator->Allocate((u64)n * sizeof(u64), 8, buckets.flags));
                if (buckets.data) {
                    __builtin_memcpy(p, buckets.data, (u64)buckets.count * sizeof(u64));
                    buckets.allocator->Free(buckets.data);
                }
                buckets.capacity = n;
                buckets.data = p;
            }
            __builtin_memset(&buckets.data[buckets.count], 0, (u64)(n - buckets.count) * sizeof(u64));
        } else if (old == n) {
            return;
        }
        buckets.count = n;
    }
};

struct UnkGfxFields317ab18 {
    f32 field_0x0 = 1.0f;
    f32 field_0x4 = 840.0f;
    f32 field_0x8 = 1000.0f;
    u32 field_0xc[5] = {};
};

struct UnkGfxPair {
    f32 x = 0.0f;
    f32 y = 0.0f;
};

// A matrix that starts as the identity.
struct UnkGfxIdentity : base::math::Matrix44 {
    UnkGfxIdentity() {
        for (u32 i = 0; i < 16; ++i)
            m[i] = 0.0f;
        m[0] = m[5] = m[10] = m[15] = 1.0f;
    }
};

struct UnkGraphicsSystem {
    void** vtable = &unk_7101a1e6e0[2];  // 0x7101a1e6e0 + 0x10
    UnkGfxNamedVectors named_vectors{0xe};  // 0x8
    u64 field_0x30 = 0;
    f32 field_0x38 = 1.0f;
    f32 field_0x3c = 0.0f;
    f32 field_0x40[5] = {};
    f32 field_0x54 = 1.0f;
    f32 field_0x58 = 0.0f;
    f32 field_0x5c = 2.2f;  // a gamma
    UnkGfxFixedVector<UnkGfxDisplayMode, 0x80> display_modes{0x18};  // 0x60
    base::global::CRntVector<u8> field_0x88{0xf};
    UnkGfxVectorB0 field_0xb0;  // reserved by fn_71000231f4 (element type unknown)
    u8 unk_0xd8[0x20];
    u32 field_0xf8 = 0;
    u8 unk_0xfc[0x24];
    u32 field_0x120 = 0;
    u8 unk_0x124[0x4];
    UnkGfxSlot slots[8192];  // 0x128
    UnkGfxCountedBlock blocks[7];  // 0xa0128
    u32 field_0x110160 = 0;
    u8 unk_0x110164[0x8004];
    UnkGfxBatch batches[8192];  // 0x118168
    u32 field_0x1948168 = 0;
    u8 unk_0x194816c[0x4];
    UnkGfxBatch batches2[8192];  // 0x1948170
    u32 field_0x3178170 = 0;
    u8 unk_0x3178174[0x4];
    UnkGfxSlot slots2[128];  // 0x3178178
    u64 field_0x317a978 = 0;
    u32 field_0x317a980 = 0;
    u8 unk_0x317a984[0x4];
    UnkGfxMember_7100168f10 field_0x317a988;
    u32 field_0x317a998 = 0x1f;
    u32 field_0x317a99c = 0;  // the draw mode (fn_71001cb604)
    UnkGfxMember_7100216dfc field_0x317a9a0;
    UnkGfxFixedVector<UnkGfxPairList, 8> pair_lists{0xf};  // 0x317a9e0
    // The viewport (src/game_lo/fn_71001cdd74.cpp): x, y, width, height and the depth range.
    s32 viewport[4] = {};  // 0x317aa08
    f32 viewport_min_depth = 0.0f;
    f32 viewport_max_depth = 1.0f;
    void* field_0x317aa20 = nullptr;  // the camera (fn_71001cb604)
    u64 field_0x317aa28[7] = {};
    u32 field_0x317aa60 = 0;
    bool field_0x317aa64 = true;
    u8 unk_0x317aa65[0x3];
    u32 field_0x317aa68 = 0;
    u8 unk_0x317aa6c[0x4];
    UnkGfxMap field_0x317aa70{0xe};
    UnkGfxScaleEntry scales[2];  // 0x317aab8
    u64 field_0x317aae0[7] = {};
    UnkGfxFields317ab18 field_0x317ab18;
    u32 field_0x317ab38 = 7;  // the number of refs at +0x317ab40 (7)
    u32 field_0x317ab3c = 6;  // the number of refs at +0x317abb8 (6)
    UnkGfxCountedRef field_0x317ab40[7];
    u32 field_0x317abb0 = 0;
    u8 unk_0x317abb4[0x4];
    UnkGfxCountedRef field_0x317abb8[6];
    u32 field_0x317ac18 = 0;
    f32 field_0x317ac1c = 1.0f;
    u64 field_0x317ac20[4] = {};
    f32 field_0x317ac40 = 1.0f;
    u32 field_0x317ac44[20] = {};
    f32 field_0x317ac94 = 100.0f;
    u64 field_0x317ac98[2] = {};
    base::math::UnkVector4D field_0x317aca8;  // the clear colour
    u64 field_0x317acb8[2] = {};
    UnkGfxIdentity field_0x317acc8;
    UnkGfxIdentity field_0x317ad08;
    UnkGfxIdentity field_0x317ad48;
    UnkGfxIdentity field_0x317ad88;
    u64 field_0x317adc8;
    u32 field_0x317add0 = 0;
    u8 unk_0x317add4[0x4];
    u64 field_0x317add8[3] = {};
    u64 field_0x317adf0[2] = {};
    u64 field_0x317ae00 = 0;
    u64 field_0x317ae08[2];
    u64 field_0x317ae18 = 0;
    u64 field_0x317ae20 = 0;  // the buffer bound for the overlay's first uniform block
    u8 unk_0x317ae28[0x8];
    u64 field_0x317ae30[6];
    u64 field_0x317ae60[6];
    u64 field_0x317ae90[20] = {};
    u64 field_0x317af30[2] = {};
    u32 field_0x317af40 = 0;
    f32 field_0x317af44 = 1.0f;
    u32 field_0x317af48 = 4000;
    u8 unk_0x317af4c[0x4];
    u16* field_0x317af50 = nullptr;  // quad indices: 0, 1, 2, 0, 2, 3 for each four vertices (fn_71001c9718)
    u64 field_0x317af58 = 0;
    u32 field_0x317af60 = 0;
    f32 field_0x317af64 = 1.0f;
    UnkUniformTables* field_0x317af68 = nullptr;  // the overlay's program state
    void* field_0x317af70 = nullptr;  // the overlay's program
    s32 field_0x317af78 = 0;
    bool field_0x317af7c = false;
    u8 unk_0x317af7d[0x3];
    base::global::CStrId field_0x317af80;
    u32 field_0x317af88 = 0;
    u32 field_0x317af8c = 0;
    u32 field_0x317af90 = 0;
    u8 unk_0x317af94[0x4];
    u64 field_0x317af98 = 0;
    u64 field_0x317afa0 = 0;
    u64 field_0x317afa8 = 0;
    UnkGfxRecord records[100];  // 0x317afb0
    u32 field_0x3183610 = 0;
    u8 unk_0x3183614[0x14];
    UnkGfxNamedVectors field_0x3183628{0xe};
    s32 field_0x3183650 = -1;
    f32 field_0x3183654 = 0.25f;
    u32 field_0x3183658 = 0xffffffff;
    u32 field_0x318365c = 0;
    bool field_0x3183660[7] = {false, true, false, true, true, true, false};
    bool field_0x3183667 = false;  // the overlay mode (fn_71001cafa0)
    bool field_0x3183668 = false;
    bool field_0x3183669 = false;
    bool field_0x318366a = true;
    bool field_0x318366b = true;
    bool field_0x318366c[6] = {};
    bool field_0x3183672 = false;
    bool field_0x3183673 = false;
    bool field_0x3183674 = true;
    bool field_0x3183675[7] = {};
    bool field_0x318367c = false;
    bool field_0x318367d = false;
    u8 unk_0x318367e[0x2];
    u64 field_0x3183680[2] = {};
    u64 field_0x3183690[2] = {};
    u64 field_0x31836a0[2] = {};
    f32 field_0x31836b0;
    f32 field_0x31836b4[4];
    f32 field_0x31836c4[4];
    UnkGfxPair field_0x31836d4[2];
    UnkGfxPair field_0x31836e4[2];
    f32 field_0x31836f4[2];
    u32 field_0x31836fc;
    void* light_proxies[3];  // 0x3183700: the omni, spot and segment light proxy models

    // The constructor (fn_71001c8294; fn_7100150b70 allocates the object and calls it).
    UnkGraphicsSystem() asm("_Z13fn_71001c8294P17UnkGraphicsSystem");
};
#define UNK_GFX_AT(field, offset) static_assert(__builtin_offsetof(UnkGraphicsSystem, field) == (offset), #field)
UNK_GFX_AT(display_modes, 0x60);
UNK_GFX_AT(slots, 0x128);
UNK_GFX_AT(batches, 0x118168);
UNK_GFX_AT(batches2, 0x1948170);
UNK_GFX_AT(slots2, 0x3178178);
UNK_GFX_AT(pair_lists, 0x317a9e0);
UNK_GFX_AT(field_0x317aa68, 0x317aa68);
UNK_GFX_AT(field_0x317aa70, 0x317aa70);
UNK_GFX_AT(scales, 0x317aab8);
UNK_GFX_AT(field_0x317ab40, 0x317ab40);
UNK_GFX_AT(field_0x317abb8, 0x317abb8);
UNK_GFX_AT(field_0x317ac94, 0x317ac94);
UNK_GFX_AT(field_0x317aca8, 0x317aca8);
UNK_GFX_AT(field_0x317add8, 0x317add8);
UNK_GFX_AT(field_0x317ae20, 0x317ae20);
UNK_GFX_AT(field_0x317af68, 0x317af68);
UNK_GFX_AT(field_0x317af80, 0x317af80);
UNK_GFX_AT(records, 0x317afb0);
UNK_GFX_AT(field_0x3183628, 0x3183628);
UNK_GFX_AT(field_0x3183667, 0x3183667);
UNK_GFX_AT(field_0x3183672, 0x3183672);
UNK_GFX_AT(field_0x318367c, 0x318367c);
UNK_GFX_AT(field_0x3183680, 0x3183680);
UNK_GFX_AT(field_0x31836e4, 0x31836e4);
#undef UNK_GFX_AT
static_assert(sizeof(UnkGraphicsSystem) == 0x3183718, "graphics system size");

// The device layer.
bool fn_7100132a10();  // whether the console is docked (the 1.0 scale) or handheld (0.8)
u32 fn_71001598d0(u32 max, u32* sizes);  // the display sizes (width, height pairs) and their count
void fn_7100159910();
void fn_7100159c70();
void fn_710015bdc0(s32 a, s32 b);
u32 fn_710015be00();  // the number of display modes
bool fn_710015be10(u32 index, UnkGfxDisplayMode* mode);
void fn_710015be40(u32 value);
void fn_710016eae4();

// Render state setters of the device layer (the last argument is always true here).
void fn_7100160bd0(u32 a, f32 value, u32 c);
void fn_7100160c90(u32 a, f32 value, u32 c);
void fn_7100160e50(s32 a, s32 b, u32 c);
void fn_710015a760(bool);
void* fn_710015db80();
void BindProgramAndUniformBlocks(void* a, bool b, bool c);
// Sets `count` vectors (four floats each, or one float) of a uniform at `location` of a program state.
// The location of uniform `id` of a program's stage, if it has one.

// The program registry (reached through the GOT; src/game_lo/fn_710014c790.cpp) and the overlay
// program's key.
struct UnkRegistry_710014c790;
extern UnkRegistry_710014c790* unk_710b372d68;
extern __attribute__((visibility("hidden"))) f32 g_unk_7101a1e710[4];  // the overlay's tint

extern __attribute__((visibility("hidden"))) bool g_unk_716e595b70;
extern __attribute__((visibility("hidden"))) base::global::CStrId g_unk_716e595b90;
extern __attribute__((visibility("hidden"))) s32 g_unk_716e595b78;  // flips between 0 and 1 each frame
extern u32 g_unk_7101a1dbcc;

// Values the device layer reads (through the GOT), changed under the mutex below.
extern __attribute__((visibility("hidden"))) nn::os::MutexType g_unk_716e595cb8;

// Sets the clear colour (the colour's components as a vector).
void fn_71001cc3a8(UnkGraphicsSystem* self, const CColor4F* color) {
    UnkVector4D value = fn_7100030878(color);
    Assign(self->field_0x317aca8, value);
}

// The resolution scale: 1 when docked, 0.8 in handheld mode.
f32 fn_71001d0a94(UnkGraphicsSystem* self) { return fn_7100132a10() ? 1.0f : 0.8f; }

// Sets one of two values the device layer reads, under its mutex, when it changes and the device
// layer allows it.
void fn_71001d2078(UnkGraphicsSystem* self, u64 value) {
    bool ok = fn_71001598c0();
    u64* target = &g_unk_716e554928;
    if (*target != value && ok) {
        fn_710006691c(&g_unk_716e595cb8);
        *target = value;
        fn_7100066920(&g_unk_716e595cb8);
    }
}

void fn_71001d20e0(UnkGraphicsSystem* self, u64 value) {
    bool ok = fn_71001598c0();
    u64* target = &g_unk_716e554930;
    if (*target != value && ok) {
        fn_710006691c(&g_unk_716e595cb8);
        *target = value;
        fn_7100066920(&g_unk_716e595cb8);
    }
}

// Sets scale `index` (0 or 1), clamped to [0, 1].
bool fn_71001d2dcc(UnkGraphicsSystem* self, u32 index, f32 value) {
    if (index <= 1) {
        self->scales[index].value = value <= 0.0f ? 0.0f : (value >= 1.0f ? 1.0f : value);
        return true;
    }
    return false;
}

// Sets (or, for the getter, reads) the value of the named vector with the given key (the entry past
// the end when there is none, as in the original).
template <bool Get, class Value>
static inline bool NamedVector(UnkGraphicsSystem* self, const u64* key, Value* value) {
    UnkGfxNamedVectors& t = self->named_vectors;
    u64 n = t.count;
    u64 i = n;
    for (u64 j = 0; j != n; ++j) {
        if (t.keys[j] == *key) {
            i = j;
            break;
        }
    }
    UnkGfxNamedVector* found = &t.values[i];
    if (!found)
        return false;
    if (Get)
        Assign(*const_cast<CVector4D*>(value), t.values[i].value);
    else
        Assign(t.values[i].value, *value);
    return true;
}

bool fn_71001d7024(UnkGraphicsSystem* self, const u64* key, const CVector4D* value) {
    return NamedVector<false>(self, key, value);
}

// The getter: copies the named vector's value out (fn_71001cec80).
bool fn_71001cec80(UnkGraphicsSystem* self, const u64* key, CVector4D* out) { return NamedVector<true>(self, key, out); }

// The display size closest to 16:9 (its index in `index`), stopping at the first one larger than
// 1280x720 once one was seen; false when there is none.
static inline bool FindDisplaySize(const u32* sizes, u32 n, s32* index) {
    bool found = false;
    f32 best = 3.4028235e+38f;
    for (u32 i = 0; i < n; ++i) {
        u32 width = sizes[i * 2];
        u32 height = sizes[i * 2 + 1];
        const bool eligible = !(found && width > 1280) || height <= 720;
        if (!eligible)
            break;
        f32 diff = __builtin_fabsf(1.7777778f - (f32)width / (f32)height);
        if (diff <= best || !found) {
            best = diff;
            *index = i;
        }
        found = true;
    }
    return found;
}

s32 fn_71001d2b8c(UnkGraphicsSystem* self) {
    u32 sizes[0x100];
    u32 n = fn_71001598d0(0x20, sizes);
    s32 index = 0;
    if (FindDisplaySize(sizes, n, &index))
        return index;
    return -1;
}

// Per-frame start: the viewport at the scaled display size, the counter at +0x317aa68 counted down
// while +0x3183668 is set, and the value at +0x3c eased towards the frame source's.
void fn_71001cc464(UnkGraphicsSystem* self) {
    f32 display_width = (f32)fn_7100132f80();
    s32 width = (s32)(g_unk_7101a1e75c.x * display_width);
    f32 display_height = (f32)fn_7100132f90();
    s32 height = (s32)(g_unk_7101a1e75c.x * display_height);
    fn_710015bd90(0, 0, width, height);
    fn_7100159910();
    fn_7100159bf0(0, 0);
    if (self->field_0x3183668 && self->field_0x317aa68)
        --self->field_0x317aa68;
    fn_710016eae4();
    UnkGfxFrameSource* source = g_unk_7101d47328;
    f32 value = self->field_0x3c;
    f32 target = source->field_0x2c;
    if (value > 0.0f) {
        f32 step;
        if (self->field_0x318367c) {
            step = 0.0f;
        } else {
            step = target - value;
            step = step > 0.0f ? step : 0.0f;
        }
        target = value + step * self->field_0x38;
    }
    self->field_0x3c = target;
}

// Per-frame end: the resolution scale follows the docked state, the device state is reset and
// the frame parity flips.
void fn_71001d4204(UnkGraphicsSystem* self) {
    bool docked = fn_7100132a10();
    if (docked != g_unk_716e595b70) {
        g_unk_716e595b70 = docked;
        f32 scale = docked ? 1.0f : 0.8f;
        g_unk_7101a1e75c.x = scale;
        g_unk_7101a1e75c.y = scale;
    }
    fn_710015bdc0(0, 0);
    self->field_0x3183672 = false;
    fn_7100159920();
    { base::global::CStrId id(g_unk_716e595b90); }
    if (g_unk_7101a1e60c) {
        fn_7100159c70();
        g_unk_7101a1e60c = false;
    }
    g_unk_7101a1dbcc = self->scales[0].field_0x10;
    g_unk_716e595b78 = 1 - g_unk_716e595b78;
}

// Rebuilds the list of display modes from the device.
void fn_71001d4320(UnkGraphicsSystem* self) {
    fn_7100159ac0();
    fn_710015be40(1);
    self->display_modes.count = 0;
    u32 n = fn_710015be00();
    for (u32 i = 0; i != n; ++i) {
        UnkGfxDisplayMode mode;
        if (fn_710015be10(i, &mode))
            self->display_modes.PushBack(CopyDisplayMode(mode));
    }
}

// Grows the named vectors' arrays to `capacity` entries (the values are moved, the keys copied).
void fn_71001d6c58(UnkGfxNamedVectors* self, u32 capacity) {
    if (self->capacity < capacity) {
        UnkGfxNamedVector* values =
            static_cast<UnkGfxNamedVector*>(self->allocator->Allocate((u64)capacity * sizeof(UnkGfxNamedVector), 8, self->flags));
        u64* keys = static_cast<u64*>(self->allocator->Allocate((u64)capacity * sizeof(u64), 8, self->flags));
        if (self->values) {
            UnkGfxNamedVector* src = self->values;
            UnkGfxNamedVector* dst = values;
            for (u32 i = 0; i < self->count; ++i, ++src, ++dst) {
                new (dst) UnkGfxNamedVector(static_cast<UnkGfxNamedVector&&>(*src));
                src->~UnkGfxNamedVector();
            }
            self->allocator->Free(self->values);
        }
        if (const u64* src = self->keys) {
            u64* dst = keys;
            for (u32 i = 0; i < self->count; ++i, ++src, ++dst)
                *dst = *src;
            self->allocator->Free(self->keys);
        }
        self->values = values;
        self->keys = keys;
        self->capacity = capacity;
    }
}

// Selects the overlay program and binds it (not decompiled yet).

// Drops the overlay program: the device's bindings are cleared (when it has any), then the program
// state and the program are forgotten.
static inline void ResetOverlayProgram(UnkGraphicsSystem* self) {
    if (fn_710015db80()) {
        BindProgramAndUniformBlocks(nullptr, 1, 1);
        reinterpret_cast<UnkGraphicsSystem_l1cc608*>(self)->SetLocations(UnkProgramUniforms_l1cc608());
    }
    self->field_0x317af68 = nullptr;
    self->field_0x317af70 = nullptr;
}

// Switches the overlay mode (2D drawing over the scene) on or off, or refreshes it when `refresh`
// is set: the render states for each mode, and on entry the overlay program and its uniforms.
void fn_71001cafa0(UnkGraphicsSystem* self, bool enable, bool refresh, s32 program_key) {
    bool was = self->field_0x3183667;
    if (was != enable || refresh) {
        self->field_0x3183667 = enable;
        if (enable) {
            if (self->field_0x317af78 != program_key)
                self->field_0x317af70 = nullptr;
            self->field_0x317af78 = program_key;
            self->field_0x3183650 = -1;
            fn_71001cc608(reinterpret_cast<UnkGraphicsSystem_l1cc608*>(self), fn_7100169be4(unk_710b372d68, g_unk_716e595bb8));
            fn_7100160810(0, 0, true);
            fn_7100160890(0, 0, true);
            fn_7100160ab0(0, 2, true);
            fn_7100160990(0, 2, true);
            fn_7100160d50(0, 0, true);
            fn_7100160bd0(0, 0.0f, true);
            fn_7100160e50(0, 0, 1);
            fn_7100160c90(0, 0.0f, true);
            fn_71001606f0(1, 0, true);
            fn_71001606f0(2, 0, true);
            fn_71001606f0(0, 1, true);
            fn_710015a3e0(1);
            fn_710015a760(0);
            fn_710015ab00(3);
            fn_710015a860(0);
            SetDepthCompareFunc(0);
            fn_710015aa20(0);
            fn_710015a0e0(1);
            fn_710015a260(1);
            if (self->field_0x317ae20) {
                const f32 values[4] = {0.0f, 0.0f, 1.0f, 1.0f};
                fn_710015e1f0(self->field_0x317af68, 0, self->field_0x317ae20, 4, values);
            }
            u64 location;
            if (fn_71001aa0b4(self->field_0x317af70, 1, 0x5a, &location)) {
                const f32 values[4] = {1.0f, 0.0f, 0.0f, 0.0f};
                fn_710015e1f0(self->field_0x317af68, 1, location, 4, values);
            }
            if (fn_71001aa0b4(self->field_0x317af70, 1, 0x5b, &location)) {
                const f32 values[4] = {1.0f, 1.0f / self->field_0x5c, 0.0f, 0.0f};
                fn_710015e1f0(self->field_0x317af68, 1, location, 4, values);
            }
            if (fn_71001aa0b4(self->field_0x317af70, 1, 0x74, &location)) {
                f32 value = self->field_0x3c;
                fn_710015e1f0(self->field_0x317af68, 1, location, 1, &value);
            }
            if (fn_71001aa0b4(self->field_0x317af70, 1, 0xd2, &location))
                fn_710015e1f0(self->field_0x317af68, 1, location, 4, g_unk_7101a1e710);
        } else {
            if (was != enable && !self->field_0x317af7c && self->field_0x317af70)
                ResetOverlayProgram(self);
            fn_7100160ab0(0, 0, true);
            fn_7100160990(0, 0, true);
            fn_7100160d50(0, 0, true);
            fn_7100160bd0(0, 0.0f, true);
            fn_7100160e50(0, 0, 1);
            fn_7100160c90(0, 0.0f, true);
            fn_71001606f0(0, 0, true);
            fn_71001606f0(1, 0, true);
            fn_71001606f0(2, 0, true);
            fn_710015a3e0(0);
            fn_710015a760(0);
            fn_710015ab00(3);
            fn_710015a860(1);
            SetDepthCompareFunc(5);
            fn_710015aa20(1);
            fn_710015a680(0);
            fn_710015a500(1, 0);
            fn_710015a0e0(1);
            fn_710015a260(1);
        }
    }
}

// The vtable (reached through the GOT) and the reserve of the vector at +0xb0.
// The device's capabilities (fn_71001598a0 sets all three).
struct UnkGfxCaps {
    bool field_0x0;
    bool field_0x1;
    bool field_0x2;
    u8 unk_0x3;
};
void fn_71001598a0(UnkGfxCaps* caps);

UnkGraphicsSystem::UnkGraphicsSystem() {
    UnkGfxCaps caps;
    caps.field_0x0 = false;
    caps.field_0x1 = false;
    caps.field_0x2 = false;
    caps.unk_0x3 = 0;
    fn_71001598a0(&caps);
    if (!caps.field_0x2) {
        field_0x318366c[2] = false;
        field_0x318366c[3] = false;
    }
    field_0x317adc8 = 0;
    for (u32 i = 0; i < 2; ++i)
        field_0x317ae08[i] = 0;
    for (u32 i = 0; i < 6; ++i) {
        field_0x317ae30[i] = 0;
        field_0x317ae60[i] = 0;
    }
    for (u32 i = 0; i < 2; ++i) {
        scales[i].field_0x4 = 0.0f;
        scales[i].field_0x8 = 0.0f;
        scales[i].field_0xc = 0.0f;
        scales[i].field_0x10 = 0x3f800000;
        scales[i].value = 1.0f;
    }
    field_0x31836b0 = 0.0f;
    field_0x31836b4[0] = 1.0f;
    field_0x31836b4[1] = 1.0f;
    field_0x31836b4[2] = 1.0f;
    field_0x31836b4[3] = 0.0f;
    for (u32 i = 0; i < 4; ++i)
        field_0x31836c4[i] = 0.0f;
    for (u32 i = 0; i < 2; ++i) {
        field_0x31836d4[i].x = 0.0f;
        field_0x31836d4[i].y = 0.0f;
        field_0x31836e4[i].x = 1.0f;
        field_0x31836e4[i].y = 1.0f;
    }
    field_0x31836f4[0] = 0.0f;
    field_0x31836f4[1] = 0.0f;
    field_0x31836fc = 0;
}

// Clang 9, the matching compiler, ignores the asm label on the constructor and emits its mangled symbol, so
// this alias gives the definition the address's name; a newer Clang (the port's) names it by its label.
#if defined(__clang__) && __clang_major__ <= 9
void fn_71001c8294(UnkGraphicsSystem* self) __attribute__((alias("_ZN17UnkGraphicsSystemC1Ev")));
#endif


// Resources: the registry's keys and references.
#include "base/UnkResKey.h"

// The resource if it is a render resource (msapi::res::CRenderRes), else null.
static inline base::core::CAsset* AsRenderRes(base::core::CAsset* res) {
    if (!res)
        return nullptr;
    const base::reflection::ReflectedObject* obj = reinterpret_cast<const base::reflection::ReflectedObject*>(res);
    return fn_710009d50c(obj->refl_GetDynamicClass(), fn_71001b122c()) ? res : nullptr;
}

// The unit's functions the set-up calls (not decompiled yet).
void fn_71001cab0c(UnkGraphicsSystem* self);
// As its definition (src/game/UnkTU259/fn_71001c9550.cpp) has it: its view of the camera state at +0x317aa20.
struct UnkGfxQ2_b0154;
void fn_71001c9550(UnkGfxQ2_b0154* self, bool full);

// Registers a texture under a name (a render resource only, else none).
static inline void RegisterTexture(UnkGraphicsSystem* self, const char* name, base::core::CAsset* texture) {
    base::global::CStrId id(name, true);
    fn_71001cae0c(reinterpret_cast<UnkAssetOwner_l1cae0c*>(self), &id, AsRenderRes(texture), nullptr);
}

// The device configuration fn_71001587f0 is handed (the definition in
// src/game_s7/fn_71001587f0.cpp reads none of it).
struct UnkGfxDeviceConfig {
    u32 width;
    u32 height;
    u64 field_0x8;
    u64 field_0x10;
    bool field_0x18;  // set when the display size had to be chosen
    bool field_0x19;
};

void* fn_71001cb410(UnkGfxSceneRegistry* manager, base::core::CAsset* model, u32 a);

extern "C" [[noreturn]] void __assert_fail(const char* expr, const char* file, int line, const char* func);

// Singletons the set-up creates on first use (through the GOT): the decal resource manager
// (src/base/spatial/UnkDecalProjector.cpp; 0x40c8 bytes) and the scene registry (0xb8 bytes).
struct UnkDecalResourceMgr;
void fn_71001d7548(UnkDecalResourceMgr* self);
void fn_710016999c(UnkRegistry_710014c790* self);
void fn_710016a414();
void fn_710019fe7c(UnkDecalResourceMgr* self);
void fn_710019c198(void* camera, bool half_pixel);  // src/engine/UnkScreenCorners.cpp
void fn_710016e75c();
void fn_710019a16c();
bool fn_71001587f0();
void fn_7100132f70(f32 scale, u32 width, u32 height, u32 render_width, u32 render_height);
void fn_71001c7d80(void* arg);  // the loading screen thread

// The render scale from the settings (g_unk_7101a1e75c is the resolution scale).
extern __attribute__((visibility("hidden"))) f32 g_unk_7101a1e758;
// The loading screen thread's state.
extern __attribute__((visibility("hidden"))) u8 g_unk_716e595ca8[];  // its event
extern __attribute__((visibility("hidden"))) u8 g_unk_716e595cd8[];  // its thread


// The set-up after construction (fn_7100150b70): the singletons, the device at the configured or
// best display size, the engine's default textures, the loading screen thread, the main camera,
// the overlay mode, the quad index buffer, the light proxy models and the resolution scale.
// NON_MATCHING(major): fails tools/equiv_test.py --any-kind (2026-12-04). Was minor: the same calls with the same arguments in the same order and the same
// stores; the blocks are laid out differently (the original puts the singletons' creation out of
// line and shares the destructor tails), the loading-thread statics are addressed one by one
// rather than off one base, the camera map's remainder is guarded against a zero modulus (where
// AArch64's udiv gives zero), and the original passes the device configuration to fn_71001587f0,
// which reads none of it.
void fn_71001c9718(UnkGraphicsSystem* self, UnkGfxSettings* settings, void* /*unused*/) {
    using base::global::CFilePathStrId;
    using base::global::CStrId;

    fn_710016a414();
    if (!g_unk_716e352450) {
        UnkDecalResourceMgr* p = static_cast<UnkDecalResourceMgr*>(AllocateObject(0x40c8, 0x3f));
        fn_71001d7548(p);
        g_unk_716e352450 = p;
    }
    if (!g_unk_716e34c2e0) {
        UnkGfxSceneRegistry* p = static_cast<UnkGfxSceneRegistry*>(AllocateObject(0xb8, 0x3f));
        fn_710019dcac(p);
        g_unk_716e34c2e0 = p;
    }
    if (!unk_710b372d68) {
        UnkRegistry_710014c790* p = static_cast<UnkRegistry_710014c790*>(AllocateObject(0x58, 0x3f));
        fn_710016999c(p);
        unk_710b372d68 = p;
    }
    fn_710019e088(static_cast<UnkGfxSceneRegistry*>(g_unk_716e34c2e0));

    UnkGfxDeviceConfig config;
    config.width = 1280;
    config.height = 720;
    config.field_0x8 = 0;
    config.field_0x10 = 0;
    config.field_0x18 = false;
    config.field_0x19 = true;
    if (settings) {
        config.width = settings->width;
        config.height = settings->height;
        config.field_0x18 = settings->field_0xc;
        config.field_0x19 = settings->field_0xe;
        g_unk_7101a1e758 = settings->field_0x8;
    }
    bool started = fn_71001587f0();
    if (!started) {
        // Fall back to the display size closest to 16:9, stopping at the first one larger than
        // 1280x720 once one was seen.
        config.field_0x18 = true;
        u32 sizes[0x100];
        u32 n = fn_71001598d0(0x20, sizes);
        if (n) {
            bool found = false;
            f32 best = 3.4028235e+38f;
            for (u64 i = 0; i != (u64)n * 2; i += 2) {
                u32 width = sizes[(u32)i];
                u32 height = sizes[(u32)i + 1];
                if (height > 720 && found && width > 1280)
                    break;
                f32 diff = __builtin_fabsf(1.7777778f - (f32)width / (f32)height);
                if (diff <= best || !found) {
                    best = diff;
                    found = true;
                    config.width = width;
                    config.height = height;
                }
            }
            if (found) {
                if (settings) {
                    settings->field_0xc = config.field_0x18;
                    settings->width = config.width;
                    settings->height = config.height;
                }
                started = fn_71001587f0();
            }
        }
    }
    if (started) {
        // The original reads the settings here without a null check.
        u32 width = config.width;
        u32 height = config.height;
        f32 scale = g_unk_7101a1e758;
        u32 shifted = height >> (settings->height_shift & 0x1f);
        f32 fwidth = (f32)width;
        f32 fshifted = (f32)shifted;
        u32 render_width;
        u32 render_height;
        if (fwidth * 0.6f <= fshifted) {
            render_width = width;
            render_height = (u32)(fwidth / scale);
        } else {
            render_width = (u32)(scale * fshifted);
            render_height = shifted;
        }
        fn_7100132f70(1.0f, width, height, render_width, render_height);
    }
    fn_71001cab0c(self);

    // The engine's default textures, registered by name.
    UnkResKey debug_key(g_unk_716e4540f8.name, CFilePathStrId("system/engine/textures/debug.bctex", true));
    UnkResRef debug = fn_71000ead80(g_unk_7101d472f8, &debug_key, 8, nullptr);
    RegisterTexture(self, "ERROR", debug.ptr);
    UnkResKey noise_key(g_unk_716e4540f8.name, CFilePathStrId("system/engine/textures/noise.bctex", true));
    UnkResRef noise = fn_71000ead80(g_unk_7101d472f8, &noise_key, 8, nullptr);
    RegisterTexture(self, "NOISE", noise.ptr);
    UnkResKey gray_key(g_unk_716e4540f8.name, CFilePathStrId("system/engine/textures/gray.bctex", true));
    UnkResRef gray = fn_71000ead80(g_unk_7101d472f8, &gray_key, 8, nullptr);
    RegisterTexture(self, "GRAY", gray.ptr);
    UnkResKey dirt_key(g_unk_716e4540f8.name, CFilePathStrId("system/engine/textures/dirt_mask.bctex", true));
    UnkResRef dirt = fn_71000ead80(g_unk_7101d472f8, &dirt_key, 8, nullptr);
    RegisterTexture(self, "DIRT_MASK", dirt.ptr);
    UnkResKey brdf_key(g_unk_716e4540f8.name, CFilePathStrId("system/engine/textures/brdf_lut.bctex", true));
    UnkResRef brdf = fn_71000ead80(g_unk_7101d472f8, &brdf_key, 8, nullptr);
    RegisterTexture(self, "BRDF_LUT", brdf.ptr);

    fn_7100159490(0, 0, config.width, config.height, 0.0f, 1.0f);
    if (fn_71001598c0()) {
        g_unk_716e595b68 = 1;
        fn_7100066674(g_unk_716e595ca8, true);
        fn_71000668f8(&g_unk_716e595cb8);
        fn_7100066744(g_unk_716e595cd8, "LoadingScreenThread", fn_71001c7d80, 0, 0, nullptr);
        fn_7100066828(g_unk_716e595cd8, 0);
    }

    // The main camera, added to the camera manager's map.
    base::input::UnkPooledChainedMap& cameras = static_cast<UnkGfxSceneRegistry*>(g_unk_716e34c2e0)->map;
    void* camera = AllocateObject(0x188, 0x37);
    fn_710019bd2c(camera);
    if (camera) {
        void** bucket;
        if (cameras.buckets.count == 0) {
            bucket = nullptr;
        } else {
            // The remainder as AArch64 computes it (a zero modulus leaves the key).
            u32 key = (u32)(u64)camera;
            u32 modulus = cameras.buckets.capacity;
            u32 index = modulus ? key % modulus : key;
            if (cameras.buckets.count <= index)
                __assert_fail("i < m_iSize", "..\\Base/global/RntVector.h", 0x15b, "operator[]");
            bucket = &cameras.buckets.data[index];
        }
        auto* head = static_cast<UnkGfxCameraNode*>(*bucket);
        auto* node = static_cast<UnkGfxCameraNode*>(cameras.alloc->Allocate(sizeof(UnkGfxCameraNode), 8, cameras.flags));
        if (node) {
            node->key = camera;
            node->value = camera;
            node->chain = nullptr;
            node->next = nullptr;
            node->prev = nullptr;
        }
        node->chain = head;
        *bucket = node;
        auto* last = static_cast<UnkGfxCameraNode*>(cameras.last);
        if (!cameras.first) {
            cameras.first = node;
        } else if (last) {
            node->prev = last;
            last->next = node;
        }
        cameras.last = node;
        ++cameras.size;
    }
    self->field_0x317aa20 = camera;
    fn_710019c198(camera, false);
    fn_71001c9550(reinterpret_cast<UnkGfxQ2_b0154*>(self), settings ? settings->height_shift != 0 : false);
    fn_71001cafa0(self, false, true, 0);

    // Indices for quads: 0, 1, 2, 0, 2, 3 for each four vertices.
    base::IAllocator* allocator = GetDefaultAllocator();
    u16* indices = static_cast<u16*>(allocator->Allocate((u64)self->field_0x317af48 * sizeof(u16), 8, 8));
    u32 count = self->field_0x317af48;
    self->field_0x317af50 = indices;
    if (count >= 6) {
        for (u64 i = 0; i < count / 6; ++i) {
            s32 j = (s32)(i * 6);
            u16 v = (u16)(i << 2);
            self->field_0x317af50[j] = v;
            self->field_0x317af50[j + 1] = v | 1;
            self->field_0x317af50[j + 2] = v | 2;
            self->field_0x317af50[j + 3] = v;
            self->field_0x317af50[j + 4] = v | 2;
            self->field_0x317af50[j + 5] = v | 3;
        }
    }
    fn_710019fe7c(g_unk_716e352450);

    // The light proxy models.
    self->light_proxies[0] = nullptr;
    UnkResKey omni_key(g_unk_716e453ff8.name, CFilePathStrId("system/engine/models/lightsproxy/omni.bcmdl", true));
    UnkResRef omni = fn_71000ead80(g_unk_7101d472f8, &omni_key, 8, nullptr);
    UnkGfxSceneRegistry* manager = static_cast<UnkGfxSceneRegistry*>(g_unk_716e34c2e0);
    self->light_proxies[0] = fn_71001cb410(manager, AsRenderRes(omni.ptr), 0x1e);
    self->light_proxies[1] = nullptr;
    UnkResKey spot_key(g_unk_716e453ff8.name, CFilePathStrId("system/engine/models/lightsproxy/spot.bcmdl", true));
    UnkResRef spot = fn_71000ead80(g_unk_7101d472f8, &spot_key, 8, nullptr);
    manager = static_cast<UnkGfxSceneRegistry*>(g_unk_716e34c2e0);
    self->light_proxies[1] = fn_71001cb410(manager, AsRenderRes(spot.ptr), 0x1e);
    self->light_proxies[2] = nullptr;
    UnkResKey segment_key(g_unk_716e453ff8.name,
                          CFilePathStrId("system/engine/models/lightsproxy/segment.bcmdl", true));
    UnkResRef segment = fn_71000ead80(g_unk_7101d472f8, &segment_key, 8, nullptr);
    manager = static_cast<UnkGfxSceneRegistry*>(g_unk_716e34c2e0);
    self->light_proxies[2] = fn_71001cb410(manager, AsRenderRes(segment.ptr), 0x1e);

    // The resolution scale: 1 docked, else the display's size relative to 1280.
    if (fn_7100132a10()) {
        g_unk_7101a1e75c.x = 1.0f;
        g_unk_7101a1e75c.y = 1.0f;
    } else {
        g_unk_7101a1e75c.y = 1280.0f / (f32)fn_7100132fc0();
        g_unk_7101a1e75c.x = 1280.0f / (f32)fn_7100132fc0();
    }
    fn_710016e75c();
    fn_710019a16c();
}

// The draw modes (fn_71001cb604).
// The location of the uniform named `name` of a program's stage, 0 when it has none.
// Sets `count` matrices of a uniform at `location` of a program state.
struct UnkGfx_l1ccdd8;  // the graphics system's layout in game/UnkTU259/fn_71001ccdd8.cpp
struct UnkPassSystem_l1cd3a0;
void fn_71001cd3a0(UnkPassSystem_l1cd3a0* self);
// The draw modes' program keys.
extern __attribute__((visibility("hidden"))) u64 g_unk_716e595ba0[2];
extern __attribute__((visibility("hidden"))) u8 g_unk_716e595bd0[];
extern __attribute__((visibility("hidden"))) u8 g_unk_716e595be8[];
extern __attribute__((visibility("hidden"))) u8 g_unk_716e595c10[];

// A light of the four at +0xd8 (their count at +0xf8): a position at +0x38 and a colour at +0x7c.
struct UnkGfxLight {
    u8 unk_0x0[0x38];
    f32 position[3];  // 0x38
    u8 unk_0x44[0x38];
    f32 color[4];  // 0x7c
};

// Sets a four-float uniform of the program's stage 1.
static inline void SetMaterialUniform(UnkGraphicsSystem* self, u32 index, const CVector4D& value) {
    void* program = self->field_0x317af70;
    u64 location;
    if (fn_71001aa0b4(program, 1, fn_7100167cc0(index), &location)) {
        const f32 values[4] = {value.x, value.y, value.z, value.w};
        fn_710015e1f0(self->field_0x317af68, 1, location, 4, values);
    }
}

// Scales a view matrix.
static inline void ScaleView(base::math::Matrix44* view, f32 x, f32 y, f32 z) {
    base::math::CopyMatrix(view, fn_71000127c8(fn_7100079138(x, y, z), *view));
}

// Sets the draw mode: the program, render states and uniforms of each mode. `a`, `b`, `c` and `d`
// are uniform values some modes take (5 and 8: `a` and `b`; 8: the first float of `c` and `d`).
void fn_71001cb604(UnkGraphicsSystem* self, u32 mode, const f32* a, const f32* b, const f32* c, const f32* d) {
    u16* flags = reinterpret_cast<u16*>(&self->field_0x318366a);
    self->field_0x317a99c = mode;
    switch (mode) {
    case 1:
        if (!self->field_0x317af7c && self->field_0x317af70)
            ResetOverlayProgram(self);
        fn_710015a0e0(1);
        fn_710015a260(1);
        fn_710015ab00(3);
        fn_710015a7d0(0);
        fn_710015aa80(0);
        *flags = 0x101;
        self->field_0x317af7c = false;
        fn_71001ccdd8(reinterpret_cast<UnkGfx_l1ccdd8*>(self));
        break;
    case 2:
    case 3:
    case 4:
    case 5: {
        const u64* key;
        if (mode == 2 || mode == 3)
            key = &g_unk_716e595ba0[0];
        else
            key = &g_unk_716e595ba0[1];
        fn_71001cc608(reinterpret_cast<UnkGraphicsSystem_l1cc608*>(self), fn_7100169be4(unk_710b372d68, key));
        fn_710015a0e0(0);
        fn_710015a260(0);
        fn_710015a3e0(0);
        fn_710015a860(1);
        fn_710015aa20(1);
        fn_710015a760(0);
        SetDepthCompareFunc(4);
        SetGraphicsSlotPointer(0, nullptr, true);
        SetGraphicsSlotPointer(1, nullptr, true);
        SetGraphicsSlotPointer(2, nullptr, true);
        SetGraphicsSlotPointer(3, nullptr, true);
        fn_71001606f0(0, 0, true);
        fn_71001606f0(1, 0, true);
        fn_71001606f0(2, 0, true);
        fn_71001606f0(3, 0, true);
        fn_710015ab00(mode == 2 ? 3 : 2);
        fn_710015aa80(0);
        *flags = 0;
        self->field_0x317af7c = false;
        if (mode == 5) {
            u64 location;
            if (a && fn_71001aa0b4(self->field_0x317af70, 0, 0xe0, &location))
                fn_710015e1f0(self->field_0x317af68, 0, location, 1, a);
            if (b && fn_71001aa0b4(self->field_0x317af70, 0, 0xe1, &location))
                fn_710015e1f0(self->field_0x317af68, 0, location, 1, b);
        }
        break;
    }
    case 6:
        fn_710015ab00(3);
        fn_710015a0e0(0);
        fn_710015a260(0);
        fn_710015a3e0(0);
        fn_710015a860(1);
        fn_710015aa20(1);
        fn_710015a760(0);
        SetDepthCompareFunc(4);
        SetGraphicsSlotPointer(0, nullptr, true);
        SetGraphicsSlotPointer(1, nullptr, true);
        SetGraphicsSlotPointer(2, nullptr, true);
        fn_71001606f0(0, 0, true);
        fn_71001606f0(1, 0, true);
        fn_71001606f0(2, 0, true);
        fn_710015ab00(3);
        fn_710015aa80(0);
        *flags = 0x101;
        self->field_0x317af7c = false;
        break;
    case 7:
        fn_71001cc608(reinterpret_cast<UnkGraphicsSystem_l1cc608*>(self), fn_7100169be4(unk_710b372d68, g_unk_716e595bd0));
        fn_710015ab00(2);
        fn_710015aa80(0);
        fn_710015a0e0(1);
        fn_710015a260(1);
        fn_710015a3e0(0);
        fn_710015a860(1);
        fn_710015aa20(1);
        fn_710015a760(0);
        SetDepthCompareFunc(4);
        SetGraphicsSlotPointer(0, nullptr, true);
        SetGraphicsSlotPointer(1, nullptr, true);
        SetGraphicsSlotPointer(2, nullptr, true);
        fn_71001606f0(0, 0, true);
        fn_71001606f0(1, 0, true);
        fn_71001606f0(2, 0, true);
        *flags = 1;
        self->field_0x317af7c = false;
        break;
    case 8: {
        fn_71001cc608(reinterpret_cast<UnkGraphicsSystem_l1cc608*>(self), fn_7100169be4(unk_710b372d68, g_unk_716e595be8));
        u64 location;
        if (fn_71001aa0b4(self->field_0x317af70, 1, 0xe0, &location))
            fn_710015e1f0(self->field_0x317af68, 1, location, 1, a);
        if (fn_71001aa0b4(self->field_0x317af70, 1, 0xe1, &location))
            fn_710015e1f0(self->field_0x317af68, 1, location, 1, b);
        if (fn_71001aa0b4(self->field_0x317af70, 1, 0x59, &location))
            fn_710015e1f0(self->field_0x317af68, 1, location, 4, d);
        if (self->field_0x317ae20) {
            const f32 scale = *c;
            const f32 values[4] = {0.0f, 0.0f, scale, scale};
            fn_710015e1f0(self->field_0x317af68, 0, self->field_0x317ae20, 4, values);
        }
        fn_710015ab00(4);
        fn_710015aa80(0);
        fn_710015a0e0(1);
        fn_710015a260(0);
        fn_710015a3e0(0);
        fn_710015a860(0);
        fn_710015aa20(0);
        fn_710015a760(0);
        SetGraphicsSlotPointer(0, nullptr, true);
        SetGraphicsSlotPointer(1, nullptr, true);
        SetGraphicsSlotPointer(2, nullptr, true);
        fn_71001606f0(0, 1, true);
        fn_71001606f0(1, 0, true);
        fn_71001606f0(2, 0, true);
        *flags = 0;
        self->field_0x317af7c = false;
        // The camera's view, scaled vertically by the display's aspect correction (and flipped
        // when the device asks for it).
        UnkGfxCamera* camera = static_cast<UnkGfxCamera*>(self->field_0x317aa20);
        base::math::Matrix44 view;
        for (u32 i = 0; i < 16; ++i)
            view.m[i] = 0.0f;
        view.m[0] = view.m[5] = view.m[10] = view.m[15] = 1.0f;
        ScaleView(&view, 1.0f, fn_7100132fb0(), 1.0f);
        if (fn_710015c460() == 1)
            view.m[5] = -view.m[5];
        fn_710019c474(self->field_0x317aa20, &view);
        fn_7100161800(camera->field_0x68[camera->field_0x78]);
        fn_7100154420(camera->field_0x80);
        // +0x317ae18 is the last of the four words at +0x317ae00: a matrix uniform's buffer.
        if (self->field_0x317ae18) {
            base::math::Matrix44 projection;
            base::math::CopyMatrix(&projection, camera->projection);
            fn_710015bf40(&projection, fn_7100132fa0());
            fn_710015e4b0(self->field_0x317af68, 0, self->field_0x317ae18, 4, 1, &projection, 1);
        }
        break;
    }
    case 9: {
        fn_71001cc608(reinterpret_cast<UnkGraphicsSystem_l1cc608*>(self), fn_7100169be4(unk_710b372d68, g_unk_716e595bf8));
        fn_710015aa80(1);
        SetDepthCompareFunc(5);
        fn_710015a0e0(1);
        fn_710015a260(1);
        fn_710015ab00(3);
        fn_710015a7d0(0);
        SetMaterialUniform(self, 0, CVector4D{1.0f, 1.0f, 1.0f, 1.0f});
        *flags = 0;
        self->field_0x317af7c = false;
        break;
    }
    case 10: {
        fn_71001cc608(reinterpret_cast<UnkGraphicsSystem_l1cc608*>(self), fn_7100169be4(unk_710b372d68, g_unk_716e595bf8));
        fn_710015aa80(1);
        SetDepthCompareFunc(5);
        fn_710015a0e0(1);
        fn_710015a260(1);
        fn_710015ab00(4);
        fn_710015a7d0(0);
        SetMaterialUniform(self, 0, CVector4D{0.5f, 0.5f, 0.5f, 1.0f});
        *flags = 0;
        break;
    }
    case 12: {
        fn_71001cc608(reinterpret_cast<UnkGraphicsSystem_l1cc608*>(self), fn_7100169be4(unk_710b372d68, g_unk_716e595c10));
        fn_710015aa80(0);
        SetDepthCompareFunc(5);
        fn_710015a860(1);
        fn_710015aa20(0);
        fn_710015a0e0(1);
        fn_710015a260(1);
        fn_710015ab00(3);
        fn_710015a7d0(0);
        fn_710015a3e0(0);
        // The four lights' positions and colours (zero for the missing ones).
        UnkGfxLight** lights = reinterpret_cast<UnkGfxLight**>(self->unk_0xd8);
        for (u32 i = 0; i < 4; ++i) {
            f32 position[4] = {0.0f, 0.0f, 0.0f, 0.0f};
            f32 color[4] = {0.0f, 0.0f, 0.0f, 0.0f};
            if (self->field_0xf8 > i) {
                UnkGfxLight* light = lights[i];
                position[0] = light->position[0];
                position[1] = light->position[1];
                position[2] = light->position[2];
                color[0] = light->color[0];
                color[1] = light->color[1];
                color[2] = light->color[2];
                color[3] = light->color[3];
            }
            u64 location;
            if (fn_71001aa0b4(self->field_0x317af70, 1, 0xff + i * 2, &location))
                fn_710015e1f0(self->field_0x317af68, 1, location, 4, position);
            if (fn_71001aa0b4(self->field_0x317af70, 1, 0x100 + i * 2, &location))
                fn_710015e1f0(self->field_0x317af68, 1, location, 4, color);
        }
        fn_71001cd3a0(reinterpret_cast<UnkPassSystem_l1cd3a0*>(self));
        // The named vectors, by name.
        UnkGfxNamedVectors& t = self->named_vectors;
        for (UnkGfxNamedVector* v = t.values; v != t.values + t.count; ++v) {
            if (v->name.data != &g_string_pool->empty) {
                u64 named;
                fn_71001aa0cc(self->field_0x317af70, 1, &v->name, &named);
                if (named)
                    fn_710015e1f0(self->field_0x317af68, 1, named, 4, &v->value.x);
            }
        }
        f32 value = self->field_0x3c;
        u64 location;
        if (fn_71001aa0b4(self->field_0x317af70, 1, 0x74, &location))
            fn_710015e1f0(self->field_0x317af68, 1, location, 1, &value);
        *flags = 0;
        self->field_0x317af7c = false;
        break;
    }
    default:
        if (!self->field_0x317af7c && self->field_0x317af70)
            ResetOverlayProgram(self);
        fn_710015a0e0(1);
        fn_710015a260(1);
        fn_710015ab00(3);
        fn_710015a7d0(0);
        fn_710015aa80(0);
        *flags = 0x101;
        self->field_0x317af7c = false;
        break;
    }
    fn_710015b160();
}

struct UnkGfxPairMap {
    u8 pad_0x0[0x3183628];
    UnkGfxPairEntry* values;
    base::global::CStrId* keys;
    u32 count;
};

// The second word of the entry `key` names, or null.
void* fn_71001d086c(UnkGraphicsSystem* self, const base::global::CStrId* key) {
    UnkGfxPairMap* map = reinterpret_cast<UnkGfxPairMap*>(self);
    UnkGfxPairEntry* slot = UnkParallelFindSlot(map, *key);
    return slot != &map->values[map->count] ? slot->second : nullptr;
}
