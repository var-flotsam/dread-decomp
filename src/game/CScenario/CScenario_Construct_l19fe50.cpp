// CScenario unit (unit 2735 of tools/tu_map.py): the scenario's constructor. It builds the members, appends the ids
// "entities", "sounds" and "lights" to the vector at +0x278, and fills the two area-name tables (AreaNames_ and
// TERM_AREANAME_ ids by scenario) when they are empty.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "../../game_aca57c/UnkBufferString.h"
#include "base/UnkCloneRecords.h"
#include "base/core/CBaseObject.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "game/CGameObject.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU63.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

extern char g_unk_7101cb5528[];

struct UnkScenarioScript_ovb0032;
struct UnkPoolList_deb914;
struct UnkNavMesh47f8;
template <class Tag>
struct UnkSlotArray;
struct UnkTag_71007ed25c;
template <class T>
struct UnkKeyedArray_b62a1;
template <base::global::StringPool*& Pool>
struct UnkMovedId_b62a1;
using UnkMovedStrId_b62a1 = UnkMovedId_b62a1<g_string_pool>;

void fn_7100de5f98(UnkPoolList_deb914* self, u32 n, u32 a, u32 flags, base::IAllocator* allocator);
void fn_71002747f8(UnkNavMesh47f8* self);
void fn_71007ed25c(UnkSlotArray<UnkTag_71007ed25c>* self, u32 capacity);
void fn_7100e147cc(void* self);
void fn_7100e14898(void* self, void* scenario);
void fn_71011a4eb4(void* self);
void fn_71011a1174(void* self);
void fn_71000d97fc(UnkKeyedArray_b62a1<UnkMovedStrId_b62a1>* self, u32 capacity);

// The TERM_AREANAME_ and the AreaNames_ ids by scenario (string ids by string id).
extern UnkGameManagerIdMap g_unk_7172a0bf10;
extern UnkGameManagerIdMap g_unk_7172a0bee8;

// A container with a vtable of its own (+0x888).
struct UnkScenarioTable_l19fe50 {
    void** vtable;
    u32 field_0x8;
    u64 field_0x10;
    u64 field_0x18;
    base::IAllocator* allocator;
    u32 flags;
};

struct UnkScenario_l19fe50 {
    void** vtable;
    u8 pad_0x8[0x8];
    CStrId sLevelID;
    CStrId sScenarioID;
    char field_0x20[0xc8];
    char field_0xe8[0xc8];
    char field_0x1b0[0xc8];
    CRntVector<CStrId> field_0x278;
    char field_0x2a0[0x70];
    char field_0x310[0x70];
    char field_0x380[0x70];
    bool field_0x3f0;
    u8 pad_0x3f1[0x7];
    char navmesh[0x428];  // +0x3f8
    void* field_0x820;
    CRntVector<void*> field_0x828;
    void* field_0x850;
    char field_0x858[0x30];
    UnkScenarioTable_l19fe50 field_0x888;
    char field_0x8b8[0x60];
    u64 field_0x918;
    u64 field_0x920;
    bool field_0x928;
};
static_assert(__builtin_offsetof(UnkScenario_l19fe50, field_0x278) == 0x278, "UnkScenario_l19fe50 layout");
static_assert(__builtin_offsetof(UnkScenario_l19fe50, field_0x820) == 0x820, "UnkScenario_l19fe50 layout");
static_assert(__builtin_offsetof(UnkScenario_l19fe50, field_0x928) == 0x928, "UnkScenario_l19fe50 layout");

// The two tables' storage: values and keys at the same positions, grown by `step`.
struct UnkAreaNameTable_l19fe50 {
    CStrId* values;
    CStrId* keys;
    u32 count;
    u32 capacity;
    u32 step;

    void Add(const CStrId& key, CStrId&& value) {
        if (count == capacity)
            fn_71000d97fc(reinterpret_cast<UnkKeyedArray_b62a1<UnkMovedStrId_b62a1>*>(this), step + count);
        new (&keys[count]) CStrId(key);
        CStrId::MoveConstruct(&values[count], value);
        ++count;
    }
};

// Grows the array to n ids, moving the ids over and freeing the old array.
static inline void ReserveMoving(CRntVector<CStrId>* ids, u32 n) {
    if (ids->capacity < n) {
        CStrId* items = static_cast<CStrId*>(ids->allocator->Allocate((u64)n * sizeof(CStrId), 8, ids->flags));
        if (CStrId* old = ids->data) {
            CStrId* to = items;
            for (u32 i = 0; i < ids->count; ++i, ++to, ++old) {
                CStrId::MoveConstruct(to, *old);
                old->~CStrId();
            }
            ids->allocator->Free(ids->data);
        }
        ids->data = items;
        ids->capacity = n;
    }
}

// Appends `id`, moved.
static inline void PushBackMoved(CRntVector<CStrId>* ids, CStrId&& id) {
    u32 n = ids->count;
    u32 c = ids->capacity;
    if (c <= n && ids->step != 0)
        c = (n / ids->step + 1) * ids->step;
    if ((s32)n >= (s32)c)
        for (;;) {
        }
    fn_710000542c(reinterpret_cast<base::UnkStrIdVec*>(ids), c);
    CStrId::MoveConstruct(&ids->data[ids->count], id);
    ++ids->count;
}

// A copy of a text with A-Z turned into a-z.
struct UnkLowerText_l19fe50 {
    char data[0x100];

    explicit UnkLowerText_l19fe50(const char* src) {
        data[0] = 0;
        u32 length = static_cast<u32>(__builtin_strlen(src));
        if (length) {
            for (u32 i = 0; i < length; ++i) {
                char c = src[i];
                if (static_cast<u32>(c - 'A') < 26)
                    c += 0x20;
                data[i] = c;
            }
            data[length] = 0;
        }
    }
};

