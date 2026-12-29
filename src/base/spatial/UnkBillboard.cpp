// From unit 243 of tools/tu_map.py (0x71001b4aac-0x71001b76ec, no reflected class): a renderable
// built like the cull view of UnkFrustumCull.cpp and the projector of UnkDecalProjector.cpp (the
// same header words and bounding sphere) that draws with the "mp_billboardmtl00" material, which
// suggests a billboard. fn_7100151110 allocates it and calls the constructor, fn_71001b4aac.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/math/Matrix44.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/UnkBillboard.h"
#include "game/UnkBillboardDrawable.h"
#include "game/UnkGlobal_710b372a98.h"
#include "game/UnkSphere.h"
#include "game/UnkTU211.h"
#include "game/UnkTU221.h"
#include "game/UnkTU228.h"
#include "game/UnkTU308.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

// The material: loaded by path from the resource manager g_unk_716e352450 and released to it (the
// declarations are src/base/spatial/UnkDecalProjector.cpp's, which sees the same resources).
struct UnkDecalResource;
struct UnkDecalResourceMgr;

// The identity matrix (a constant in .data, reached through the GOT).

void fn_7100196e64(UnkBillboardPart* self, UnkBillboardDrawable* drawable, void* a, void* b);

// Loads the "mp_billboardmtl00" material (releasing the one held before), resets the drawable's
// first matrix to the identity and marks the part.
void fn_71001b4de8(UnkBillboard* self) {
    static CFilePathStrId s_material("mp_billboardmtl00", true);
    UnkBillboardMaterial* old = self->material;
    self->SetMaterial(reinterpret_cast<UnkBillboardMaterial*>(fn_710019ffe8(g_unk_716e352450, &s_material, true)));
    if (old)
        fn_71001a080c(g_unk_716e352450, reinterpret_cast<UnkDecalResource*>(old));
    self->Refresh();
    fn_710019b184(&self->drawable, 0, 0, &g_unk_7101a1a680);
    self->part.field_0x18 = 1;
}

// Values the billboards share, taken from the graphics system by the first one built (GOT-reached
// globals of the unit): a count, a pointer and the count divided by six.
extern u32 g_unk_716e5546f4;
extern u32 g_unk_716e5546f8;
extern void* g_unk_716e554700;
struct UnkGraphicsCounts {
    u8 pad_0x0[0x317af48];
    u32 field_0x317af48;
    u8 pad_0x317af4c[0x4];
    void* field_0x317af50;
};

// The empty id (the pool created first if there is none yet).
static inline void InitEmpty(CStrId* id) {
    id->data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    id->data = &g_string_pool->empty;
}

// The constructor: the header words, the sphere, the drawable and its part, zeroed state with a few
// scales of 1, the empty material id, default colours, then the shared values on first use.
void fn_71001b4aac(UnkBillboard* self) {
    self->field_0x0 = 0;
    self->field_0x4 = 0;
    self->field_0x8 = -1;
    self->field_0x18 = 0;
    self->field_0x10 = nullptr;
    fn_710021685c(&self->sphere);
    self->field_0x70 = false;
    self->field_0x78 = 0;
    fn_710019a4e8(&self->drawable, 1, 1);
    self->material = nullptr;
    fn_7100196e64(&self->part, &self->drawable, nullptr, nullptr);
    memset(self->block_0x1d0, 0, sizeof(self->block_0x1d0));
    UnkBillboardState& state = self->state;
    state.field_0x0 = false;
    state.frame = UnkBillboardFrame();
    state.field_0x54 = 0;
    state.field_0x58[0] = 0.0f;
    state.field_0x58[1] = 0.0f;
    state.field_0x58[2] = 1.0f;
    state.field_0x58[3] = 0.0f;
    state.field_0x58[4] = 0.0f;
    state.field_0x58[5] = 0.0f;
    self->params.Reset();
    self->field_0x2e0 = 0;
    InitEmpty(&self->field_0x2e8);
    self->field_0x2f0 = 0;
    self->field_0x2f4 = 0;
    self->field_0x2f8 = 5;
    self->field_0x2fc = {1.0f, 1.0f, 1.0f, 1.0f};
    self->field_0x30c = {0.5f, 0.5f, 0.5f, 0.8f};
    self->field_0x31c = {1.0f, 1.0f, 1.0f, 1.0f};
    self->field_0x32c[0] = 0.0f;
    self->field_0x32c[1] = 0.0f;
    self->field_0x32c[2] = 0.0f;
    self->field_0x32c[3] = 0.0f;
    self->field_0x32c[4] = 0.0f;
    self->field_0x32c[5] = 0.0f;
    self->field_0x344 = {1.0f, 0.0f};
    self->field_0x34c = {1.0f, 0.0f};
    self->field_0x354 = 1.0f;
    self->field_0x358 = 0;
    self->field_0x360 = 0;
    self->field_0x368 = 0;
    self->field_0x370 = false;
    self->field_0x371 = true;
    self->field_0x372 = 0;
    self->field_0x374 = 0;
    self->field_0x375 = false;
    self->field_0x0 = 0x800;
    self->field_0x4 = 1;
    self->field_0x10 = self;
    if (!g_unk_716e554700) {
        auto* gfx = reinterpret_cast<UnkGraphicsCounts*>(g_unk_710b372a98);
        u32 count = gfx->field_0x317af48;
        g_unk_716e5546f4 = count;
        g_unk_716e554700 = gfx->field_0x317af50;
        g_unk_716e5546f8 = count / 6;
    }
}
