// Unit 424 (CPlaythrough): makes sure there is a record per checkpoint of the playthrough definition,
// checks each record against the definition and its save file, and drops the records whose
// checkpoint is gone.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkCloneCalls.h"
#include "base/UnkRegistry.h"
#include "base/UnkStrIdPathPair.h"
#include "base/UnkStrPair.h"
#include "base/animation/CAnimationResource.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CPlaythrough.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

struct UnkPlaythroughDef425;
struct UnkPlaythroughEntry425;
struct UnkPlaythroughEntry_A2_b69;
struct UnkEntryAsset_l2f70b0;
UnkPlaythroughEntry425* CPlaythroughDef_FindCheckpointDef(const UnkPlaythroughDef425* self, const u64* id);

struct UnkRecordArrays_l2ef2d0;
void fn_71002ef2d0(UnkRecordArrays_l2ef2d0* self, u32 new_capacity);

struct UnkKeyedValues_71002eef6c;
using UnkValuesByKey = base::UnkKeyedArray<UnkKeyedValues_71002eef6c, u64, u64>;
u64* fn_71002ec674(UnkValuesByKey* a, u64* value);

// A checkpoint of the definition, named by the id at +0x10.
struct UnkCheckpoint_l2ebe84 {
    u8 pad_0x0[0x10];
    CStrId name;
};

struct UnkPlaythroughDef_l2ebe84 {
    virtual const base::reflection::CType* vf_0x0();
    u8 pad_0x8[0x60];
    UnkCheckpoint_l2ebe84** checkpoints;
    u32 checkpoint_count;

    UnkCheckpoint_l2ebe84** begin() { return checkpoints; }
    UnkCheckpoint_l2ebe84** end() { return checkpoints + checkpoint_count; }
};
static_assert(__builtin_offsetof(UnkPlaythroughDef_l2ebe84, checkpoints) == 0x68, "def layout");

// The state of one checkpoint.
struct UnkCheckpointRecord_l2ebe84 {
    s32 status;
    s32 error;
    CStrId name;
    u32 kind;
    u32 field_0x14;
    u64 version;
    s64 field_0x20;
    s32 result;
    void* owned;
    UnkCheckpointRecord_l2ebe84* prev;

    UnkCheckpointRecord_l2ebe84(const CStrId& name_, UnkCheckpointRecord_l2ebe84* prev_)
        : status(0), error(0), name(name_), kind(2), field_0x14(0), version(-1), field_0x20(-1), result(-1),
          owned(nullptr), prev(prev_) {}
};
static_assert(sizeof(UnkCheckpointRecord_l2ebe84) == 0x40, "record layout");

// Records keyed by name: two parallel arrays sharing a count.
struct UnkRecordMap_l2ebe84 {
    UnkCheckpointRecord_l2ebe84** records;
    CStrId* names;
    u32 count;
    u32 capacity;
    u32 step;

    UnkCheckpointRecord_l2ebe84** Begin() { return records; }
    UnkCheckpointRecord_l2ebe84** End() { return &records[count]; }
    UnkCheckpointRecord_l2ebe84** Find(const CStrId& key) {
        for (u64 i = 0; i < count; ++i)
            if (names[i] == key)
                return &records[i];
        return End();
    }
    UnkCheckpointRecord_l2ebe84*& Get(const CStrId& key) {
        u64 i = 0;
        for (const u64 n = count; i != n; ++i)
            if (names[i] == key)
                break;
        return records[i];
    }
    UnkCheckpointRecord_l2ebe84*& Last() {
        UnkCheckpointRecord_l2ebe84** data = records;
        u32 n = count;
        return n ? *(&data[n] - 1) : *data;
    }
    UnkCheckpointRecord_l2ebe84*& Add(const CStrId& key, UnkCheckpointRecord_l2ebe84* record) {
        if (count == capacity)
            fn_71002ef2d0(reinterpret_cast<UnkRecordArrays_l2ef2d0*>(this), count + step);
        new (&names[count]) CStrId(key);
        records[count] = record;
        ++count;
        return Last();
    }
    UnkCheckpointRecord_l2ebe84** Erase(UnkCheckpointRecord_l2ebe84** it) {
        return reinterpret_cast<UnkCheckpointRecord_l2ebe84**>(
            fn_71002ec674(reinterpret_cast<UnkValuesByKey*>(this), reinterpret_cast<u64*>(it)));
    }
};