// The names whose ids the constructor appends at +0x278.
static const char* const kFirstNames_l19fe50[] = {"entities", "sounds", "lights"};

using UnkText_l19fe50 = UnkBufferString<0x100, g_inline_string_256_allocator_vtable>;

void fn_710119fe50(UnkScenarioScript_ovb0032* scenario, const char* level, const char* name) {
    UnkScenario_l19fe50* self = reinterpret_cast<UnkScenario_l19fe50*>(scenario);
    fn_7101043904(self);
    self->vtable = reinterpret_cast<void**>(g_unk_7101cb5528 + 0x10);
    new (&self->sLevelID) CStrId(level, true);
    new (&self->sScenarioID) CStrId(name, true);
    fn_710025b068(self->field_0x20);
    fn_710025b068(self->field_0xe8);
    fn_710025b068(self->field_0x1b0);
    new (&self->field_0x278) CRntVector<CStrId>(5);
    ReserveMoving(&self->field_0x278, 0x800);
    fn_7100de5f98(reinterpret_cast<UnkPoolList_deb914*>(self->field_0x2a0), 0x400, 0, 5, nullptr);
    fn_7100de5f98(reinterpret_cast<UnkPoolList_deb914*>(self->field_0x310), 0x400, 0, 5, nullptr);
    fn_7100de5f98(reinterpret_cast<UnkPoolList_deb914*>(self->field_0x380), 0x400, 0, 5, nullptr);
    self->field_0x3f0 = false;
    fn_71002747f8(reinterpret_cast<UnkNavMesh47f8*>(self->navmesh));
    CBaseObject_ApplyDefaultValues(reinterpret_cast<UnkNode*>(self->navmesh));
    self->field_0x820 = nullptr;
    new (&self->field_0x828) CRntVector<void*>(5);
    fn_71007ed25c(reinterpret_cast<UnkSlotArray<UnkTag_71007ed25c>*>(&self->field_0x828), 0x800);
    self->field_0x850 = nullptr;
    fn_7100e147cc(self->field_0x858);
    self->field_0x888.vtable = reinterpret_cast<void**>(g_unk_7101a1b030 + 2);
    self->field_0x888.field_0x8 = 0;
    self->field_0x888.field_0x10 = 0;
    self->field_0x888.field_0x18 = 0;
    self->field_0x888.allocator = GetDefaultAllocator();
    self->field_0x888.flags = 0x13;
    fn_71011a4eb4(self->field_0x8b8);
    self->field_0x918 = 0;
    self->field_0x920 = 0;
    self->field_0x928 = true;
    fn_7100e14898(self->field_0x858, self);
    fn_71011a1174(self);

    for (const char* first_name : kFirstNames_l19fe50) {
        const UnkLowerText_l19fe50 lower(first_name);
        PushBackMoved(&self->field_0x278, CStrId(*UnkText_l19fe50(lower.data).Str(), true));
    }

    UnkAreaNameTable_l19fe50* area_names = reinterpret_cast<UnkAreaNameTable_l19fe50*>(&g_unk_7172a0bee8);
    if (area_names->count == 0) {
        area_names->Add(CStrId("s010_cave", true), CStrId("AreaNames_Artaria/ARTARIA", true));
        area_names->Add(CStrId("s020_magma", true), CStrId("AreaNames_Cataris/CATARIS", true));
        area_names->Add(CStrId("s030_baselab", true), CStrId("AreaNames_Dairon/DAIRON", true));
        area_names->Add(CStrId("s040_aqua", true), CStrId("AreaNames_Burenia/BURENIA", true));
        area_names->Add(CStrId("s050_forest", true), CStrId("AreaNames_Ghavoran/GHAVORAN", true));
        area_names->Add(CStrId("s060_quarantine", true), CStrId("AreaNames_Elun/ELUN", true));
        area_names->Add(CStrId("s070_basesanc", true), CStrId("AreaNames_Ferenia/FERENIA", true));
        area_names->Add(CStrId("s080_shipyard", true), CStrId("AreaNames_Hanubia/HANUBIA", true));
        area_names->Add(CStrId("s090_skybase", true), CStrId("AreaNames_Itorash/ITORASH", true));
    }
    UnkAreaNameTable_l19fe50* area_name_terms = reinterpret_cast<UnkAreaNameTable_l19fe50*>(&g_unk_7172a0bf10);
    if (area_name_terms->count == 0) {
        area_name_terms->Add(CStrId("s010_cave", true), CStrId("TERM_AREANAME_CAVES_SUBHEADER", true));
        area_name_terms->Add(CStrId("s020_magma", true), CStrId("TERM_AREANAME_MAGMA_SUBHEADER", true));
        area_name_terms->Add(CStrId("s030_baselab", true), CStrId("TERM_AREANAME_LABORATORY_SUBHEADER", true));
        area_name_terms->Add(CStrId("s040_aqua", true), CStrId("TERM_AREANAME_AQUA_SUBHEADER", true));
        area_name_terms->Add(CStrId("s050_forest", true), CStrId("TERM_AREANAME_FOREST_SUBHEADER", true));
        area_name_terms->Add(CStrId("s060_quarantine", true), CStrId("TERM_AREANAME_QUARANTINE_SUBHEADER", true));
        area_name_terms->Add(CStrId("s070_basesanc", true), CStrId("TERM_AREANAME_SANCTUARY_SUBHEADER", true));
        area_name_terms->Add(CStrId("s080_shipyard", true), CStrId("TERM_AREANAME_SHIPYARD_SUBHEADER", true));
        area_name_terms->Add(CStrId("s090_skybase", true), CStrId("TERM_AREANAME_SKYBASE_SUBHEADER", true));
    }
}
