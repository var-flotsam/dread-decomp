// Unit 2564 (CMinimapDef hint): walks the keyed array of 0xc8-byte records at +0xa8 and assigns each key to
// the string id at the start of its record.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game/UnkTU2564.h"
#include "types.h"

using base::global::CStrId;

struct UnkIdRecord_le6bf14 {
    UnkEmptyStrId id;  // released by the destructor call below
    u8 pad_0x8[0xc0];

    CStrId& Id() { return *reinterpret_cast<CStrId*>(&id); }

    ~UnkIdRecord_le6bf14() { fn_7100e6c960(reinterpret_cast<char*>(this)); }
};
static_assert(sizeof(UnkIdRecord_le6bf14) == 0xc8, "layout");

using UnkIdRecords_le6bf14 = base::global::CRntSmallDictionary<CStrId, UnkIdRecord_le6bf14>;

struct UnkRecordOwner_le6bf14 {
    u8 pad_0x0[0xa8];
    UnkIdRecords_le6bf14 records;  // 0xa8
};

void fn_7100e6bf14(UnkRecordOwner_le6bf14* self) {
    UnkIdRecords_le6bf14& records = self->records;
    base::UnkIterValue<UnkIdRecord_le6bf14, CStrId> current;
    current.SetRef(records.keys, records.values);
    if (records.count == 0)
        return;
    do {
        current.Element().Id() = current.Index();
        ++current.ref.index;
        ++current.ref.element;
    } while (current.ref.index != &records.keys[records.count]);
}
