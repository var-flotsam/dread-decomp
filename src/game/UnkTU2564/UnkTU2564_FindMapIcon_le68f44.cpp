// The map menu's icon kinds (tools/tu_map.py unit 2564, CMinimapDef): a dictionary from a map icon's name
// ("#MAP_ICON_...") to the minimap icon kinds that show it, built on first use.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <initializer_list>
#include <new>

#include "base/UnkCloneRecords.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "game/CChangeStageNavMeshItemComponent.h"
#include "game/UnkNamedIds.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU83.h"
#include "types.h"

using base::UnkStrIdVec;
using base::global::CRntSmallDictionary;
using base::global::CStrId;

// Statics of this TU that aren't reconstructed: padding that puts the dictionary at its original offset in the
// TU's merged globals.
namespace {
alignas(8) char unk_statics_0[0x28];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's unwritten 40 bytes of statics between the dictionary's guard and the dictionary
void refl_UnkStaticsUse_7100e68f44(void** out) {
    out[0] = unk_statics_0;
    out[1] = &unk_statics_anchor;
}

// An icon kind list taken over from a temporary: its array and counts move, the rest is copied.
static inline void MoveConstruct(UnkStrIdVec* slot, UnkStrIdVec& other) {
    slot->data = other.data;
    slot->count = other.count;
    slot->capacity = other.capacity;
    slot->step = other.step;
    slot->field_0x14 = other.field_0x14;
    slot->flags = other.flags;
    slot->allocator = other.allocator;
    other.data = nullptr;
    other.count = 0;
    other.capacity = 0;
}

// The icon names and, under each, the icon kinds it stands for.
struct UnkMapIconKinds : CRntSmallDictionary<CStrId, UnkStrIdVec> {
    UnkMapIconKinds() : CRntSmallDictionary(14) {}
    ~UnkMapIconKinds();  // fn_7100e6ba14

    // Appends `kinds` under `name`.
    void Add(const CStrId& name, UnkStrIdVec&& kinds) {
        if (count == capacity)
            fn_71009ba838(this, step + count);
        new (&keys[count]) CStrId(name);
        MoveConstruct(&values[count], kinds);
        ++count;
    }
};

// The current entry of an iteration over the dictionary: a reference to a name and its kinds (state 2), or
// an owned copy of both (state 1), released out of line.
struct UnkMapIconKindsIter {
    union {
        UnkNamedIds owned;
        struct {
            const CStrId* name;
            UnkStrIdVec* kinds;
        } ref;
    };
    s32 state;

