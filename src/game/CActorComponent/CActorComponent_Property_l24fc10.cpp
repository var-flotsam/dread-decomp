// CActorComponent's unit (tools/tu_map.py unit 342): the actor component's property handler: runs a virtual
// for three keys, sets the enabled flag (switching the component on or off), or looks a member up by name.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkPropS7.h"
#include "base/core/CBaseObject.h"
#include "base/global/CRntFile.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/UnkClassEntry.h"
#include "game/UnkComponent.h"
#include "types.h"

using namespace unk_prop;
using base::reflection::CClass;
using base::reflection::ReflectedObject;

// The entity the component belongs to, as far as the enabled state depends on it.
struct UnkEntity_l24fc10 {
    u8 pad_0x0[0x1a8];
    void* field_0x1a8;
    bool field_0x1b0;
    u8 pad_0x1b1[3];
    bool field_0x1b4;

    bool IsOn() const { return field_0x1b4 && (!field_0x1b0 || field_0x1a8 != nullptr); }
};

struct UnkActorComponent_l24fc10 : ReflectedObject {
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8(void* stream);
    virtual void vf_0xc0(void* stream);
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual void vf_0xe8();
    virtual void vf_0xf0();
    virtual void vf_0xf8();
    virtual void vf_0x100();
    virtual void vf_0x108();
    virtual void vf_0x110();

    u8 pad_0x8[0x10];
    UnkEntity_l24fc10* entity;  // 0x18
    bool enabled;               // 0x20

    bool IsOn() const { return enabled && entity && entity->IsOn(); }
};

// CLEANUP(steering): union: the lifetime of the property test's temporary
u32 fn_710024fc10(UnkBaseComponent* component, UnkComponentProp* prop) {
    UnkActorComponent_l24fc10* self = reinterpret_cast<UnkActorComponent_l24fc10*>(component);
    UnkProp* p = reinterpret_cast<UnkProp*>(prop);
    if (Is(p, GameManagerIdTable().field_0x2008)) {
        self->vf_0xb8(p->stream);
        return 1;
    }
    if (Is(p, GameManagerIdTable().field_0x2010)) {
        self->vf_0xc0(p->stream);
        return 1;
    }
    if (Is(p, GameManagerIdTable().field_0x8c8)) {
        self->vf_0x58();
        return 1;
    }
    if (Is(p, GameManagerIdTable().field_0x1fc8)) {
        bool value = false;
        CRntFile_Read(reinterpret_cast<base::global::CRntFile*>(p->stream), &value, 1, 1);
        const bool enabled = value;
        if (self->enabled != enabled) {
            const bool was_on = self->IsOn();
            self->enabled = enabled;
            const bool is_on = self->IsOn();
            if (was_on != is_on) {
                if (!was_on)
                    self->vf_0x108();
                else
                    self->vf_0x110();
            }
        }
        return 1;
    }
    if (Is(p, GameManagerIdTable().field_0x2058)) {
        const char* name;
        CRntFile_ReadCString(p->stream, &name);
        u64 hash = StringCrc64(name, __builtin_strlen(name));
        auto& fields = reinterpret_cast<base::global::CRntSmallDictionary<u64, UnkClassEntry>&>(
            const_cast<CClass*>(self->refl_GetDynamicClass())->m_fields);
        UnkClassEntry* found = fields.Find(hash);
        fn_7100023d2c(reinterpret_cast<UnkNode_ldb40dc*>(self),
                      reinterpret_cast<UnkNodeField*>(found != fields.End() ? found : nullptr),
                      reinterpret_cast<base::global::CRntFile*>(p->stream));
        return 1;
    }
    return 2;
}
