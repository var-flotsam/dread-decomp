// Unit 2200 (CCutSceneDef hint): the copy-assignment of a cut-scene definition record (string ids, file
// path ids, a keyed id table and a record dictionary).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkKeyedStrIds.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/UnkCutSceneRecord_lc8bec8.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

UnkKeyedStrIds* fn_71000df484(UnkKeyedStrIds* self, const UnkKeyedStrIds* other);
UnkCutSceneRecordArrays_lc8bec8* fn_7100c8dca4(UnkCutSceneRecordArrays_lc8bec8* self,
                                                const UnkCutSceneRecordArrays_lc8bec8* other);

struct UnkCutSceneDef_lc8d9c0 {
    CStrId field_0x0;
    CFilePathStrId field_0x8;
    CStrId field_0x10;
    CStrId field_0x18;
    u16 field_0x20;
    u8 pad_0x22[2];
    u32 field_0x24;
    UnkKeyedStrIds field_0x28;
    u64 field_0x50;
    CStrId field_0x58;
    CStrId field_0x60;
    u32 field_0x68;
    UnkCutSceneRecordArrays_lc8bec8 field_0x70;
    CFilePathStrId field_0x98;
};
static_assert(__builtin_offsetof(UnkCutSceneDef_lc8d9c0, field_0x70) == 0x70, "field_0x70");
static_assert(__builtin_offsetof(UnkCutSceneDef_lc8d9c0, field_0x98) == 0x98, "field_0x98");

void* fn_7100c8d9c0(void* dst, const void* src) {
    auto* self = static_cast<UnkCutSceneDef_lc8d9c0*>(dst);
    auto* other = static_cast<const UnkCutSceneDef_lc8d9c0*>(src);
    self->field_0x0 = other->field_0x0;
    self->field_0x8 = other->field_0x8;
    self->field_0x10 = other->field_0x10;
    self->field_0x18 = other->field_0x18;
    self->field_0x20 = other->field_0x20;
    self->field_0x24 = other->field_0x24;
    fn_71000df484(&self->field_0x28, &other->field_0x28);
    self->field_0x50 = other->field_0x50;
    self->field_0x58 = other->field_0x58;
    self->field_0x60 = other->field_0x60;
    self->field_0x68 = other->field_0x68;
    fn_7100c8dca4(&self->field_0x70, &other->field_0x70);
    self->field_0x98 = other->field_0x98;
    return self;
}
