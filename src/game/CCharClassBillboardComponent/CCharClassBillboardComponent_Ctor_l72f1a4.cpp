// CCharClassBillboardComponent unit: fn_710072f1a4 is a component's constructor on the component base
// (fn_71011acd10): the vtable, its default distances and scales, empty file-path and string ids, and
// two growable arrays (allocation flags 0xf).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CCharClassBillboardComponent.h"
#include "game/CCharClassComponent.h"
#include "game/UnkBillboardComponent_l72f1a4.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

struct UnkStruct_71008bca30;
struct UnkItemBase_71011a91c4;

static_assert(__builtin_offsetof(UnkBillboardComponent_l72f1a4, fSoundImpactRadiusMaxAtt) == 0x160, "layout");

void fn_710072f1a4(UnkBillboardComponent_l72f1a4* self) {
    fn_71011acd10(reinterpret_cast<UnkStruct_71008bca30*>(self));
    self->iPoolSize = 0;
    self->vtable = g_unk_7101a6d578 + 0x10;
    self->field_0x5c = 20.0f;
    self->field_0x60 = 10.0f;
    new (&self->sPath) CFilePathStrId("", true);
    self->sBgPath.data = nullptr;
    if (!g_file_path_pool)
        base::global::EnsureFilePathPool();
    self->sBgPath.data = &g_file_path_pool->empty;
    self->field_0x78 = 1;
    self->field_0x7c = 1;
    self->field_0x80 = 1.0f;
    self->field_0x84 = 1.0f;
    self->field_0x88 = 1.0f;
    self->field_0x8c = 0;
    self->field_0x90 = 0;
    self->field_0x94 = 0;
    self->field_0x98 = 0;
    self->field_0x9c = 1.0f;
    self->field_0xa0 = 0;
    new (&self->sBillboardDefaultLoop) CStrId("", true);
    new (&self->sBillboardMotionDefaultLoop) CStrId("", true);
    self->field_0xb8 = 10.0f;
    new (&self->sGroupMotionDefaultLoop) CStrId("", true);
    self->field_0xc8 = 30.0f;
    self->bUseRotation = false;
    new (&self->field_0xd0) CStrId("", true);
    new (&self->field_0xd8) CStrId("", true);
    new (&self->field_0xe0) base::global::CRntVector<UnkItemBase_71011a91c4*>(0xf);
    new (&self->field_0x108) base::global::CRntVector<UnkItemBase_71011a91c4*>(0xf);
    new (&self->sSoundLoopLot) CStrId("", true);
    self->fSoundLoopLotAmountPct = 0.2f;
    new (&self->sSoundLoopLit) CFilePathStrId("", true);
    self->fSoundLoopAttMinDist = 300.0f;
    self->fSoundLoopAttMaxDist = 1000.0f;
    new (&self->sSoundImpactBase) CStrId("", true);
    self->iSoundImpactCount = 1;
    self->fSoundImpactRadiusMinAtt = 500.0f;
    self->fSoundImpactRadiusMaxAtt = 2000.0f;
    self->field_0x18 = 2500;
}
