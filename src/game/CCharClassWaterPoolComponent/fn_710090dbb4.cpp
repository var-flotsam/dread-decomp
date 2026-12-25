// A reflected array of callback sets, three copies (one per array type): Begin and End (an iterator
// at the first element or one past the last, its cached value re-pointed by the iterator's sync
// function), Reserve, Truncate, Erase and Insert of a moved element.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/ErasedValueVector.h"
#include "base/global/CRntVector.h"
#include "game/CChangeStateDoorsLogicAction.h"
#include "game/CCharClassWaterPoolComponent.h"
#include "game/UnkCallbackBase.h"
#include "game/UnkCallbackSet_7101a33fa0.h"
#include "game/UnkTU1601.h"

// Three copies (one per array type), each with its own sync function. End's braces matter: they
// evaluate the count before the data, as the original does.
void fn_710090dbb4(const UnkCallbackSetVector_7101a33fa0* v, UnkIter_7101a33fa0<fn_710090b1c8>* out) {
    Begin(v, out);
}

void fn_710090dcf0(const UnkCallbackSetVector_7101a33fa0* v, UnkIter_7101a33fa0<fn_710090b1c8>* out) {
    *out = {v->count, v->data + v->count};
}

void fn_7100a3c488(const UnkCallbackSetVector_7101a33fa0* v, UnkIter_7101a33fa0<fn_7100a39fec>* out) {
    Begin(v, out);
}

void fn_7100a3c5c4(const UnkCallbackSetVector_7101a33fa0* v, UnkIter_7101a33fa0<fn_7100a39fec>* out) {
    *out = {v->count, v->data + v->count};
}

void fn_7100a96260(const UnkCallbackSetVector_7101a33fa0* v, UnkIter_7101a33fa0<fn_7100a93bc4>* out) {
    Begin(v, out);
}

void fn_7100a9639c(const UnkCallbackSetVector_7101a33fa0* v, UnkIter_7101a33fa0<fn_7100a93bc4>* out) {
    *out = {v->count, v->data + v->count};
}

void fn_710090d2f4(UnkCallbackSetVector_7101a33fa0* v, u32 size) {
    v->Truncate(size);
}

void fn_7100a3bbc8(UnkCallbackSetVector_7101a33fa0* v, u32 size) {
    v->Truncate(size);
}

void fn_7100a959a0(UnkCallbackSetVector_7101a33fa0* v, u32 size) {
    v->Truncate(size);
}

void fn_710090d944(UnkCallbackSetVector_7101a33fa0* v, u32 index) {
    v->Erase(index);
}

void fn_7100a3c218(UnkCallbackSetVector_7101a33fa0* v, u32 index) {
    v->Erase(index);
}

void fn_7100a95ff0(UnkCallbackSetVector_7101a33fa0* v, u32 index) {
    v->Erase(index);
}

void fn_710090d00c(UnkCallbackSetVector_7101a33fa0* v, u32 n) {
    v->Reserve(n);
}

void fn_7100a3b8e0(UnkCallbackSetVector_7101a33fa0* v, u32 n) {
    v->Reserve(n);
}

void fn_7100a956b8(UnkCallbackSetVector_7101a33fa0* v, u32 n) {
    v->Reserve(n);
}

void fn_710090d714(UnkCallbackSetVector_7101a33fa0* v, UnkCallbackSetElem_7101a33fa0* value, u32 index) {
    v->Insert<fn_710090d00c>(static_cast<UnkCallbackSetElem_7101a33fa0&&>(*value), index);
}

void fn_7100a3bfe8(UnkCallbackSetVector_7101a33fa0* v, UnkCallbackSetElem_7101a33fa0* value, u32 index) {
    v->Insert<fn_7100a3b8e0>(static_cast<UnkCallbackSetElem_7101a33fa0&&>(*value), index);
}

void fn_7100a95dc0(UnkCallbackSetVector_7101a33fa0* v, UnkCallbackSetElem_7101a33fa0* value, u32 index) {
    v->Insert<fn_7100a956b8>(static_cast<UnkCallbackSetElem_7101a33fa0&&>(*value), index);
}

void fn_710090c28c(UnkIterValue_7101a33fa0* self, UnkIterValue_7101a33fa0* other) {
    self->MoveFrom(*other);
}

void fn_7100a3ab74(UnkIterValue_7101a33fa0* self, UnkIterValue_7101a33fa0* other) {
    self->MoveFrom(*other);
}

void fn_7100a9494c(UnkIterValue_7101a33fa0* self, UnkIterValue_7101a33fa0* other) {
    self->MoveFrom(*other);
}

void fn_710090ce1c(UnkCallbackSetVector_7101a33fa0* self, const UnkCallbackSetVector_7101a33fa0* other) {
    self->CopyConstruct<fn_710090d00c, fn_710090d1bc>(*other);
}

void fn_7100a3b6f0(UnkCallbackSetVector_7101a33fa0* self, const UnkCallbackSetVector_7101a33fa0* other) {
    self->CopyConstruct<fn_7100a3b8e0, fn_7100a3ba90>(*other);
}

void fn_7100a954c8(UnkCallbackSetVector_7101a33fa0* self, const UnkCallbackSetVector_7101a33fa0* other) {
    self->CopyConstruct<fn_7100a956b8, fn_7100a95868>(*other);
}