    UnkMapIconKindsIter(const CStrId* name, UnkStrIdVec* kinds) : state(2) {
        ref.name = name;
        ref.kinds = kinds;
    }
    ~UnkMapIconKindsIter() {
        if (state == 2) {
        } else if (state == 1) {
            fn_71009ba4ac(&owned);
        } else {
            return;
        }
        state = 0;
    }
    void Next() {
        ++ref.name;
        ++ref.kinds;
    }
};

static inline bool Contains(const UnkStrIdVec& list, const CStrId& id) {
    for (u64 i = 0; i < list.count; ++i)
        if (list.data[i] == id)
            return true;
    return false;
}

// The doors.
static void AddDoorIcons(UnkMapIconKinds& icons) {
    icons.Add(CStrId("#MAP_ICON_CHARGE_BEAM_DOOR", true),
              {{g_unk_71727c8158, g_unk_71727c8160, g_unk_71727c8168, g_unk_71727c8170}, 10, nullptr, 15});
    icons.Add(CStrId("#MAP_ICON_DOOR_CLOSED", true),
              {{g_unk_71727c8118, g_unk_71727c8120}, 10, nullptr, 15});
    icons.Add(CStrId("#MAP_ICON_DOOR_OPEN", true),
              {{g_unk_71727c8128, g_unk_71727c8130}, 10, nullptr, 15});
    icons.Add(CStrId("#MAP_ICON_EMMY_DOOR", true),
              {{g_unk_71727c81b8, g_unk_71727c81b0}, 10, nullptr, 15});
    icons.Add(CStrId("#MAP_ICON_GRAPPLE_BEAM_DOOR", true),
              {{g_unk_71727c8178, g_unk_71727c8180}, 10, nullptr, 15});
    icons.Add(CStrId("#MAP_ICON_BEAM_DOOR", true),
              {{g_unk_71727c8138, g_unk_71727c8140, g_unk_71727c8148, g_unk_71727c8150}, 10, nullptr, 15});
    icons.Add(CStrId("#MAP_ICON_PRESENCE_DOOR", true),
              {{g_unk_71727c8198, g_unk_71727c81a0}, 10, nullptr, 15});
    icons.Add(CStrId("#MAP_ICON_THERMAL_DOOR", true),
              {{g_unk_71727c81c0, g_unk_71727c81c8}, 10, nullptr, 15});
    icons.Add(CStrId("#MAP_ICON_THERMAL_TRAP", true),
              {{g_unk_71727c81d0, g_unk_71727c81d8}, 10, nullptr, 15});
}

// The beam and missile blockages.
static void AddBlockageIcons(UnkMapIconKinds& icons) {
    icons.Add(CStrId("#MAP_ICON_WIDE_BEAM_BLOCKAGE", true),
              {{g_unk_71727c8188, g_unk_71727c8190}, 10, nullptr, 15});
    icons.Add(CStrId("#MAP_ICON_MISSILE_BLOCKAGE", true),
              {{g_unk_71727c81e8, g_unk_71727c81f0}, 10, nullptr, 15});
    icons.Add(CStrId("#MAP_ICON_PLASMA_BEAM_BLOCKAGE", true),
              {{g_unk_71727c8208, g_unk_71727c8210}, 10, nullptr, 15});
    icons.Add(CStrId("#MAP_ICON_SUPER_MISSILE_BLOCKAGE", true),
              {{g_unk_71727c81f8, g_unk_71727c8200}, 10, nullptr, 15});
    icons.Add(CStrId("#MAP_ICON_WAVE_BEAM_BLOCKAGE", true),
              {{g_unk_71727c8218, g_unk_71727c8220}, 10, nullptr, 15});
}

// The devices, grapple blocks and teleport stations.
static void AddDeviceIcons(UnkMapIconKinds& icons) {
    icons.Add(CStrId("#MAP_ICON_INTERACTIVE_DEVICE", true),
              {{g_unk_71727c8238, g_unk_71727c8240, g_unk_71727c8248, g_unk_71727c83c8}, 10, nullptr, 15});
    icons.Add(CStrId("#MAP_ICON_GRAPPLE_BEAM_BOX", true),
              {{g_unk_71727c8358, g_unk_71727c8360}, 10, nullptr, 15});
    icons.Add(CStrId("#MAP_ICON_GRAPPLE_BEAM_BLOCK", true),
              {{g_unk_71727c8368, g_unk_71727c8370}, 10, nullptr, 15});
    icons.Add(CStrId("#MAP_ICON_WIDE_BEAM_BOX", true),
              {{g_unk_71727c83a0, g_unk_71727c8398}, 10, nullptr, 15});
    icons.Add(CStrId("#MAP_ICON_TELEPORT_STATION", true),
              {{g_unk_71727c82d8, g_unk_71727c82e0, g_unk_71727c82e8, g_unk_71727c82f0, g_unk_71727c82f8,
                g_unk_71727c8300, g_unk_71727c8308, g_unk_71727c8310}, 10, nullptr, 15});
}

// The name of the icon whose kinds include `kind`, with those kinds copied to `kinds`; the empty id when none does.
static CStrId FindIcon(UnkMapIconKinds& icons, const CStrId* kind, UnkStrIdVec* kinds) {
    CStrId name;
    for (UnkMapIconKindsIter it(icons.keys, icons.values); it.ref.name != icons.keys + icons.count; it.Next()) {
        const CStrId& entry_name = *it.ref.name;
        const UnkStrIdVec& entry_kinds = *it.ref.kinds;
        if (Contains(entry_kinds, *kind)) {
            fn_71000ce19c(reinterpret_cast<UnkStruct_0x28*>(kinds),
                          reinterpret_cast<const UnkStruct_0x28*>(&entry_kinds));
            name = entry_name;
            break;
        }
    }
    return name;
}

// The map icon name whose kinds include `kind`, with those kinds copied to `kinds`; the empty id when none
// does. `kinds` gets `kind` alone when it is left empty.
// CLEANUP(steering): padding: the unit's unwritten 40 bytes of statics between the dictionary's guard and the dictionary
CStrId fn_7100e68f44(const CStrId* kind, UnkStrIdVec* kinds) {
    static UnkMapIconKinds s_kinds;
    if (s_kinds.count == 0) {
        AddDoorIcons(s_kinds);
        AddBlockageIcons(s_kinds);
        AddDeviceIcons(s_kinds);
    }
    CStrId name = FindIcon(s_kinds, kind, kinds);
    if (kinds->count == 0)
        kinds->PushBack(*kind);
    return name;
}
