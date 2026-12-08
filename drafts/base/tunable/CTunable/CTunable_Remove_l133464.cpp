// base::tunable::CTunable unit: finds the 0x160-byte entry named `name` in an array and, when there is
// one, hands it to fn_7100133568 (which removes it). Returns whether one was found.
// Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

struct UnkEntry_7100133464 {
    CStrId name;  // 0x0
    u8 pad_0x8[0x158];
};

struct UnkArray_7100133464 {
    UnkEntry_7100133464* data;  // 0x0
    u32 count;                  // 0x8

    UnkEntry_7100133464* begin() const { return data; }
    UnkEntry_7100133464* end() const { return data + count; }

    // The entry named `key`, or end(); the first is tested before the loop.
    UnkEntry_7100133464* Find(CStrId key) {
        UnkEntry_7100133464* it = begin();
        UnkEntry_7100133464* last = end();
        if (it != last) {
            if (it->name.data == key.data)
                return it;
            for (++it; it != last; ++it)
                if (it->name.data == key.data)
                    return it;
        }
        return last;
    }
};

void fn_7100133568(UnkArray_7100133464* self, UnkEntry_7100133464* entry);

bool fn_7100133464(UnkArray_7100133464* self, const CStrId* name) {
    UnkEntry_7100133464* it = self->Find(*name);
    if (it == self->end())
        return false;
    fn_7100133568(self, it);
    return true;
}
