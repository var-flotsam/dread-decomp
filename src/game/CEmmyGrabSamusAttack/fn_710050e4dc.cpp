// CEmmyGrabSamusAttack (unit 800): writes a string for a string id into a prop bag's record file, in a
// 256-byte slot at the id's recorded position or at a new one, zero-padded. Names and layouts are
// placeholders.
#include "types.h"

#include "../../game_s7/UnkPropBagWriterS7.h"

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710050e4dc(unk_prop_bag::UnkPropBag* bag, const base::global::CStrId& key, const char* value) {
    UnkRecordWriter* self = reinterpret_cast<UnkRecordWriter*>(bag);
    const base::global::CStrId* id = &key;
    UnkRecordEntry* it = self->Find(id);
    u64 position = fn_710007c1a4(&self->file);
    if (it == self->End())
        self->entries.PushBackCopy(UnkRecordEntry(position, KeyOf(*id), 's'));
    else
        position = it->position;
    base::UnkStrIdVec* ids = &self->ids;
    if (FindId(ids, *id) == &ids->data[ids->count])
        ids->PushBack(*id);
    CRntFile_Seek(&self->file, position, 0);
    u64 length = __builtin_strlen(value) + 1;
    u64 size = length < 0x100 ? length : 0x100;
    CRntFile_Write(&self->file, value, size);
    if (FindId(ids, *id) == &ids->data[ids->count])
        ids->PushBack(*id);
    if (length < 0x100)
        CRntFile_Fill(&self->file, 0, 0x100 - size);
}
