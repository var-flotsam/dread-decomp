// CEmmyGrabSamusAttack (unit 800): writes a string for a string id into a property bag, in a 256-byte slot
// of its stream at the id's recorded position or at a new one, zero-padded.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

#include "../../game_s7/PropertyBagWriterS7.h"

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710050e4dc(PropertyBag* bag, const base::global::CStrId& key, const char* value) {
    const base::global::CStrId* id = &key;
    PropertyRecord* it = FindRecord(bag, id);
    u64 position = fn_710007c1a4(&bag->stream);
    if (it == bag->records.data + bag->records.count)
        bag->records.PushBackCopy(PropertyRecord(position, KeyOf(*id), 's'));
    else
        position = it->position;
    // The ids as base::UnkStrIdVec: the original grows them through the out-of-line Reserve (fn_710000542c).
    base::UnkStrIdVec* ids = reinterpret_cast<base::UnkStrIdVec*>(&bag->names);
    if (FindId(ids, *id) == &ids->data[ids->count])
        ids->PushBack(*id);
    CRntFile_Seek(&bag->stream, position, 0);
    u64 length = __builtin_strlen(value) + 1;
    u64 size = length < 0x100 ? length : 0x100;
    CRntFile_Write(&bag->stream, value, size);
    if (FindId(ids, *id) == &ids->data[ids->count])
        ids->PushBack(*id);
    if (length < 0x100)
        CRntFile_Fill(&bag->stream, 0, 0x100 - size);
}
