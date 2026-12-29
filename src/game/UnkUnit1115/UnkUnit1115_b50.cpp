// Unit 1115 of tools/tu_map.py (no class name). fn_71006fadf0: when the shape at +0xa8 of the
// object at +0x90 (taken when its vf_0x18 for the query reports kind 16) is hit by the query
// (fn_7100116de0, 0, 1, scale 1), the query is handed on (fn_71006f9368).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkQueryTag_b50.h"
#include "game/UnkRegistry_b0255.h"
#include "game/UnkTU108.h"
#include "game/UnkTU1115.h"
#include "types.h"
#include "UnkLeftoverReg.h"

struct UnkEntry;  // src/game_s2/fn_71005528fc.cpp

struct UnkQueryTarget_b50 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual u32 vf_0x18(void* query, u32 mode);
    u8 pad_0x8[0xa0];
    UnkEntry* shape;  // 0xa8
};

struct UnkQueryHolder_b50 {
    u8 pad_0x0[0x90];
    UnkQueryTarget_b50* target;
};

struct UnkQuery_b50 {
    u8 pad_0x0[0x8];
    base::global::CStrId field_0x8;
};

void CreateAndRegisterObjectByNameAndId(UnkQueryHolder_b50* self, UnkQueryTag_b50 tag, void* data, u32 mode);

void fn_71006fadf0(UnkQueryHolder_b50* self, char* query, u32 mode) {
    UnkQueryTarget_b50* target = self->target;
    UnkQueryTarget_b50* match = target->vf_0x18(query, mode) == 16 ? target : nullptr;
    if (fn_7100116de0(match->shape, query, 0, 1, 1.0f))
        CreateAndRegisterObjectByNameAndId(self, UnkQueryTag_b50{},
                                           &reinterpret_cast<UnkQuery_b50*>(query)->field_0x8, mode);
}

// fn_71006fae70: the same test; on a hit every entry of the list at +0x68 (count +0x70) gets the
// query (fn_71006f8af4 with its data at +0x10) and the holder is told (fn_71006f9980). Then +0x50 is
// cleared and every entry is reset (fn_71006facbc) and filed by its id (+0x8) in the map at +0x40
// (fn_71006fb514).
struct UnkQueryEntry_b50;
struct UnkQueryList_b50;

void fn_71006f8af4(UnkQueryEntry_b50* entry, void* data, u32 mode);
void fn_71006f9980(UnkQueryList_b50* self, u32 mode);
void RefreshRegistryObjectGraphNodeIndices(UnkQueryEntry_b50* entry);

void fn_71006fae70(UnkQueryList_b50* self, char* query, u32 mode) {
    UnkQueryTarget_b50* target = reinterpret_cast<UnkQueryHolder_b50*>(self)->target;
    UnkQueryTarget_b50* match = target->vf_0x18(query, mode) == 16 ? target : nullptr;
    auto* registry = reinterpret_cast<UnkRegistry_b0255*>(self);
    if (fn_7100116de0(match->shape, query, 0, 1, 1.0f)) {
        for (UnkRegObj_b0255 **it = registry->objects.data, **end = it + registry->objects.count; it != end; ++it)
            fn_71006f8af4(reinterpret_cast<UnkQueryEntry_b50*>(*it), &(*it)->name, mode);
        fn_71006f9980(self, mode);
    }
    registry->index.count = 0;
    void* map = &registry->index;
    for (UnkRegObj_b0255 **it = registry->objects.data, **end = it + registry->objects.count; it != end; ++it) {
        UnkRegObj_b0255* entry = *it;
        RefreshRegistryObjectGraphNodeIndices(reinterpret_cast<UnkQueryEntry_b50*>(entry));
        u32 id = entry->id;
        AppendU32KeyU64ValueToSmallDictionary(map, &id, reinterpret_cast<UnkQueryEntry_b50**>(&entry));
    }
}