struct UnkPlaythrough_l2ebe84 {
    u8 pad_0x0[0x70];
    UnkPlaythroughDef_l2ebe84* def;
    UnkRecordMap_l2ebe84 records;
};
static_assert(__builtin_offsetof(UnkPlaythrough_l2ebe84, records) == 0x78, "playthrough layout");

// The file path of a checkpoint's save.
CFilePathStrId fn_71002ec304(UnkEntryAsset_l2f70b0* asset, const CStrId& entry_id);

struct UnkRegistryVtable_l2ebe84 {
    void* pad_0x0[9];
    bool (*exists)(UnkRegistry_0x70* self, const UnkStrPair_0x10* key);
};

struct UnkGameInfo_l2ebe84 {
    u8 pad_0x0[0x30];
    u32 version;
};

inline UnkRegistry_0x70* FileRegistry_l2ebe84() {
    if (!g_unk_7101d4b5a0) {
        UnkRegistry_0x70* registry = static_cast<UnkRegistry_0x70*>(AllocateObject(0x70, 0x3f));
        fn_7100087388(registry);
        g_unk_7101d4b5a0 = registry;
    }
    return g_unk_7101d4b5a0;
}

bool fn_71002ebe84(UnkPlaythroughEntry_A2_b69* entry) {
    UnkPlaythrough_l2ebe84* self = reinterpret_cast<UnkPlaythrough_l2ebe84*>(entry);
    UnkPlaythroughDef_l2ebe84* object = self->def;
    UnkPlaythroughDef_l2ebe84* def = object && fn_710009d50c(object->vf_0x0(), fn_71002effc4()) ? object : nullptr;
    if (!def)
        return false;

    UnkCheckpointRecord_l2ebe84* prev = nullptr;
    for (UnkCheckpoint_l2ebe84* checkpoint : *def) {
        const CStrId& name = checkpoint->name;
        if (self->records.Find(name) != self->records.End()) {
            UnkCheckpointRecord_l2ebe84* record = self->records.Get(name);
            record->prev = prev;
            prev = record;
        } else {
            prev = self->records.Add(name, new UnkCheckpointRecord_l2ebe84(
                                               checkpoint ? checkpoint->name : g_empty_str_id, prev));
        }
    }

    for (UnkCheckpointRecord_l2ebe84 **it = self->records.Begin(), **end = self->records.End(); it != end; ++it) {
        if (!CPlaythroughDef_FindCheckpointDef(reinterpret_cast<const UnkPlaythroughDef425*>(def),
                                               reinterpret_cast<const u64*>(&(*it)->name))) {
            (*it)->status = -1;
            (*it)->error = -99;
            (*it)->result = -1;
            continue;
        }
        if ((*it)->kind != 2) {
            (*it)->status = -1;
            (*it)->error = -98;
            (*it)->result = -1;
            continue;
        }
        CFilePathStrId path = fn_71002ec304(reinterpret_cast<UnkEntryAsset_l2f70b0*>(self), (*it)->name);
        bool exists;
        {
            UnkRegistry_0x70* registry = FileRegistry_l2ebe84();
            UnkStrPair_0x10 key;
            fn_710008d2ec(&key, &path);
            exists = static_cast<UnkRegistryVtable_l2ebe84*>(registry->vtable)->exists(registry, &key);
            fn_710008d8e8(reinterpret_cast<UnkStrIdPathPair*>(&key));
        }
        if (exists) {
            const u64 saved = (*it)->version;
            const u32 current = static_cast<UnkGameInfo_l2ebe84*>(g_unk_71726ad550)->version;
            (*it)->status = 1;
            s32& result = (*it)->result;
            if (saved == current) {
                result = 1;
            } else {
                (*it)->error = -97;
                (*it)->result = 0;
            }
        } else {
            (*it)->status = -1;
            (*it)->error = -100;
            (*it)->result = -1;
        }
    }

    UnkRecordMap_l2ebe84* records = &self->records;
    for (UnkCheckpointRecord_l2ebe84** it = records->records; records->End() != it;) {
        if ((*it)->error == -99)
            it = records->Erase(it);
        else
            ++it;
    }
    return true;
}
