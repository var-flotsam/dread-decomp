// Unit 2505 (game::logic::collision): reads a collider record from a stream, creates the collider it
// names, configures it, reads its shape and returns the record. Names and layouts are placeholders.
#include <new>

#include "base/UnkNoArg.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU2507.h"
#include "game/UnkTU365.h"
#include "game/UnkTU56.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkList_l289ec0;
struct UnkObj_l289ec0;
struct UnkNameRef_l289ec0;
struct UnkShapeOwner;

UnkObj_l289ec0* fn_7100289ec0(UnkList_l289ec0* self, void* owner, const UnkNameRef_l289ec0* ref);
void fn_7100d462b4(UnkNoArg, UnkShapeOwner* owner, void* stream);

struct UnkLoader_ld45fd8 {
    u8 pad_0x0[0x10];
    void* owner;  // 0x10
};

struct UnkCollider_ld45fd8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30(bool on);
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50(u8 value);
    virtual void vf_0x58();
    virtual void vf_0x60(u32 mode);
};

struct UnkColliderRecord_ld45fd8 {
    CStrId name;                    // 0x0
    CStrId group;                   // 0x8
    CStrId type;                    // 0x10
    u16 field_0x18;                 // 0x18
    u32 field_0x1c;                 // 0x1c
    u32 kind;                       // 0x20
    UnkCollider_ld45fd8* collider;  // 0x28

    UnkColliderRecord_ld45fd8(const CStrId& n, const CStrId& g, const CStrId& t, u32 k, UnkCollider_ld45fd8* c)
        : name(n), group(g), type(t), field_0x18(1), field_0x1c(0), kind(k), collider(c) {}
};

// The collision manager, created on first use.
static inline UnkManager_7100863a8c* Manager() {
    UnkManager_7100863a8c* m = g_unk_71726a4788;
    if (!m) {
        m = static_cast<UnkManager_7100863a8c*>(AllocateObject(0x6b0, 0x3f));
        fn_7100d46804(m);
        g_unk_71726a4788 = m;
    }
    return m;
}

UnkColliderRecord_ld45fd8 fn_7100d45fd8(UnkLoader_ld45fd8* self, base::global::CRntFile* stream, bool enabled) {
    const char* name;
    const char* group;
    const char* type_name;
    const char* kind_name;
    bool flag_a;
    u8 flag_b;
    CRntFile_ReadCString(stream, &name);
    CRntFile_ReadCString(stream, &group);
    CRntFile_ReadCString(stream, &type_name);
    CRntFile_ReadCString(stream, &kind_name);
    CRntFile_Read(stream, &flag_a, 1, 1);
    CRntFile_Read(stream, &flag_b, 1, 1);

    UnkCollider_ld45fd8* collider;
    alignas(8) u8 lookup_storage[sizeof(CStrId)];
    {
        UnkManager_7100863a8c* manager = Manager();
        void* owner = self->owner;
        CStrId* lookup = new (lookup_storage) CStrId(name, true);
        collider = reinterpret_cast<UnkCollider_ld45fd8*>(
            fn_7100289ec0(reinterpret_cast<UnkList_l289ec0*>(manager), owner,
                          reinterpret_cast<const UnkNameRef_l289ec0*>(lookup)));
        lookup->~CStrId();
    }
    u32 kind = 0;
    if (*kind_name) {
        CRntString text(kind_name);
        kind = fn_7100d4bc00(&text);
    }
    collider->vf_0x30(enabled);
    collider->vf_0x60(kind);
    fn_7100d35a98(reinterpret_cast<UnkEntry*>(collider), flag_a);
    collider->vf_0x50(flag_b);
    CStrId type_id(type_name, true);
    fn_7100d462b4(UnkNoArg(), reinterpret_cast<UnkShapeOwner*>(collider), stream);
    return UnkColliderRecord_ld45fd8(CStrId(name, true), CStrId(group, true), type_id, kind, collider);
}
