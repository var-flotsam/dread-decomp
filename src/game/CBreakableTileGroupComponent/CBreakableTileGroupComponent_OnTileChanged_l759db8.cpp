// CBreakableTileGroupComponent's unit (tools/tu_map.py): on a tile event, stores the group's tile states
// ("TileStates", '0'/'1'/'2' per tile) in the current scenario's blackboard section, breaks the vignettes of
// the area around a broken tile, then runs fn_7100759440.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/UnkScaleTolerance.h"
#include "base/reflection/CType.h"
#include "base/reflection/PrimitiveType.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CBreakableTileGroup.h"
#include "game/CBreakableTileGroupComponent.h"
#include "game/CBreakableVignetteComponent.h"
#include "game/CCharClassBreakableScenarioComponent.h"
#include "game/CScenario.h"
#include "game/UnkBreakablePart.h"
#include "game/UnkBreakableTarget.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU365.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTypedValue.h"
#include "types.h"

#include "../../game_aca57c/UnkBufferString.h"

using base::global::CStrId;
using base::reflection::CType;
using base::reflection::PrimitiveType;

namespace base::global {
class TRntString256;
}
// Instantiated with the other reflected primitive types (src/reflection_types/).
extern template const CType& PrimitiveType<base::global::TRntString256>::Get();

f32 fn_7100c9e290(char* p0);

// A tile of the group as fn_7100ca1ea8 gives it.
struct UnkTile_l759db8 {
    u8 pad_0x0[0x8];
    u32 x;  // 0x8
    u32 y;  // 0xc
    u8 pad_0x10[0x38 - 0x10];
    s32 state;  // 0x38
};

struct UnkTileGroup_l759db8 {
    u8 pad_0x0[0x40];
    u32 count;  // 0x40
};

// An area of the group: its centre and the parts in it.
struct UnkTileArea_l759db8 {
    u8 pad_0x0[0x4];
    f32 x;  // 0x4
    f32 y;  // 0x8
    u8 pad_0xc[0x18 - 0xc];
    UnkBreakablePart* parts;  // 0x18
    u32 part_count;           // 0x20
    u8 pad_0x24[0x48 - 0x24];
};
static_assert(sizeof(UnkTileArea_l759db8) == 0x48, "UnkTileArea_l759db8 placeholder layout");

struct UnkTileEvent_l759db8 {
    u8 pad_0x0[0x4];
    u32 tile;  // 0x4
    u8 pad_0x8[0x4];
    s32 kind;  // 0xc
};

struct UnkTileGroupValue_l759db8 {
    CStrId id;
    u64 field_0x8;
};

struct UnkTileGroupComponent_l759db8 {
    u8 pad_0x0[0x50];
    UnkTileArea_l759db8* areas;  // 0x50
    u32 area_count;              // 0x58
    u8 pad_0x5c[0xa0 - 0x5c];
    UnkTileGroup_l759db8* group;  // 0xa0
    u8 pad_0xa8[0xd0 - 0xa8];
    UnkTileGroupValue_l759db8* values;  // 0xd0
    u64* keys;                          // 0xd8
    u32 count;                          // 0xe0

    UnkTileGroupValue_l759db8* Find(const UnkProperty& property) {
        u64 index = 0;
        u32 n = count;
        if (n) {
            u64* ids = keys;
            u64 key = (u64)property.name.data;
            for (; index != n; ++index) {
                if (ids[index] == key)
                    break;
            }
        }
        return &values[index];
    }

    UnkTile_l759db8* Tile(u32 index) {
        return reinterpret_cast<UnkTile_l759db8*>(fn_7100ca1ea8(group, index));
    }
};

// Stores `states` as "TileStates" in the current scenario's blackboard section, unless it is locked.
static void StoreTileStates(UnkTileGroupComponent_l759db8* self, void* states) {
    UnkGameManager* manager = g_unk_7101d47310;
    CBlackboard* blackboard = &manager->field_0x968;
    CStrId section_id = fn_71011a2fbc(manager->field_0x608);
    UnkTileGroupValue_l759db8* value = self->Find(g_unk_7172711538);
    if (CBlackboard::CSection* section = fn_71010472e0(blackboard, section_id)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue typed;
            typed.type = &PrimitiveType<base::global::TRntString256>::Get();
            typed.value = states;
            fn_7100332c80(section, reinterpret_cast<UnkPropertyName*>(&value->id), &typed);
        }
    }
}

void fn_7100759440(UnkTileGroupComponent_l759db8* self);

u32 fn_7100759db8(UnkTileGroupComponent_l759db8* self, UnkTileEvent_l759db8* event) {
    if (fn_7100ca1ea8(self->group, event->tile)) {
        UnkBufferString<0x100, g_inline_string_256_allocator_vtable> states;
        for (u32 i = 0; i < self->group->count; ++i) {
            UnkTile_l759db8* tile = self->Tile(i);
            switch (tile->state) {
            case 0:
                CRntString_AppendChar(states.Str(), '0');
                break;
            case 1:
                CRntString_AppendChar(states.Str(), '1');
                break;
            case 2:
                CRntString_AppendChar(states.Str(), fn_7100c9e290(reinterpret_cast<char*>(tile)) <= 0.0f ? '2' : '1');
                break;
            }
        }
        StoreTileStates(self, &states);
    }
    if (event->kind == 2) {
        if (UnkTile_l759db8* tile = self->Tile(event->tile)) {
            f32 x = tile->x;
            f32 y = tile->y;
            UnkTileArea_l759db8* area = self->areas;
            f32 tolerance = g_unk_7101647774;
            UnkTileArea_l759db8* areas_end = area + self->area_count;
            for (; area != areas_end; ++area) {
                if (area->x - tolerance <= x && area->x + tolerance >= x && area->y - tolerance <= y &&
                    area->y + tolerance >= y) {
                    UnkBreakablePart* it = area->parts;
                    UnkBreakablePart* end = it + area->part_count;
                    for (; it != end; ++it) {
                        if (!it->vf_0x20()) {
                            UnkBreakableTarget* target = *fn_71002a76a4(it);
                            if (void* obj = fn_7100751520(target ? target->field_0x10 : nullptr))
                                CBreakableVignetteComponent_DisableVignette(obj);
                        }
                    }
                    break;
                }
            }
        }
    }
    fn_7100759440(self);
    return 0;
}
