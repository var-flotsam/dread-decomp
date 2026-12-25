// Unit 210 (no known name): a particle emitter's constructor: builds its particle buffers from the definition, its
// drawable, the list of free particle indices and the four corners of a particle's quad.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkBillboardDrawable.h"
#include "game/UnkTU208.h"
#include "game/UnkTU221.h"
#include "types.h"

extern "C" f32 sqrtf(f32 x);

using base::math::Matrix44;
using base::math::Vector3;

// The emitter's vtable and its buffers' (each + 0x10).
extern char g_unk_7101a1dbd0[];
extern char g_unk_7101a1dbf0[];
extern char g_unk_7101a1dc10[];
extern char g_unk_7101a1dc30[];
extern char g_unk_7101a1dc50[];
extern Matrix44 g_unk_716e34c3e0;  // where an emitter that follows nothing stands

char* fn_710016f13c(char* p0, char* p1);

struct UnkVec2_l16eba0 {
    f32 x, y;

    UnkVec2_l16eba0(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkVec2_l16eba0(const UnkVec2_l16eba0& o) : x(o.x), y(o.y) {}
    UnkVec2_l16eba0& operator=(const UnkVec2_l16eba0& o) {
        x = o.x;
        y = o.y;
        return *this;
    }
};

struct UnkEmitterDef_l190178 {
    bool in_place;  // 0x0: stands still instead of following the system
    u8 pad_0x1[0x3];
    u32 capacity;                // 0x4
    u32 mode;                    // 0x8
    UnkVec2_l16eba0 pivot;       // 0xc
    f32 lifetime;                // 0x14
    Vector3 field_0x18;          // 0x18
    Vector3 field_0x24;          // 0x24
    Vector3 field_0x30;          // 0x30
    Vector3 field_0x3c;          // 0x3c
    Vector3 spin;                // 0x48
    Vector3 field_0x54;          // 0x54
    f32 field_0x60;              // 0x60
    UnkVec2_l16eba0 field_0x64;  // 0x64
    f32 field_0x6c;              // 0x6c
    UnkVec2_l16eba0 field_0x70;  // 0x70
};
static_assert(sizeof(UnkEmitterDef_l190178) == 0x78, "UnkEmitterDef_l190178 layout");

// A particle's entry in a buffer of vectors, zeroed.
struct UnkVectorEntry_l16eba0 {
    u32 words[3] = {};
};

// One value per particle, or `value` for all of them while there is no array.
template <typename T, typename Entry, char* Vtable>
struct UnkBuffer_l16eba0 {
    void* vtable;
    void* owner;    // 0x8
    T value;        // 0x10
    Entry* values;  // after the value

    UnkBuffer_l16eba0(void* owner_, const T& value_)
        : vtable(Vtable + 0x10), owner(owner_), value(value_), values(nullptr) {}

    // Makes room for the owner's particles.
    void Allocate() {
        if (values)
            return;
        const u32 count = fn_710016bad0(owner);
        values = static_cast<Entry*>(AllocateArray(static_cast<u64>(count) * sizeof(Entry), 0x1a));
    }
    void AllocateZeroed() {
        if (values)
            return;
        const u32 count = fn_710016bad0(owner);
        Entry* entries = static_cast<Entry*>(AllocateArray(static_cast<u64>(count) * sizeof(Entry), 0x1a));
        if (count) {
            Entry* entry = entries;
            do {
                new (entry) Entry;
                ++entry;
            } while (entry != entries + count);
        }
        values = entries;
    }
};

using UnkPlaneBuffer_l16eba0 = UnkBuffer_l16eba0<UnkVec2_l16eba0, UnkVec2_l16eba0, g_unk_7101a1dbf0>;
using UnkScalarBuffer_l16eba0 = UnkBuffer_l16eba0<f32, f32, g_unk_7101a1dc10>;
using UnkVectorBuffer_l16eba0 = UnkBuffer_l16eba0<Vector3, UnkVectorEntry_l16eba0, g_unk_7101a1dc30>;
using UnkPairBuffer_l16eba0 = UnkBuffer_l16eba0<UnkVec2_l16eba0, UnkVec2_l16eba0, g_unk_7101a1dc50>;
static_assert(sizeof(UnkScalarBuffer_l16eba0) == 0x20 && sizeof(UnkVectorBuffer_l16eba0) == 0x28, "layout");

struct UnkChildList_l16eba0 {
    void** items = nullptr;
    u32 capacity = 0;  // 0x8
    u32 count = 0;     // 0xc
};

// A matrix that starts as the identity.
struct UnkPlacement_l16eba0 {
    f32 m[16] = {};

    UnkPlacement_l16eba0() { m[0] = m[5] = m[10] = m[15] = 1.0f; }
};

// The emitter's own drawable, with one entry (UnkBillboardDrawable).
struct UnkOwnDrawable_l16eba0 {
    void* field_0x0;
    void* field_0x8;
    u8 pad_0x10[0x118];

    UnkOwnDrawable_l16eba0() { fn_710019a4e8(Get(), 1, 1); }

