// CRumbleComponent's unit (tools/tu_map.py unit 1500): the component's update: when the rumble
// manager (created on first use) is active, the stopped records whose rumble has ended are erased,
// then the marked ones are placed and the rest updated. Names and layouts are placeholders.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/input/UnkRumbleManager.h"
#include "base/math/UnkZeroVector3.h"
#include "game/UnkRumbleEntry_ovb0083.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::input::UnkRumbleManager;

static_assert(sizeof(UnkRumbleEntry_ovb0083) == 0x68, "UnkRumbleEntry_ovb0083 layout");

using UnkRumbleEntries_ovb0083 = base::global::CRntVector<UnkRumbleEntry_ovb0083>;

struct UnkRumbleOwner_l9da364;

struct UnkRumbleComponent_l9da364 {
    u8 pad_0x0[0x30];
    UnkRumbleOwner_l9da364* owner;  // 0x30
    u8 pad_0x38[0x48 - 0x38];
    UnkRumbleEntries_ovb0083 entries;  // 0x48
};

void fn_71009dc0cc(UnkRumbleEntries_ovb0083* self, u32 index);
void CRumbleComponent_UpdateRumblePositions(UnkRumbleComponent_l9da364* self);
void fn_71009da588(UnkRumbleComponent_l9da364* self);

void fn_71009da234(UnkRumbleComponent_l9da364* self) {
    UnkRumbleManager* manager = g_unk_7101d47348;
    if (!manager) {
        manager = static_cast<UnkRumbleManager*>(AllocateObject(0x2210, 0x3f));
        fn_71000733e4(manager);
        g_unk_7101d47348 = manager;
    }
    if (!fn_710007453c(manager))
        return;
    UnkRumbleEntries_ovb0083* entries = &self->entries;
    UnkRumbleEntry_ovb0083* data = entries->data;
    u32 count = entries->count;
    UnkRumbleEntry_ovb0083* it = data;
    while (count != 0 && data + count != it) {
        void* rumble = it->Get();
        bool stopped = it->stopped;
        if (!rumble && stopped) {
            u32 index = it - data;
            fn_71009dc0cc(entries, index);
            data = entries->data;
            it = &data[index];
            count = entries->count;
        } else {
            ++it;
        }
    }
    CRumbleComponent_UpdateRumblePositions(self);
    fn_71009da588(self);
}
