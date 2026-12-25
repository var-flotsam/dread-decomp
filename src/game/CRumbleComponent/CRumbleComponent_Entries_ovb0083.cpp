// CRumbleComponent's unit (tools/tu_map.py unit 1500): the component's record list (+0x48, a
// base::global::CRntVector of 0x68-byte records; its shrink and resize) and the stop of the rumbles played
// from a given file. Names and layouts are placeholders; the records
// are the ones src/game/CRumbleComponent.cpp fills (UnkRumbleRecord there), seen here with their
// default values and the two string ids released in two steps.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/input/UnkRumbleManager.h"
#include "base/math/UnkZeroVector3.h"
#include "game/UnkRumbleEntry_ovb0083.h"
#include "game/UnkRumbleStrId_ovb0083.h"
#include "game/UnkRumbleTarget_ovb0083.h"
#include "game/UnkTU50.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;
using base::global::StringPoolEntry;
using base::global::StringPool;
using base::input::UnkRumbleManager;

static_assert(sizeof(UnkRumbleEntry_ovb0083) == 0x68, "UnkRumbleEntry_ovb0083 layout");

using UnkRumbleEntries_ovb0083 = base::global::CRntVector<UnkRumbleEntry_ovb0083>;

struct UnkRumbleComponent_ovb0083 {
    u8 unk_0x0[0x48];
    UnkRumbleEntries_ovb0083 entries;  // 0x48
};

struct UnkRumbleRecords;

// Destroys the entries past `n` and keeps the first n.
void fn_71009dbbb4(UnkRumbleEntries_ovb0083* self, u32 n) {
    for (u64 i = n; i < self->count; ++i)
        self->data[i].~UnkRumbleEntry_ovb0083();
    self->count = n;
}

void fn_71009dbeec(UnkRumbleEntries_ovb0083* self, u32 n);  // grows the array to n entries

// Resizes to n entries, default-constructing the new ones.
void fn_71009dbdb8(UnkRumbleRecords* records, u32 n) {
    UnkRumbleEntries_ovb0083* self = reinterpret_cast<UnkRumbleEntries_ovb0083*>(records);
    fn_71009dbeec(self, n);
    for (u64 i = self->count; i < n; ++i)
        new (&self->data[i]) UnkRumbleEntry_ovb0083();
    self->count = n;
}

// Stops (fades out over 0.2) every rumble played from `path` and marks its entry.
void fn_71009da834(UnkRumbleComponent_ovb0083* self, const CFilePathStrId* path) {
    for (UnkRumbleEntry_ovb0083 *it = self->entries.data, *end = it + self->entries.count; it != end; ++it) {
        if (it->path.data != path->data)
            continue;
        if (void* rumble = it->Get())
            fn_7100072328(rumble, 0.2f, 0.0f);
        it->stopped = true;
    }
}
