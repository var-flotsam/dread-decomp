// Move-constructs a value-or-reference holder of a string id and an array (include/game/UnkHolder.h).
// fn_7100a74794 is an identical copy.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/global/CRntVector.h"
#include "game/UnkHolder.h"
#include "game/UnkPairCursor.h"
#include "game/UnkPairRefRev.h"

using base::global::StringPoolEntry;
using base::global::StringPool;

void fn_71009c2f58(UnkHolder* self, UnkHolder* other) {
    self->MoveFrom(*other);
}

void fn_7100a74794(UnkHolder* self, UnkHolder* other) {
    self->MoveFrom(*other);
}

// Makes the holder refer to `ref`'s id and array (kind 2), destroying what it held.
// fn_71009c2568 is an identical copy.
UnkHolder* fn_71009c2110(UnkHolder* self, const UnkPairRef* ref) {
    return &(*self = *ref);
}

UnkHolder* fn_71009c2568(UnkHolder* self, const UnkPairRef* ref) {
    return &(*self = *ref);
}

// fn_71009c262c is an identical copy.
UnkHolder* fn_71009c21d4(UnkHolder* self, const UnkHolder* other) {
    self->AssignRef(*other);
    return self;
}

UnkHolder* fn_71009c262c(UnkHolder* self, const UnkHolder* other) {
    self->AssignRef(*other);
    return self;
}

// Makes `holder` refer to this id and array (kind 2), destroying what it held.
void fn_71009c4920(const UnkPairRefRev* self, UnkHolder* holder) {
    holder->SetRef(self->id, self->array);
}

// Makes `holder` refer to the cursor's id and array (kind 2), destroying what it held.
void fn_71009c49d8(const UnkPairCursor* self, UnkHolder* holder) {
    holder->SetRef(&self->ids[self->index], &self->arrays[self->index]);
}

// Equality. fn_71009c3590, fn_7100a74690 and fn_7100a74d7c are identical copies.
bool fn_71009c2e54(UnkHolder* self, UnkHolder* other) {
    return self->Equals(*other);
}

// The same code as fn_71009c2e54, at another address.
bool fn_7100e5cd28(UnkHolder* self, UnkHolder* other) {
    return self->Equals(*other);
}

bool fn_71009c3590(UnkHolder* self, UnkHolder* other) {
    return self->Equals(*other);
}

bool fn_7100a74690(UnkHolder* self, UnkHolder* other) {
    return self->Equals(*other);
}

bool fn_7100a74d7c(UnkHolder* self, UnkHolder* other) {
    return self->Equals(*other);
}
