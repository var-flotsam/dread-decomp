// Unit 376: the copy assignment of the link key array (base::global::CRntVector of 4-byte keys that are
// destroyed out of line; its copy constructor is fn_710027e258): the old keys are destroyed, the array
// grows to the other's capacity and the other's keys are appended one by one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkEmptyDtorElem.h"
#include "base/global/CRntVector.h"
#include "types.h"

// A 4-byte key, copied member-wise and destroyed out of line.
struct UnkLinkKey_ovb0262j {
    u32 value;
    UnkLinkKey_ovb0262j(const UnkLinkKey_ovb0262j& o) { value = o.value; }
    ~UnkLinkKey_ovb0262j() { fn_71002874dc(this); }
};

base::global::CRntVector<UnkLinkKey_ovb0262j>* fn_71002b5e8c(
    base::global::CRntVector<UnkLinkKey_ovb0262j>* self, const base::global::CRntVector<UnkLinkKey_ovb0262j>* other) {
    if (self != other) {
        self->Clear();
        self->Reserve(other->capacity);
        for (const UnkLinkKey_ovb0262j *e = other->data, *end = other->data + other->count; e != end; ++e)
            self->PushBackCopy(*e);
    }
    return self;
}
