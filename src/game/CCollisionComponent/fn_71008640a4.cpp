// The collision container's lookups (game/UnkCollisionRecord.h): by name, the object of the first
// record whose first id is `name`, refreshed first through the container's vf_0x170 when the
// record's flag (the low byte of +0x18) is set, or null; and an object's record index
// (fn_710086427c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkCollisionRecord.h"

typedef void (*UnkCollisionRefresh)(UnkCollisionContainer* self, UnkCollisionRecord* record, s32 a);

UnkCollisionObject* fn_71008640a4(UnkCollisionContainer* self, const base::global::CStrId* name) {
    for (u32 i = 0; i < self->records.count; ++i) {
        UnkCollisionRecord* record = &self->records.data[i];
        if (record->field_0x0.data == name->data) {
            if (static_cast<u8>(record->field_0x18))
                (*reinterpret_cast<UnkCollisionRefresh**>(self))[0x170 / 8](self, record, 0);
            return record->field_0x28;
        }
    }
    return nullptr;
}

// The index of the record holding `object`, or -1.
s32 fn_710086427c(UnkCollisionContainer* self, const UnkCollisionObject* object) {
    for (u32 i = 0; i < self->records.count; ++i)
        if (self->records.data[i].field_0x28 == object)
            return i;
    return -1;
}

// The second id of the object's record, or the global empty id.
const base::global::CStrId* fn_7100864018(UnkCollisionContainer* self, const UnkCollisionObject* object) {
    if (object) {
        for (u32 i = 0; i < self->records.count; ++i) {
            UnkCollisionRecord& record = self->records.data[i];
            if (record.field_0x28 == object)
                return reinterpret_cast<const base::global::CStrId*>(&record.field_0x8);
        }
    }
    return &base::global::CStrId::Empty();
}

// The same lookup by the record's second id (fn_7100864194).
UnkCollisionObject* fn_7100864194(UnkCollisionContainer* self, const base::global::CStrId* name) {
    for (u32 i = 0; i < self->records.count; ++i) {
        UnkCollisionRecord* record = &self->records.data[i];
        if (record->field_0x8.data == name->data) {
            if (static_cast<u8>(record->field_0x18))
                (*reinterpret_cast<UnkCollisionRefresh**>(self))[0x170 / 8](self, record, 0);
            return record->field_0x28;
        }
    }
    return nullptr;
}

// The object of record `index` (refreshed first as above), or null past the last record.
UnkCollisionObject* fn_710086420c(UnkCollisionContainer* self, u32 index) {
    if (index < self->records.count) {
        UnkCollisionRecord* record = &self->records.data[index];
        if (static_cast<u8>(record->field_0x18))
            (*reinterpret_cast<UnkCollisionRefresh**>(self))[0x170 / 8](self, record, 0);
        return record->field_0x28;
    }
    return nullptr;
}
