// Sets the reflected value stored under a key: when the key is present and its current value
// accepts the new one in place, nothing else happens; otherwise the value is stored through the
// map's insert, the owner is marked dirty and its listener is notified.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/reflection.h"
#include "base/reflection/CClass.h"
#include "base/reflection/CType.h"
#include "base/reflection/CTypedValue.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::CTypedValue;

struct UnkDirtyFlag_7100332c80 {
    u8 pad[0x60];
    u8 field_0x60;
};

class UnkListener_7100332c80 {
public:
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38(void* owner, const u64* key, base::reflection::UnkTypedRef* value);
};

struct UnkValueMap_7100332c80 {
    u64 field_0x0;
};

struct UnkKeyedValues_7100332c80 {
    void* vtable;
    UnkListener_7100332c80* listener;
    UnkDirtyFlag_7100332c80* field_0x10;
    UnkValueMap_7100332c80 map;  // +0x18
    CTypedValue* values;
    u64* keys;
    u32 count;
    u8 pad_0x34[0x50 - 0x34];
    u8 dirty;

    CTypedValue* End() { return &values[count]; }
    CTypedValue* Find(const u64* key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == *key)
                return &values[i];
        return End();
    }
};

void fn_7100332dc4(UnkValueMap_7100332c80* map, const u64* key, const base::reflection::UnkTypedRef* value);

void fn_7100332c80(UnkKeyedValues_7100332c80* self, const u64* key, const base::reflection::UnkTypedRef* value) {
    base::reflection::UnkTypedRef dst;
    base::reflection::UnkTypedRef copy;
    CTypedValue* v = self->Find(key);
    if (v != self->End()) {
        const CType* type = v->type;
        if (type) {
            void* p = v->by_reference == 1 || type->m_size > 8 ? v->data : v;
            if (p) {
                fn_71000a16e0(&dst, type, p);
                if (CType_AreValuesEqual(reinterpret_cast<const char*>(type), &dst, value))
                    return;
            }
        }
    }
    fn_7100332dc4(&self->map, key, value);
    self->dirty = 1;
    if (self->field_0x10)
        self->field_0x10->field_0x60 = 1;
    UnkListener_7100332c80* l = self->listener;
    fn_71000a1760(&copy, value);
    l->vf_0x38(self, key, &copy);
}
