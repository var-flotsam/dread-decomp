// Unit 2566 (CMinimapManager): the event callback that hands a copy of the event to the cutscene-end handler
// fn_7100e9d0b8, and the two functions whose bodies its bytes show were visible to it (the copy's id stays in
// a register across the call): that handler and the icon unlock it calls. Names and layouts are placeholders.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkItemProperties.h"
#include "game/UnkMapData.h"
#include "game/UnkMinimapIconKinds.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1645.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU2730.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntVector;
using base::global::CStrId;

extern base::global::StrIdBase g_unk_71727c4668;
extern CStrId g_unk_71727c83d0;

struct UnkMinimapHiddenView_e9c43c {
    u8 pad_0x0[0xd642c8];
    CRntVector<CStrId> hidden_kinds;
};

struct UnkMapEvent_le9d0b8 {
    CStrId id;          // 0x0
    f32 progress;       // 0x8
    bool finished;      // 0xc
};

// The item's qualified id, built on first use.
inline const CGameBBPropID& BuiltItemId_e9c43c(UnkPropertyEx<>& item) {
    CGameBBPropID& id = ItemQualifiedId(item);
    if (id.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&id, ItemSource(item), CStrId::Empty());
    return id;
}

inline bool IsItem_e9c43c(const CStrId* id, UnkPropertyEx<>& item) {
    return *id == BuiltItemId_e9c43c(item).id;
}

void fn_7100e9c43c(UnkMapData* map, const CStrId* id) {
    UnkMinimapHiddenView_e9c43c* self = reinterpret_cast<UnkMinimapHiddenView_e9c43c*>(map);
    if (IsItem_e9c43c(id, g_unk_717275aa58)) {
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8198);
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c81a0);
    } else if (IsItem_e9c43c(id, g_unk_717275ac58)) {
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8058);
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c81e0);
    } else if (IsItem_e9c43c(id, g_unk_717275a518)) {
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8158);
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8160);
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8168);
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8170);
    } else if (IsItem_e9c43c(id, g_unk_717275a598)) {
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8178);
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8180);
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8368);
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8370);
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8358);
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8360);
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c83c0);
    } else if (IsItem_e9c43c(id, g_unk_717275a758)) {
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c81f8);
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8200);
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c80c8);
    } else if (IsItem_e9c43c(id, g_unk_717275a6d8)) {
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8208);
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8210);
    } else if (IsItem_e9c43c(id, g_unk_717275a658)) {
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8218);
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8220);
    } else if (IsItem_e9c43c(id, g_unk_717275a5d8)) {
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8188);
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8190);
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c83a0);
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8398);
    } else if (IsItem_e9c43c(id, g_unk_717275aad8)) {
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c81a8);
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c83b0);
    } else if (IsItem_e9c43c(id, g_unk_717275ab98)) {
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c83a8);
    } else if (IsItem_e9c43c(id, g_unk_717275a418)) {
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8390);
    } else if (IsItem_e9c43c(id, g_unk_717275a798)) {
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c83d0);
    } else if (IsItem_e9c43c(id, g_unk_717275a4d8)) {
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c80b8);
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8378);
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8380);
    } else if (IsItem_e9c43c(id, g_unk_717275a818)) {
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c80d0);
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8348);
    } else if (IsItem_e9c43c(id, g_unk_717275aa98)) {
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c80e8);
    } else if (IsItem_e9c43c(id, g_unk_717275a918)) {
        fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c80d8);
    } else if (IsItem_e9c43c(id, g_unk_717275a9d8)) {
        fn_7100e9cbac(map, &static_cast<const CStrId&>(g_unk_71727c7fe8),
                      &static_cast<CStrId&>(g_unk_71727c4668), true);
    }
    fn_7100e957a8(reinterpret_cast<UnkMinimapOwner*>(map));
}

bool fn_7100e9d0b8(UnkMapData* map, UnkMapEvent_le9d0b8* event) {
    if (event->finished && event->progress == 1.0f) {
        static CFilePathStrId s_intro("cutscenes/0001gameintro_flashbackend/0001gameintro_flashbackend.bmscu", true);
        u32 played;
        {
            void* manager = g_unk_7101d47330;
            CFilePathStrId path(s_intro);
            played = fn_710119882c(manager, &path);
        }
        if (played)
            fn_7100e9c43c(map, &event->id);
    }
    return false;
}

bool fn_7100eb33c8(UnkMapData* map, const UnkMapEvent_le9d0b8& event) {
    UnkMapEvent_le9d0b8 copy = event;
    fn_7100e9d0b8(map, &copy);
    return false;
}
