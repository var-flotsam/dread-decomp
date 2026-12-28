// Unit 2618 (tools/tu_map.py, "lua_lib"): the destructor of an array of seven string ids, which releases them
// last to first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

struct UnkIdArray7_lfbd434 {
    CStrId ids[7];

    ~UnkIdArray7_lfbd434();  // fn_7100fbd434
};

UnkIdArray7_lfbd434::~UnkIdArray7_lfbd434() {}
