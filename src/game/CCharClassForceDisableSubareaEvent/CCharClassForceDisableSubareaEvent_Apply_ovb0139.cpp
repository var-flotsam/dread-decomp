// CCharClassForceDisableSubareaEvent's unit (tools/tu_map.py): applies the event. Unless its setup id (+0x10) is empty it builds a sub-area mask (all nine bits when
// the flag at +0x18 is set, otherwise the individual flags +0x19..+0x21), hands it to the sub-area manager g_unk_7101d47360 with the
// setup id and disabling, then nudges the manager g_unk_7101d47368.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "game/UnkSubareaEvent_ovb0139.h"
#include "game/UnkMask.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "types.h"

using base::global::CStrId;

struct UnkManager;

void CCharClassForceDisableSubareaEvent_ApplyDisableSubareaMask(UnkSubareaEvent_ovb0139* self) {
    if (self->setup.data == &g_string_pool->empty)
        return;
    alignas(8) u32 mask = 0;
    if (self->all) {
        mask |= UnkMaskOf<UnkSubAreaMaskTag>::All().bits;
    } else {
        for (int i = 0; i < 9; i++)
            if (self->bits[i])
                mask |= 1u << i;
    }
    void* manager = g_unk_7101d47360;
    if (!manager) {
        manager = AllocateObject(0xae8, 0x3f);
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = static_cast<UnkManager*>(manager);
    }
    fn_7100eeeda4(manager, &self->setup, false, &mask);
    void* other = g_unk_7101d47368;
    if (!other) {
        other = AllocateObject(0x4c8, 0x3f);
        fn_7100d8ced8(other);
        g_unk_7101d47368 = other;
    }
    fn_7100d8ef04(other, 0.033333302f);
}
