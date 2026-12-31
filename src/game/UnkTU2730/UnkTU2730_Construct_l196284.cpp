// From unit 2730 of tools/tu_map.py: the cutscene manager's constructor. It sets up its containers, the
// white-texture quad node, registers two callbacks and makes sure the helper singleton exists.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/StrIdInline.h"
#include "base/UnkAtExit.h"
#include "base/UnkCloneRecords.h"
#include "engine/scene/UnkToggle.h"
#include "game/UnkGameManager.h"
#include "game/UnkQuadNode_ovb0259.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU287.h"
#include "game/UnkTU441.h"
#include "game/UnkTU57.h"
#include "game/UnkTU852.h"
#include "game/CPhotoModeCameraCtrl.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntVector;
using base::global::CStrId;

extern char g_unk_7101cb5300[];
struct UnkIdHolder_b0188;
struct UnkVisorHud_b0261;
void fn_710119a50c(UnkIdHolder_b0188* self);
void fn_710119a5d8(UnkIdHolder_b0188* self);
void fn_7100dfe144(char* p0, char* p1);
void fn_7100dfe254(char* p0, char* p1);
char* fn_7100ddbcec(char*);
void fn_7100ddbd18(UnkVisorHud_b0261* self);
void fn_7100141e6c(void* self, void* old);
extern char* g_unk_7172a0bca8;  // the helper singleton

struct UnkCallbackPair {
    void* object;
    void* function;
};

struct UnkAllocList {
    void* vtable;
    u32 count;
    void* head;
    void* tail;
    base::IAllocator* allocator;
    u32 flags;
    u8 pad_0x2c[4];
};

struct UnkCutsceneManagerCtor {
    void* vtable;                    // 0x0
    CRntVector<void*> first;         // 0x8
    CRntVector<void*> second;        // 0x30
    u64 field_0x58;                  // 0x58
    UnkAllocList list_a;             // 0x60
    UnkAllocList list_b;             // 0x90
    u64 field_0xc0;
    u64 field_0xc8;
    u64 field_0xd0;
    u32 field_0xd8;
    u8 pad_0xdc[4];
    CRntVector<void*> third;         // 0xe0
    UnkQuadNode_ovb0259* white;      // 0x108
    u32 field_0x110;
    u8 pad_0x114[4];
    u8 name[0x30];                   // 0x118
    u8 text[0xae8 - 0x148];          // 0x148
    base::UnkStrIdVec unplayed;      // 0xae8
    u32 field_0xb10;
    u16 field_0xb14;
    bool field_0xb16;
    CStrId section;                  // 0xb18
    CRntVector<void*> fourth;        // 0xb20
};

// A new quad node with the texture at `path`, added to the render manager on layer 2.
static inline UnkQuadNode_ovb0259* CreateQuadNode(UnkRenderManager* render, const CFilePathStrId& path) {
    UnkQuadNode_ovb0259* created = nullptr;
    fn_710035d9e0(render->field_0x218, &path, &created, &CStrId::Empty());
    fn_7100219ae0(render, reinterpret_cast<UnkSceneNode*>(created), 2);
    return created;
}

// Makes the slot own `node`, letting go of the one it held.
static inline void ResetNode(UnkQuadNode_ovb0259** slot, UnkQuadNode_ovb0259* node) {
    UnkQuadNode_ovb0259* old = *slot;
    *slot = node;
    if (old)
        fn_7100141e6c(slot, old);
}

// CLEANUP(steering): inlining: the StrIdInline path constructor is inlined here (always_inline)
void fn_7101196284(UnkCutsceneManagerCtor* self) {
    self->vtable = g_unk_7101cb5300 + 0x10;
    new (&self->first) CRntVector<void*>(0xf);
    new (&self->second) CRntVector<void*>(0xf);
    self->field_0x58 = 0;
    self->list_a.vtable = g_unk_7101a4d918 + 2;
    self->list_a.count = 0;
    self->list_a.head = nullptr;
    self->list_a.tail = nullptr;
    self->list_a.allocator = GetDefaultAllocator();
    self->list_a.flags = 0x13;
    self->list_b.vtable = g_unk_7101a4d918 + 2;
    self->list_b.count = 0;
    self->list_b.head = nullptr;
    self->list_b.tail = nullptr;
    self->list_b.allocator = GetDefaultAllocator();
    self->list_b.flags = 0x13;
    self->field_0xc0 = 0;
    self->field_0xc8 = 0;
    self->field_0xd0 = 0;
    self->field_0xd8 = 0;
    new (&self->third) CRntVector<void*>(0xf);
    self->white = nullptr;
    self->field_0x110 = 0;
    fn_710007e6c4(self->name);
    fn_71009ca9fc(reinterpret_cast<base::input::InputListener*>(self->text), "CutsceneManager", 0xc03);
    self->unplayed.data = nullptr;
    self->unplayed.count = 0;
    self->unplayed.capacity = 0;
    self->unplayed.step = 10;
    self->unplayed.field_0x14 = true;
    self->unplayed.flags = 0xf;
    self->unplayed.allocator = GetDefaultAllocator();
    self->field_0xb10 = 0x10000;
    self->field_0xb14 = 0;
    self->field_0xb16 = true;
    new (&self->section) CStrId();
    new (&self->fourth) CRntVector<void*>(0xf);

    UnkQuadNode_ovb0259* white = CreateQuadNode(
        g_unk_7101d47300, CFilePathStrId(base::global::StrIdInline(), "gui/textures/white.bctex", true));
    ResetNode(&self->white, white);
    fn_710020ad90(self->white->node, -0x4a38);
    fn_710020ac34(reinterpret_cast<UnkToggle*>(self->white->node), false);
    self->section = g_unk_7172a0bc98;

    {
        UnkGameManager* manager = g_unk_7101d47310;
        UnkCallbackPair callback = {self, reinterpret_cast<void*>(fn_710119a50c)};
        fn_7100dfe144(reinterpret_cast<char*>(manager), reinterpret_cast<char*>(&callback));
    }
    {
        UnkGameManager* manager = g_unk_7101d47310;
        UnkCallbackPair callback = {self, reinterpret_cast<void*>(fn_710119a5d8)};
        fn_7100dfe254(reinterpret_cast<char*>(manager), reinterpret_cast<char*>(&callback));
    }

    char* helper = g_unk_7172a0bca8;
    if (!helper) {
        helper = static_cast<char*>(AllocateObject(0x30, 0x3f));
        fn_7100ddbcec(helper);
        g_unk_7172a0bca8 = helper;
    }
    fn_7100ddbd18(reinterpret_cast<UnkVisorHud_b0261*>(helper));
}
