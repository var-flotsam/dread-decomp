#pragma once

// Reading a reflected object's fields: the field count, then for each field its name, the id of the pointed-to
// object's type when the field is a pointer, and its value. Each unit that reads objects (the binary files, the
// GUI definitions, the blackboard) has its own copy over its own value reader, described by a `Format`:
//   Read(reader, kind, ref)              reads the next value into `ref`
//   BeginObject(target, cls, count)      0 on failure
//   BeginField(target, cls, field, type) 0 on failure, 1 to read the value, 2 to skip it
//   ReadValue(self, type, dynamic_type)  0 on failure, 1 when read
//   EndField(target, field), EndObject(target, cls)
//   SkipValue(self, type)
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/animation/CBlendSpaceResource.h"
#include "base/global/CName.h"
#include "base/reflection/CClass.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkTU83.h"
#include "types.h"

struct UnkReadTarget;
struct UnkFieldInfo_71000e7354;
struct UnkTypedRefWriter;
struct UnkTypedRefWriterPosView;
struct UnkWriterField_f1520;
bool fn_71000e7354(const UnkFieldInfo_71000e7354* self);  // whether the field can be written
bool fn_71000f05ec(UnkTypedRefWriterPosView* self);
u32 fn_71000f07e4(char* p0);
s32 fn_71000f0ad8(UnkReadTarget* self, const base::reflection::CClass* cls, const base::reflection::CVariable* field,
                  const base::reflection::CType* type);
bool fn_71000f1520(UnkTypedRefWriter* self, UnkWriterField_f1520* field);

// The parse context (UnkParseContext) as the field reader uses it.
struct UnkObjectParseContext {
    u8 pad_0x0[0x10];
    void* filter_owner;                                                  // 0x10
    bool (*filter)(void* owner, const base::reflection::CVariable* field);  // 0x18: the fields to read; null for all
    u8 pad_0x20[0x10];
    void* reader;           // 0x30
    UnkReadTarget* target;  // 0x38

    bool Accepts(const base::reflection::CVariable* field) const { return !filter || filter(filter_owner, field); }
};

namespace base::reflection {

inline bool IsPointerType(const CType* type) {
    return fn_710009d50c(reinterpret_cast<const ReflectedObject*>(type)->refl_GetDynamicClass(),
                         reinterpret_cast<const CType*>(fn_710009bedc()));
}

// Reads the next value into the T at `value`.
template <class Format, class T>
inline void ReadNext(void* reader, u32 kind, void* value) {
    UnkTypedRef ref = {ValueType<T>(), value};
    Format::Read(reader, kind, &ref);
}

// The class's field under the hash of its name, or null.
inline const CVariable* FindFieldByHash(const CClass* cls, const u64& name) {
    const CVariable* field = cls->m_fields.Find(name);
    return field == cls->m_fields.End() ? nullptr : field;
}

// A Format's steps on the read target, as the units with an UnkReadTarget share them.
struct UnkReadTargetSteps {
    static s32 BeginObject(UnkReadTarget* target, const CClass* cls, u32 count) {
        return reinterpret_cast<s32 (*)(UnkReadTarget*, const CClass*, u32)>(&fn_71000f05ec)(target, cls, count);
    }
    static s32 BeginField(UnkReadTarget* target, const CClass* cls, const CVariable* field, const CType* type) {
        return fn_71000f0ad8(target, cls, field, type);
    }
    static s32 EndField(UnkReadTarget* target, const CVariable* field) {
        return reinterpret_cast<s32 (*)(UnkReadTarget*, const CVariable*)>(&fn_71000f1520)(target, field);
    }
    static s32 EndObject(UnkReadTarget* target, const CClass* cls) {
        return reinterpret_cast<s32 (*)(UnkReadTarget*, const CClass*)>(&fn_71000f07e4)(target, cls);
    }
};

template <class Format>
static inline s32 ReadObjectFields(UnkObjectParseContext* self, const CClass* cls) {
    u32 count = 0;
    ReadNext<Format, u32>(self->reader, 2, &count);
    s32 result = Format::BeginObject(self->target, cls, count);
    if (result == 0)
        return result;
    for (u32 i = 0; i < count; ++i) {
        u64 name = (u64)-1;
        ReadNext<Format, base::global::CName>(self->reader, 0, &name);
        const CVariable* field = FindFieldByHash(cls, name);
        // A pointer's value is preceded by the id of the type it points to.
        const CType* type = nullptr;
        if (IsPointerType(field->type)) {
            u64 id = (u64)-1;
            ReadNext<Format, base::global::CName>(self->reader, 1, &id);
            if (id != (u64)-1)
                type = reinterpret_cast<const CType*>(fn_71000a5118(g_unk_7101d4c8d0, &id));
        }
        bool accepted = self->Accepts(field);
        bool writable = fn_71000e7354(reinterpret_cast<const UnkFieldInfo_71000e7354*>(field));
        if (accepted && writable) {
            s32 status = Format::BeginField(self->target, cls, field, type);
            if (status != 2) {
                if (status == 1) {
                    status = Format::ReadValue(self, field->type, type);
                    if (status == 1)
                        status = Format::EndField(self->target, field);
                }
                if (status == 0)
                    return status;
                continue;
            }
        }
        Format::SkipValue(self, type ? type : field->type);
    }
    return Format::EndObject(self->target, cls);
}

}  // namespace base::reflection
