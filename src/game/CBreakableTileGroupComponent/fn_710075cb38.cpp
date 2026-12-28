// Copies of fn_71009c21d4, fn_71009c2110, fn_71009c49d8, fn_71009c4920 (src/game/CNavMeshItemComponent/fn_71009c2f58.cpp), which the binary
// repeats at other addresses: fn_710075cb38, fn_710075cf90, fn_710075ca74, fn_710075cecc, fn_7100760ff4, fn_7100760f3c.
// The holder is include/game/UnkHolder.h.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/global/CRntVector.h"
#include "game/UnkHolder.h"
#include "game/UnkPairCursor.h"
#include "game/UnkPairRefRev.h"

using base::global::StringPoolEntry;
using base::global::StringPool;

// Makes the holder refer to `ref`'s id and array (kind 2), destroying what it held.
UnkHolder* fn_710075ca74(UnkHolder* self, const UnkPairRef* ref) {
    return &(*self = *ref);
}

UnkHolder* fn_710075cecc(UnkHolder* self, const UnkPairRef* ref) {
    return &(*self = *ref);
}

UnkHolder* fn_710075cb38(UnkHolder* self, const UnkHolder* other) {
    self->AssignRef(*other);
    return self;
}

UnkHolder* fn_710075cf90(UnkHolder* self, const UnkHolder* other) {
    self->AssignRef(*other);
    return self;
}

// Makes `holder` refer to this id and array (kind 2), destroying what it held.
void fn_7100760f3c(const UnkPairRefRev* self, UnkHolder* holder) {
    holder->SetRef(self->id, self->array);
}

// Makes `holder` refer to the cursor's id and array (kind 2), destroying what it held.
void fn_7100760ff4(const UnkPairCursor* self, UnkHolder* holder) {
    holder->SetRef(&self->ids[self->index], &self->arrays[self->index]);
}
