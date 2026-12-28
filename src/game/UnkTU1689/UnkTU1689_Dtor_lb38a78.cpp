// GUI::CMapMenuController's unit (tools/tu_map.py unit 1689): the controller's destructor. Its members go
// last to first: the four text panels, the named records, the value holders, the id lists, the strings and
// the counted references, then the display object container's destructor.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/UnkDestructors.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkTU1689.h"
#include "types.h"

using base::RefCounted;
using base::UnkRefPtrMember;
using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;

extern void* g_unk_7101a9c618[];
extern char g_unk_7101a9cbf8[];
extern char g_unk_7101a9cc50[];

struct UnkNamedWithRefId;
struct UnkNamedWithRefId2;
struct UnkKeyedStrIds;
void fn_7100b39640(UnkNamedWithRefId* self);
void fn_7100b39714(UnkNamedWithRefId2* self);
void fn_7100b39830(UnkKeyedStrIds* self);

// A string with inline storage: cleared, then destroyed.
struct UnkMenuInlineString_lb38a78 {
    CRntString str;
    u8 storage[0x48];

    ~UnkMenuInlineString_lb38a78() { CRntString_Clear(&str); }
};

// A text panel: a string and a string with inline storage.
struct UnkMenuPanel_lb38a78 {
    void** vtable;
    u8 pad_0x8[0x28 - 0x8];
    CRntString name;  // 0x28
    u8 pad_0x58[0x70 - 0x58];
    UnkMenuInlineString_lb38a78 text;  // 0x70
    u8 pad_0xe8[0xf8 - 0xe8];

    ~UnkMenuPanel_lb38a78() { vtable = g_unk_7101a9c8e0 + 2; }
};

// A panel with a string id.
struct UnkMenuIdPanel_lb38a78 : UnkMenuPanel_lb38a78 {
    CStrId id;  // 0xf8
    u8 pad_0x100[0x8];

    ~UnkMenuIdPanel_lb38a78() { vtable = g_unk_7101a9ca40 + 2; }
};

// The controller's value holders.
struct UnkMenuHolderTag_lb38a78;
template <>
struct base::UnkValueHolderTraits<UnkMenuHolderTag_lb38a78> {
    static char* vtable() { return g_unk_7101a9cbf8; }
};
using UnkMenuHolder_lb38a78 = base::UnkValueHolder<UnkMenuHolderTag_lb38a78>;

// A state machine: its states are not owned.
struct UnkMenuStateMachine_lb38a78 {
    char* vtable;
    u8 pad_0x8[0x8];
    void* current;   // 0x10
    void* previous;  // 0x18
    u32 count;       // 0x20
    u8 pad_0x24[0xb0 - 0x24];

    ~UnkMenuStateMachine_lb38a78() {
        vtable = g_unk_7101a9cc50 + 0x10;
        current = nullptr;
        previous = nullptr;
        count = 0;
    }
};

// A counted reference kept at a 4-byte boundary.
typedef RefCounted* UnkPackedRef_lb38a78 __attribute__((aligned(4)));

struct UnkMapMenuController_lb38a78 {
    void** vtable;
    u8 pad_0x8[0x238 - 0x8];
    UnkRefPtrMember field_0x238;
    UnkRefPtrMember field_0x240;
    UnkRefPtrMember field_0x248;
    UnkRefPtrMember field_0x250;
    UnkRefPtrMember field_0x258;
    u8 pad_0x260[0x8];
    UnkRefPtrMember field_0x268;
    u32 ref_count;                       // 0x270
    UnkPackedRef_lb38a78 refs[12];       // 0x274
    u8 pad_0x2d4[0x2d8 - 0x2d4];
    UnkRefPtrMember slots[24];           // 0x2d8
    u8 field_0x398[0x40];
    CRntString field_0x3d8;
    u8 pad_0x408[0x420 - 0x408];
    UnkMenuInlineString_lb38a78 field_0x420;
    CStrId field_0x498;
    CStrId field_0x4a0;
    CStrId field_0x4a8;
    u8 pad_0x4b0[0x8];
    CStrId field_0x4b8;
    u8 pad_0x4c0[0x4d0 - 0x4c0];
    UnkMenuInlineString_lb38a78 field_0x4d0;
    u8 pad_0x548[0x630 - 0x548];
    CRntString field_0x630;
    u8 pad_0x660[0x678 - 0x660];
    UnkMenuInlineString_lb38a78 field_0x678;
    u8 pad_0x6f0[0x710 - 0x6f0];
    CRntString field_0x710;
    u8 pad_0x740[0x758 - 0x740];
    UnkMenuInlineString_lb38a78 field_0x758;
    u8 pad_0x7d0[0x7e8 - 0x7d0];
    CRntString field_0x7e8;
    u8 pad_0x818[0x830 - 0x818];
    UnkMenuInlineString_lb38a78 field_0x830;
    u8 pad_0x8a8[0x8b8 - 0x8a8];
    CRntVector<CStrId> field_0x8b8;
    CStrId field_0x8e0;
    u8 pad_0x8e8[0x8];
    CRntVector<CStrId> field_0x8f0;
    UnkMenuStateMachine_lb38a78 states;  // 0x918
    UnkMenuHolder_lb38a78 holders[4];    // 0x9c8
    u8 pad_0xb88[0xba8 - 0xb88];
    u8 field_0xba8[0x108];
    u8 field_0xcb0[0x108];
    UnkMenuPanel_lb38a78 panel_0xdb8;
    UnkMenuPanel_lb38a78 panel_0xeb0;
    UnkMenuIdPanel_lb38a78 panel_0xfa8;
    UnkMenuPanel_lb38a78 panel_0x10b0;
};
static_assert(__builtin_offsetof(UnkMapMenuController_lb38a78, refs) == 0x274, "layout");
static_assert(__builtin_offsetof(UnkMapMenuController_lb38a78, field_0x398) == 0x398, "layout");
static_assert(__builtin_offsetof(UnkMapMenuController_lb38a78, field_0x8b8) == 0x8b8, "layout");
static_assert(__builtin_offsetof(UnkMapMenuController_lb38a78, states) == 0x918, "layout");
static_assert(__builtin_offsetof(UnkMapMenuController_lb38a78, holders) == 0x9c8, "layout");
static_assert(__builtin_offsetof(UnkMapMenuController_lb38a78, panel_0xdb8) == 0xdb8, "layout");
static_assert(__builtin_offsetof(UnkMapMenuController_lb38a78, panel_0x10b0) == 0x10b0, "layout");

