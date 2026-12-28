// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/UnkAtExit.h"
#include "base/core/AssetName.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/CCollider.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "base/UnkPooledStrId.h"
#include "game/UnkEntry.h"

struct UnkList_l289ec0;
struct UnkObj_l289ec0;
struct UnkNameRef_l289ec0;

// The POLYCOLLECTION2D shape (0x120 bytes), as far as this function uses it.
struct Unk2_7100ca08b8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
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
    virtual void vf_0x88(u32 value);
};

// The collider the manager creates for the group.
struct Unk1_7100ca08b8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30(bool flag);
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60(u32 flags);

    u8 pad_0x8[0x34];
    bool field_0x3c;  // 0x3c
};

struct UnkBreakableTileGroup_7100ca08b8 {
    u8 pad_0x0[0xcc];
    u32 field_0xcc;  // 0xcc
    Unk1_7100ca08b8* field_0xd0;  // 0xd0
    Unk2_7100ca08b8* field_0xd8;  // 0xd8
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

static inline Unk1_7100ca08b8* CreateCollider(UnkManager_7100863a8c* manager, void* owner, const base::global::CStrId& name) {
    return reinterpret_cast<Unk1_7100ca08b8*>(fn_7100289ec0(reinterpret_cast<UnkList_l289ec0*>(manager), owner, reinterpret_cast<const UnkNameRef_l289ec0*>(&name)));
}

static inline Unk2_7100ca08b8* NewPolygonCollectionShape() {
    void* mem = AllocateObject(0x120, 7);
    fn_7100d62b04(mem);
    return static_cast<Unk2_7100ca08b8*>(mem);
}

// Creates the group's collider and its polygon collection shape.
void fn_7100ca08b8(UnkBreakableTileGroup_7100ca08b8* self) {
    static base::global::CStrId s_name("CBreakableTileGroup", true);
    self->field_0xd0 = CreateCollider(Manager(), self, base::global::CStrId(s_name));
    self->field_0xd0->vf_0x30(true);
    fn_7100d35a98(reinterpret_cast<UnkEntry*>(self->field_0xd0), false);
    self->field_0xd0->field_0x3c = true;
    self->field_0xd0->vf_0x60(0x8000a);
    Unk1_7100ca08b8* collider = self->field_0xd0;
    Unk2_7100ca08b8* shape = NewPolygonCollectionShape();
    CCollider_SetShape(reinterpret_cast<UnkColliderShapeHolder_b46a3*>(collider), reinterpret_cast<UnkColliderShape_b46a3*>(shape), true);
    self->field_0xd8 = shape;
    if (shape)
        shape->vf_0x88(self->field_0xcc);
}
