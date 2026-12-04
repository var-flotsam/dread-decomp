// UnkTU1689 (map menu): walks the map data's per-area teleporter lists and links each known teleporter
// to its destination in the other area (fn_7100b42cf0). Names and layouts are placeholders.

#include "base/global/CStrId.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU2566.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPoolEntry;
using base::global::StrIdBase;

struct UnkIdWordList;
void fn_7100b480a0(UnkIdWordList* self);

void fn_7100b42cf0(const StrIdBase* area, const CStrId* name, const CStrId* teleporter);

struct UnkTeleporterEntry {
    StringPoolEntry* id;
    u8 pad_0x8[0x8];
};

struct UnkTeleporterList {
    UnkTeleporterEntry* entries;
    u32 count;
    u8 pad_0xc[0x1c];
};

struct UnkAreaTeleporters {
    UnkTeleporterList* lists;
    StringPoolEntry** areas;
    u32 count;
};

struct UnkMapTeleporters {
    u8 pad_0x0[0xd642a0];
    UnkAreaTeleporters teleporters;
};

// An (area, list) iterator value: owns a pair (state 1) or refers to one (state 2).
struct UnkAreaTeleportersIter {
    struct Value {
        StringPoolEntry* area;
        UnkTeleporterList list;
        ~Value() { fn_7100b480a0(reinterpret_cast<UnkIdWordList*>(this)); }
    };
    struct Ref {
        StringPoolEntry** area;
        UnkTeleporterList* list;
    };
    union {
        Value value;
        Ref ref;
    };
    s32 state;

    UnkAreaTeleportersIter(StringPoolEntry** area, UnkTeleporterList* list) : state(2) {
        ref.area = area;
        ref.list = list;
    }
    ~UnkAreaTeleportersIter() {
        if (state == 2) {
        } else if (state == 1) {
            value.~Value();
        } else {
            return;
        }
        state = 0;
    }

    StringPoolEntry* Area() const { return *(state == 2 ? ref.area : &value.area); }
    UnkTeleporterList* List() { return state == 2 ? ref.list : &value.list; }
    void operator++() {
        ++ref.area;
        ++ref.list;
    }
    // The end is only told by its area pointer.
    bool operator!=(StringPoolEntry** end) const { return ref.area != end; }
};

void fn_7100b422a8() {
    CStrId fromMagma("LE_Teleport_FromMagma", true);
    CStrId fromCave("LE_Teleport_FromCave", true);
    CStrId baselabToForest("teleport_baselab_000", true);
    CStrId magmaToAqua("teleport_magma_000", true);
    CStrId baselabToAqua("teleport_baselab_000", true);
    CStrId caveToBaselab("teleport_cave_000", true);
    CStrId teleporterForest("teleporter_forest_000", true);
    CStrId teleporterAqua("teleporter_aqua_000", true);
    CStrId teleporterMagma("teleporter_magma_000", true);
    CStrId teleporterCave("teleporter_cave_000", true);
    CStrId teleporter("teleporter_000", true);
    CStrId secret("LE_Teleport_Secret", true);
    CStrId forestToCave("teleporter_forest_000", true);
    CStrId magmaToForest("teleporter_magma_000", true);

    UnkAreaTeleporters* all = &reinterpret_cast<UnkMapTeleporters*>(fn_7100e8d8b0())->teleporters;
    for (UnkAreaTeleportersIter it(all->areas, all->lists);
         it != &all->areas[all->count]; ++it) {
        StringPoolEntry* area = it.Area();
        UnkTeleporterList* list;
        if (area == g_unk_71727c7fe8.data) {
            list = it.List();
            for (UnkTeleporterEntry *e = list->entries, *end = e + list->count; e != end; ++e) {
                if (e->id == g_unk_71727c82d8.data)
                    fn_7100b42cf0(&g_unk_71727c7ff0, &fromCave, &g_unk_71727c82d8);
                if (e->id == g_unk_71727c82e8.data)
                    fn_7100b42cf0(&g_unk_71727c7ff8, &caveToBaselab, &g_unk_71727c82e8);
                if (e->id == g_unk_71727c82f8.data)
                    fn_7100b42cf0(&g_unk_71727c7ff0, &teleporterCave, &g_unk_71727c82f8);
            }
        } else if (area == g_unk_71727c7ff0.data) {
            list = it.List();
            for (UnkTeleporterEntry *e = list->entries, *end = e + list->count; e != end; ++e) {
                if (e->id == g_unk_71727c82d8.data)
                    fn_7100b42cf0(&g_unk_71727c7fe8, &fromMagma, &g_unk_71727c82d8);
                if (e->id == g_unk_71727c82e0.data)
                    fn_7100b42cf0(&g_unk_71727c7ff8, &magmaToAqua, &g_unk_71727c82e0);
                if (e->id == g_unk_71727c82f8.data)
                    fn_7100b42cf0(&g_unk_71727c7fe8, &teleporterMagma, &g_unk_71727c82f8);
                if (e->id == g_unk_71727c8308.data)
                    fn_7100b42cf0(&g_unk_71727c8008, &magmaToForest, &g_unk_71727c8308);
            }
        } else if (area == g_unk_71727c7ff8.data) {
            list = it.List();
            for (UnkTeleporterEntry *e = list->entries, *end = e + list->count; e != end; ++e) {
                if (e->id == g_unk_71727c82e0.data)
                    fn_7100b42cf0(&g_unk_71727c7ff0, &baselabToForest, &g_unk_71727c82e0);
                if (e->id == g_unk_71727c82e8.data)
                    fn_7100b42cf0(&g_unk_71727c7fe8, &baselabToAqua, &g_unk_71727c82e8);
            }
        } else if (area == g_unk_71727c8000.data) {
            list = it.List();
            for (UnkTeleporterEntry *e = list->entries, *end = e + list->count; e != end; ++e) {
                if (e->id == g_unk_71727c82f0.data)
                    fn_7100b42cf0(&g_unk_71727c8008, &teleporterAqua, &g_unk_71727c82f0);
                if (e->id == g_unk_71727c8300.data)
                    fn_7100b42cf0(&g_unk_71727c8018, &teleporter, &g_unk_71727c8300);
            }
        } else if (area == g_unk_71727c8008.data) {
            list = it.List();
            for (UnkTeleporterEntry *e = list->entries, *end = e + list->count; e != end; ++e) {
                if (e->id == g_unk_71727c82f0.data)
                    fn_7100b42cf0(&g_unk_71727c8000, &teleporterForest, &g_unk_71727c82f0);
                if (e->id == g_unk_71727c8308.data)
                    fn_7100b42cf0(&g_unk_71727c7ff0, &forestToCave, &g_unk_71727c8308);
            }
        } else if (area == g_unk_71727c8018.data) {
            list = it.List();
            for (UnkTeleporterEntry *e = list->entries, *end = e + list->count; e != end; ++e) {
                if (e->id == g_unk_71727c8300.data)
                    fn_7100b42cf0(&g_unk_71727c8000, &secret, &g_unk_71727c8300);
            }
        }
    }
}
