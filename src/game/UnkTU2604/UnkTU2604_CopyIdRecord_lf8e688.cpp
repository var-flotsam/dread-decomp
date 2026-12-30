// Unit 2604: CEnvironmentSoundData's copy assignment: three ids, a block of plain data and a map from string ids
// to (string id, data) values; the other object's map entries are copied into this one's (nothing happens
// on a self-assignment).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkEnvironmentSoundData_7100f8e688.h"
#include "game/UnkSSound_7100f91ec0.h"
#include "types.h"

struct UnkIdRecord_lf8e688;

static_assert(sizeof(UnkEnvironmentSoundData_7100f8e688<UnkSSound_7100f91ec0>) == 0x78, "layout");

UnkIdRecord_lf8e688* fn_7100f8e688(UnkIdRecord_lf8e688* self_, const UnkIdRecord_lf8e688* other_) {
    auto* self = reinterpret_cast<UnkEnvironmentSoundData_7100f8e688<UnkSSound_7100f91ec0>*>(self_);
    auto* other = reinterpret_cast<const UnkEnvironmentSoundData_7100f8e688<UnkSSound_7100f91ec0>*>(other_);
    if (self != other) {
        self->field_0x0 = other->field_0x0;
        self->field_0x8 = other->field_0x8;
        self->field_0x10 = other->field_0x10;
        self->field_0x18 = other->field_0x18;
        for (auto* n = other->dictionary.first; n; n = n->Next())
            self->dictionary.Insert(n->key, n->value);
    }
    return self_;
}
