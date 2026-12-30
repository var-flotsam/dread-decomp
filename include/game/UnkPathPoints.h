#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "game/UnkPathBox.h"
#include "types.h"

// Another view of SLogicPathNode (reflected/SLogicPathNode.h), 0x20 bytes, whose slot 0x18 returns its position.
// UnkPathPoint_7100658310 (game/UnkRedenkiPath_ovb0084.h) is a view without the size.
struct UnkLogicPathNode_7101059344 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const base::math::CVector3D* vf_0x18();  // the position
    u8 pad_0x8[0x18];
};

// Another view of SLogicSubPath (reflected/SLogicSubPath.h): its nodes and their cached bounds, which slot 0x38
// returns.
struct UnkPathPoints {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual const UnkPathBox* vf_0x38();
    base::global::CRntVector<UnkLogicPathNode_7101059344> points;
    bool dirty;  // 0x30
    UnkPathBox bounds;  // 0x34
};
static_assert(sizeof(UnkPathPoints) == 0x50, "UnkPathPoints layout");
