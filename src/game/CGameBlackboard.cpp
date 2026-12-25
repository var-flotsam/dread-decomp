// Builds a blackboard property definition's qualified name as a string (the counterpart of
// fn_7100ae9a10, which interns it as an id).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkStringUse.h"

using base::global::CStrId;

// The id's string (a CRntString at +0x10 of the string data), with its use count raised.
static inline const base::global::CRntString* UseStr(const CStrId& id) {
    ++reinterpret_cast<UnkStringUse*>(id.data)->use_count;
    return reinterpret_cast<const base::global::CRntString*>(reinterpret_cast<char*>(id.data) + 0x10);
}

static inline bool HasValue(const CStrId& id) {
    return (u64)id.data != (u64)g_string_pool + 0x10;
}

void fn_7100ae9d7c(UnkQualifiedName* self, GameBBPropDef* source, const CStrId& prefix) {
    auto* str = reinterpret_cast<base::global::CRntString*>(self);
    self->source = source;
    if (HasValue(prefix)) {
        CRntString_Append(str, UseStr(prefix));
        CRntString_AppendChar(str, ':');
    }
    if (HasValue(source->GetSection())) {
        CRntString_Append(str, UseStr(source->GetSection()));
        CRntString_AppendChar(str, ':');
    }
    CRntString_Append(str, UseStr(source->GetName()));
}
