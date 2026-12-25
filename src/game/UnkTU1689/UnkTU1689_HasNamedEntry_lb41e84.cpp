// GUI::CMapMenuController's unit (1689): whether the selected entry (+0x4b0) of the map the controller's id (+0x4a8)
// names has a name of its own, which is not the empty id or one of three reserved ones.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU2566.h"
#include "types.h"

using base::global::CStrId;

// The entries follow a count, so they and their fields are only 4-aligned.
typedef const CStrId* __attribute__((aligned(4))) UnkNamePtr_lb41e84;

struct UnkMapEntry_lb41e84 {
    u32 field_0x0;
    UnkNamePtr_lb41e84 name;  // 0x4
    u8 pad_0xc[0x578 - 0xc];
};
static_assert(sizeof(UnkMapEntry_lb41e84) == 0x578, "layout");

struct UnkMapMenuController_lb41e84 {
    u8 pad_0x0[0x4a8];
    CStrId id;  // 0x4a8
    u32 index;  // 0x4b0

    // The selected entry's name, or the empty id when the map is not known.
    CStrId EntryName() {
        CStrId* map_id = &id;
        void* map = fn_7100e94428(g_unk_7101d47310->field_0x2228, map_id);
        if (UnkMapEntry_lb41e84* entries = static_cast<UnkMapEntry_lb41e84*>(map))
            return *entries[index].name;
        return CStrId::Empty();
    }

};

static inline bool IsReserved(const CStrId& name) {
    return (g_unk_71727c8030 == name) | (g_unk_71727c8040 == name) | (g_unk_71727c8078 == name);
}

bool fn_7100b41e84(UnkMapMenuController_lb41e84* self) {
    if (self->id.data == &g_string_pool->empty)
        return false;
    CStrId name = self->EntryName();
    if (IsReserved(name))
        return false;
    return &g_string_pool->empty != name.data;
}
