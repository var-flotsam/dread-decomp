// CSpawnPointComponent's unit: reads a spawn point's generation settings from a property bag: three string ids,
// the "Generate" flag and a name, which the bag holds as a text or which is made of the second and third ids.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "../../game_aca57c/UnkBufferString.h"
#include "../../game_s7/UnkIter.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/PropertyBag.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU56.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

using UnkText_l127144 = UnkBufferString<0x80, g_unk_7101a1b750>;

struct UnkSpawnGenerate_l127144 {
    CStrId field_0x0;
    CStrId field_0x8;
    CStrId name;  // 0x10
    CStrId field_0x18;
    bool generate;  // 0x20
};

// The definition (UnkTU2704_ReadStrId_l12bce8.cpp) does not read the flag its callers pass.
bool fn_710112bce8(PropertyBag* bag, const CStrId& name, CStrId* out, bool flag);

// The record of the value with the name key `key`, or the end of the records when there is none.
static inline PropertyRecord* FindRecord_l127144(PropertyBag& bag, u64 key) {
    PropertyRecord* records = bag.records.data;
    UnkIter<PropertyRecord> first{records};
    UnkIter<PropertyRecord> last{&records[bag.records.count]};
    return std::find_if(first, last, [key](const PropertyRecord& r) { return r.key == key; }).p;
}

static inline bool ReadBool_l127144(PropertyBag* bag, const CStrId& name, bool* out) {
    PropertyRecord* record = FindRecord_l127144(*bag, name.data->Key());
    if (record == &bag->records.data[bag->records.count] || record->kind != 'b')
        return false;
    CRntFile_Seek(&bag->stream, record->position, 0);
    fn_710007c70c(&bag->stream, out, 1);
    return true;
}

static inline bool ReadText_l127144(PropertyBag* bag, const CStrId& name, UnkText_l127144* out) {
    PropertyRecord* record = FindRecord_l127144(*bag, name.data->Key());
    if (record == &bag->records.data[bag->records.count] || record->kind != 's')
        return false;
    CRntFile_Seek(&bag->stream, record->position, 0);
    char text[0x100];
    fn_710007ca94(&bag->stream, text);
    CRntString_AssignCString(out->Str(), text);
    return true;
}

// The id's text; counts a read of it.
static inline const CRntString* Text_l127144(const CStrId& id) {
    ++id.data->reads;
    return &id.data->string;
}

void fn_7101127144(UnkSpawnGenerate_l127144* self, PropertyBag* bag) {
    fn_710112bce8(bag, GameManagerIdTable().field_0x2140, &self->field_0x0, true);
    fn_710112bce8(bag, GameManagerIdTable().field_0x2150, &self->field_0x8, true);
    fn_710112bce8(bag, GameManagerIdTable().field_0xaa8, &self->field_0x18, true);
    ReadBool_l127144(bag, CStrId("Generate", true), &self->generate);

    UnkText_l127144 text(g_empty_text);
    if (!ReadText_l127144(bag, GameManagerIdTable().field_0x1958, &text)) {
        CRntString_Assign(text.Str(), Text_l127144(self->field_0x8));
        CRntString joined = CRntString_ConcatCStringFirst("_", Text_l127144(self->field_0x18));
        CRntString_Append(text.Str(), &joined);
    }
    self->name.ReleaseAndTake(CStrId(*text.Str(), true));
}
