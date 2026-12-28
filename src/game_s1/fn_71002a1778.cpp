// Copies of fn_7100b1a860 (src/game/GUI/IDisplayObjectTrack/fn_7100b1ae74.cpp) for records of a word and a 0x100-byte
// object (copied by fn_71002b58c0, destroyed by fn_71002b6094): base::global::CRntVector's PushBack of a
// copy, where growing copies each record into the new storage and destroys the old one:
// fn_71002a1778, fn_7100279ca0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/UnkObject_0x100.h"
#include "types.h"

struct UnkWordObject {
    u32 field_0x0;
    UnkObject_0x100 object;
};

__attribute__((flatten)) void fn_71002a1778(base::global::CRntVector<UnkWordObject>* self, const UnkWordObject* value) {
    self->PushBackCopy(*value);
}

void fn_7100279ca0(base::global::CRntVector<UnkWordObject>* self, const UnkWordObject* value) {
    self->PushBackCopy(*value);
}