    UnkBillboardDrawable* Get() { return reinterpret_cast<UnkBillboardDrawable*>(this); }
};
static_assert(sizeof(UnkOwnDrawable_l16eba0) == sizeof(UnkBillboardDrawable), "UnkOwnDrawable_l16eba0 layout");

struct UnkCorner_l16eba0 {
    f32 x = 0.0f;
    f32 y = 0.0f;
};

struct UnkEmitter_l16eba0 {
    void* vtable;
    UnkPlaneBuffer_l16eba0 field_0x8;
    UnkScalarBuffer_l16eba0 start_times;  // 0x28
    UnkScalarBuffer_l16eba0 lifetimes;    // 0x48
    UnkVectorBuffer_l16eba0 field_0x68;
    UnkVectorBuffer_l16eba0 field_0x90;
    UnkVectorBuffer_l16eba0 field_0xb8;
    UnkVectorBuffer_l16eba0 field_0xe0;
    UnkVectorBuffer_l16eba0 spin;  // 0x108
    UnkVectorBuffer_l16eba0 field_0x130;
    UnkScalarBuffer_l16eba0 field_0x158;
    UnkPairBuffer_l16eba0 field_0x178;
    UnkScalarBuffer_l16eba0 field_0x198;
    UnkPairBuffer_l16eba0 field_0x1b8;
    UnkVectorBuffer_l16eba0 field_0x1d8;
    UnkChildList_l16eba0 tracks;    // 0x200
    UnkChildList_l16eba0 children;  // 0x210
    UnkOwnDrawable_l16eba0 drawable;  // 0x220
    u32 field_0x348 = 1;
    UnkCorner_l16eba0 corners[4];  // 0x34c
    f32 field_0x36c = 0.0f;
    f32 time = 0.0f;               // 0x370
    Vector3 scale;                 // 0x374
    u32 mode;                      // 0x380
    UnkVec2_l16eba0 pivot;         // 0x384
    u32 capacity = 0;              // 0x38c
    u32 count = 0;                 // 0x390
    u32* indices = nullptr;        // 0x398: the particles in use first
    void* field_0x3a0;             // 0x3a0
    void* field_0x3a8;             // 0x3a8
    UnkPlacement_l16eba0 placement;  // 0x3b0
    UnkPlacement_l16eba0 basis;      // 0x3f0
    u32 field_0x430 = 0;
    u32 field_0x434 = 0;
    bool has_mode;  // 0x438
    bool is_mode2;  // 0x439
    bool in_place;  // 0x43a
    bool dirty;     // 0x43b

    UnkEmitter_l16eba0(const UnkEmitterDef_l190178* def, const Matrix44* parent);

    const Matrix44* Parent(const Matrix44* parent) const { return in_place ? &g_unk_716e34c3e0 : parent; }
};
static_assert(__builtin_offsetof(UnkEmitter_l16eba0, drawable) == 0x220, "UnkEmitter_l16eba0 layout");
static_assert(__builtin_offsetof(UnkEmitter_l16eba0, dirty) == 0x43b, "UnkEmitter_l16eba0 layout");

UnkEmitter_l16eba0::UnkEmitter_l16eba0(const UnkEmitterDef_l190178* def, const Matrix44* parent)
    : vtable(g_unk_7101a1dbd0 + 0x10),
      field_0x8(this, UnkVec2_l16eba0(0.0f, 0.0f)),
      start_times(this, 0.0f),
      lifetimes(this, def->lifetime),
      field_0x68(this, def->field_0x18),
      field_0x90(this, def->field_0x24),
      field_0xb8(this, def->field_0x30),
      field_0xe0(this, def->field_0x3c),
      spin(this, def->spin),
      field_0x130(this, def->field_0x54),
      field_0x158(this, def->field_0x60),
      field_0x178(this, def->field_0x64),
      field_0x198(this, def->field_0x6c),
      field_0x1b8(this, def->field_0x70),
      field_0x1d8(this, Vector3(0.0f, 0.0f, 0.0f)),
      scale(1.0f, 1.0f, 1.0f),
      mode(def->mode),
      pivot(def->pivot),
      has_mode(mode != 0),
      is_mode2(mode == 2),
      in_place(def->in_place),
      dirty(false) {
    capacity = def->capacity < 1000 ? def->capacity : 1000;
    indices = static_cast<u32*>(GetDefaultAllocator()->Allocate(static_cast<u64>(capacity) * sizeof(u32), 8, 0x1a));
    fn_710019b184(drawable.Get(), 0, 0, Parent(parent));
    drawable.field_0x8 = nullptr;
    fn_710016f13c(reinterpret_cast<char*>(this), reinterpret_cast<char*>(const_cast<Matrix44*>(Parent(parent))));
    for (u32 i = 0; i < capacity; ++i)
        indices[i] = i;
    field_0x3a8 = nullptr;
    field_0x3a0 = nullptr;

    start_times.Allocate();
    field_0x68.AllocateZeroed();
    field_0x1d8.AllocateZeroed();
    field_0x8.Allocate();
    if (sqrtf(spin.value.x * spin.value.x + spin.value.y * spin.value.y + spin.value.z * spin.value.z) > 0.0f)
        spin.AllocateZeroed();

    corners[0].x = 1.0f - pivot.x;
    corners[0].y = 1.0f - pivot.y;
    corners[1].x = -1.0f - pivot.x;
    corners[1].y = 1.0f - pivot.y;
    corners[2].x = 1.0f - pivot.x;
    corners[2].y = -1.0f - pivot.y;
    corners[3].x = -1.0f - pivot.x;
    corners[3].y = -1.0f - pivot.y;
}

// The constructor under its address's name.
void fn_710016eba0(UnkEmitter_l16eba0* self, const UnkEmitterDef_l190178* def, const Matrix44* parent)
    __attribute__((alias("_ZN18UnkEmitter_l16eba0C1EPK21UnkEmitterDef_l190178PKN4base4math8Matrix44E")));
