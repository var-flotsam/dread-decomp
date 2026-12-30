// Unit 2604: CEnvironmentSoundData's move assignment: three ids, a block of plain data and a map from string ids
// to (string id, data) values; the other object's map entries are inserted into this one's.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "game/UnkEnvironmentSoundData_7100f8e688.h"
#include "game/UnkSSound_7100f91fe4.h"
#include "types.h"

using base::global::CFilePathStrId;

struct UnkIdRecord_lf8e8f8;

static_assert(sizeof(UnkEnvironmentSoundData_7100f8e688<UnkSSound_7100f91fe4>) == 0x78, "layout");

UnkIdRecord_lf8e8f8* fn_7100f8e8f8(UnkIdRecord_lf8e8f8* self_, UnkIdRecord_lf8e8f8* other_) {
    auto* self = reinterpret_cast<UnkEnvironmentSoundData_7100f8e688<UnkSSound_7100f91fe4>*>(self_);
    auto* other = reinterpret_cast<UnkEnvironmentSoundData_7100f8e688<UnkSSound_7100f91fe4>*>(other_);
    if (self != other) {
        self->field_0x0.ReleaseAndTake(other->field_0x0);
        self->field_0x8 = static_cast<CFilePathStrId&&>(other->field_0x8);
        self->field_0x10.ReleaseAndTake(other->field_0x10);
        self->field_0x18 = other->field_0x18;
        for (auto* n = other->dictionary.first; n; n = n->Next())
            self->dictionary.Insert(n->key, static_cast<UnkSSound_7100f91fe4&&>(n->value));
    }
    return self_;
}
