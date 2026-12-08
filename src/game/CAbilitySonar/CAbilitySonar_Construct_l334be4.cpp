// CAbilitySonar's unit (tools/tu_map.py unit 434): the sonar's constructor. After CAbility's it clears the
// models and the target list, builds its strings and id records and copies two values from its tunable.
// Names and layouts are placeholders.
#include <new>

#include "base/UnkNamedRegistry.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CAbility.h"
#include "game/CAbilitySonar.h"
#include "types.h"

using base::global::CRntVector;
using base::global::StringPool;
using base::global::StringPoolEntry;

struct UnkGhostAuraBase_b0040;


// The sonar's tunable values.
struct UnkSonarTunable_l334be4 {
    u8 pad_0x0[0x24];
    u32 field_0x24;
    u8 pad_0x28[0x60 - 0x28];
    u32 field_0x60;
};
extern UnkSonarTunable_l334be4 g_unk_71726b0c48;

// A string id copied from a global id, its count incremented unless it is the pool's empty string.
struct UnkSonarId_l334be4 {
    StringPoolEntry* data;

    UnkSonarId_l334be4(const base::global::StrIdBase& other, StringPool* const& pool) : data(other.data) {
        if (&pool->empty != data)
            ++data->ref_count;
    }
    UnkSonarId_l334be4(const base::global::FilePathStrIdBase& other, StringPool* const& pool)
        : data(other.data) {
        if (&pool->empty != data)
            ++data->ref_count;
    }
};

// A name and a file path, both empty, and a cleared word.
struct UnkSonarRecord_l334be4 {
    UnkSonarId_l334be4 name;
    UnkSonarId_l334be4 path;
    u64 field_0x10;

    UnkSonarRecord_l334be4()
        : name(base::global::CStrId::Empty(), g_string_pool), path(g_empty_file_path_id, g_file_path_pool),
          field_0x10(0) {}
};

// The targets the sonar found (allocation flags 0xf), cleared.
struct UnkSonarTargets_l334be4 {
    CRntVector<void*> list{0xf};
};

struct UnkAbilitySonar_l334be4 {
    void** vtable;
    u8 pad_0x8[0xd0 - 0x8];
    u32 field_0xd0;
    u32 field_0xd4;
    u8 pad_0xd8[0xde - 0xd8];
    bool field_0xde;
    u8 pad_0xdf[0x390 - 0xdf];
    void* model_0x390;
    void* model_0x398;
    UnkSonarTargets_l334be4 targets;  // 0x3a0
    f32 field_0x3c8;
    u32 field_0x3cc;
    u32 field_0x3d0;
    u32 pulse_count;  // 0x3d4
    u8 pad_0x3d8[0x4d8 - 0x3d8];
    u32 hit_count;  // 0x4d8
    u8 pad_0x4dc[0x6dc - 0x4dc];
    bool field_0x6dc;
    u64 field_0x6e0;
    u64 field_0x6e8;
    u8 pad_0x6f0[0x6f8 - 0x6f0];
    base::global::CRntString string_0x6f8;
    base::global::CRntString string_0x728;
    bool field_0x758;
    UnkSonarRecord_l334be4 records[2];  // 0x760
    u64 field_0x790;
    s64 field_0x798;
    u64 field_0x7a0;
    s64 field_0x7a8;
};
static_assert(__builtin_offsetof(UnkAbilitySonar_l334be4, targets) == 0x3a0, "layout");
static_assert(__builtin_offsetof(UnkAbilitySonar_l334be4, field_0x3c8) == 0x3c8, "layout");
static_assert(__builtin_offsetof(UnkAbilitySonar_l334be4, string_0x6f8) == 0x6f8, "layout");
static_assert(__builtin_offsetof(UnkAbilitySonar_l334be4, records) == 0x760, "layout");
static_assert(__builtin_offsetof(UnkAbilitySonar_l334be4, field_0x7a8) == 0x7a8, "layout");

void fn_7100334be4(UnkAbilitySonar_l334be4* self) {
    fn_71002f8414(reinterpret_cast<UnkGhostAuraBase_b0040*>(self));
    self->vtable = &g_unk_7101a235c0[2];
    self->model_0x390 = nullptr;
    self->model_0x398 = nullptr;
    new (&self->targets) UnkSonarTargets_l334be4();
    self->field_0x3c8 = 1.3f;
    self->field_0x3cc = 0;
    self->field_0x3d0 = 0;
    self->pulse_count = 0;
    self->hit_count = 0;
    self->field_0x6dc = false;
    self->field_0x6e0 = 0;
    self->field_0x6e8 = 0;
    CRntString_ConstructFromCString(reinterpret_cast<base::UnkNamedEntry*>(&self->string_0x6f8), g_empty_text);
    CRntString_ConstructFromCString(reinterpret_cast<base::UnkNamedEntry*>(&self->string_0x728), g_empty_text);
    self->field_0x758 = false;
    new (&self->records[0]) UnkSonarRecord_l334be4();
    new (&self->records[1]) UnkSonarRecord_l334be4();
    self->field_0x790 = 0;
    self->field_0x798 = -1;
    self->field_0x7a0 = 0;
    self->field_0x7a8 = -1;
    self->field_0xd0 = g_unk_71726b0c48.field_0x24;
    self->field_0xd4 = g_unk_71726b0c48.field_0x60;
    self->field_0xde = false;
}
