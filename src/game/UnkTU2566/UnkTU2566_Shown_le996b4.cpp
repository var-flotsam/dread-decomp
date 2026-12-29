// Unit 2566 (CMinimapManager::CTunableMinimapManager): collects the map's markers that the
// blackboard section of the current map says are shown.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/UnkTU782.h"
#include "game/CBlackboard.h"
#include "game/CUsableComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTransportSigns.h"
#include "types.h"

using base::global::CStrId;

struct UnkMarkersOwner_996b4 {
    u8 pad_0x0[0x68];
    UnkTransportSignMap* markers;
    u8 pad_0x70[0xa0];
    CStrId field_0x110;
    u8 pad_0x118[0xd640c8];
    base::global::CRntVector<UnkTransportSign*> shown;
};
static_assert(__builtin_offsetof(UnkMarkersOwner_996b4, shown) == 0xd641e0, "UnkMarkersOwner_996b4 layout");


void fn_7100e996b4(UnkMarkersOwner_996b4* self) {
    if (!self->markers)
        return;
    UnkGameManager* gm = g_unk_7101d47310;
    CBlackboard* blackboard = &gm->field_0x968;
    CStrId sectionName = fn_7100dfbda4(gm, self->field_0x110);
    CBlackboard::CSection* section = fn_7101047484(blackboard, sectionName);
    self->shown.Clear();
    UnkTransportSignMap* markers = self->markers;
    for (UnkTransportSignIter it(markers->keys, markers->values); it.ref.key != markers->keys + markers->count;
         ++it) {
        UnkTransportSign* marker = &it.Element();
        bool shown = false;
        if (section) {
            alignas(8) u8 property[sizeof(base::reflection::PropertyBlackboardIds::Value)];
            fn_71004f1748(reinterpret_cast<base::reflection::PropertyBlackboardIds::Value*>(property),
                          reinterpret_cast<base::reflection::UnkReflRegistryItem*>(g_unk_7172753148), it.Key());
            CStrId* name = reinterpret_cast<CStrId*>(property);
            fn_710006d11c(section, name, &shown);
            name->~CStrId();
        }
        if (shown)
            self->shown.PushBack(marker);
    }
}
