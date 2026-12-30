// Unit 376: the copy assignment of the link key array (base::global::CRntVector of 4-byte keys that are
// destroyed out of line; its copy constructor is fn_710027e258): the old keys are destroyed, the array
// grows to the other's capacity and the other's keys are appended one by one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkElement_71002874dc.h"
#include "types.h"

struct UnkLinkKey_ovb0262j;

base::global::CRntVector<UnkLinkKey_ovb0262j>* fn_71002b5e8c(
    base::global::CRntVector<UnkLinkKey_ovb0262j>* to, const base::global::CRntVector<UnkLinkKey_ovb0262j>* from) {
    auto* self = reinterpret_cast<base::global::CRntVector<UnkElement_71002874dc>*>(to);
    auto* other = reinterpret_cast<const base::global::CRntVector<UnkElement_71002874dc>*>(from);
    if (self != other) {
        self->Clear();
        self->Reserve(other->capacity);
        for (const UnkElement_71002874dc *e = other->data, *end = other->data + other->count; e != end; ++e)
            self->PushBackCopy(*e);
    }
    return to;
}