void fn_7100b38a78(UnkMapMenuController_lb38a78* self) {
    self->vtable = g_unk_7101a9c618 + 2;
    self->panel_0x10b0.~UnkMenuPanel_lb38a78();
    self->panel_0xfa8.~UnkMenuIdPanel_lb38a78();
    self->panel_0xeb0.~UnkMenuPanel_lb38a78();
    self->panel_0xdb8.~UnkMenuPanel_lb38a78();
    fn_7100b39640(reinterpret_cast<UnkNamedWithRefId*>(self->field_0xcb0));
    fn_7100b39714(reinterpret_cast<UnkNamedWithRefId2*>(self->field_0xba8));
    for (int i = 3; i >= 0; --i)
        base::refl_ValueHolderDtor(&self->holders[i]);
    self->states.~UnkMenuStateMachine_lb38a78();
    self->field_0x8f0.Free();
    self->field_0x8e0.~CStrId();
    self->field_0x8b8.Free();
    self->field_0x830.~UnkMenuInlineString_lb38a78();
    self->field_0x7e8.~CRntString();
    self->field_0x758.~UnkMenuInlineString_lb38a78();
    self->field_0x710.~CRntString();
    self->field_0x678.~UnkMenuInlineString_lb38a78();
    self->field_0x630.~CRntString();
    self->field_0x4d0.~UnkMenuInlineString_lb38a78();
    self->field_0x4b8.~CStrId();
    self->field_0x4a8.~CStrId();
    self->field_0x4a0.~CStrId();
    self->field_0x498.~CStrId();
    self->field_0x420.~UnkMenuInlineString_lb38a78();
    self->field_0x3d8.~CRntString();
    fn_7100b39830(reinterpret_cast<UnkKeyedStrIds*>(self->field_0x398));
    self->slots[23].~UnkRefPtrMember();
    self->slots[22].~UnkRefPtrMember();
    self->slots[21].~UnkRefPtrMember();
    self->slots[20].~UnkRefPtrMember();
    self->slots[19].~UnkRefPtrMember();
    self->slots[18].~UnkRefPtrMember();
    self->slots[17].~UnkRefPtrMember();
    self->slots[16].~UnkRefPtrMember();
    self->slots[15].~UnkRefPtrMember();
    self->slots[14].~UnkRefPtrMember();
    self->slots[13].~UnkRefPtrMember();
    self->slots[12].~UnkRefPtrMember();
    self->slots[11].~UnkRefPtrMember();
    self->slots[10].~UnkRefPtrMember();
    self->slots[9].~UnkRefPtrMember();
    self->slots[8].~UnkRefPtrMember();
    self->slots[7].~UnkRefPtrMember();
    self->slots[6].~UnkRefPtrMember();
    self->slots[5].~UnkRefPtrMember();
    self->slots[4].~UnkRefPtrMember();
    self->slots[3].~UnkRefPtrMember();
    self->slots[2].~UnkRefPtrMember();
    self->slots[1].~UnkRefPtrMember();
    self->slots[0].~UnkRefPtrMember();
    for (u64 i = 0; i < self->ref_count; ++i)
        if (RefCounted* p = self->refs[i])
            if (--p->ref_count == 0)
                p->Delete();
    self->ref_count = 0;
    self->field_0x268.~UnkRefPtrMember();
    self->field_0x258.~UnkRefPtrMember();
    self->field_0x250.~UnkRefPtrMember();
    self->field_0x248.~UnkRefPtrMember();
    self->field_0x240.~UnkRefPtrMember();
    self->field_0x238.~UnkRefPtrMember();
    fn_71011d8e90(reinterpret_cast<UnkGuiContainer_l1d8e90*>(self));
}
