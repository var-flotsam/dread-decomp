// CSubAreaManager::CTunableSubAreaManager unit (tools/tu_map.py unit 2577): the destructor of an array of
// nine string ids, which releases them last to first.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

struct UnkIdArray9_lee1548 {
    CStrId ids[9];

    ~UnkIdArray9_lee1548();  // fn_7100ee1548
};

UnkIdArray9_lee1548::~UnkIdArray9_lee1548() {}
