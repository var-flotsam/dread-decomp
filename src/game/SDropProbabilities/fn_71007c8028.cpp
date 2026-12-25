// SDropProbabilities (reflected/SDropProbabilities.h): its copy constructor (fn_71007c8028) and move
// constructor (fn_71007c80d0), both implicit. The string id is copied or moved; the move leaves
// the source empty.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "game/SDropProbabilities.h"

#include <new>
#include <utility>

struct UnkStrIdField_71007c8028 {
    base::global::StringPoolEntry* data;

    UnkStrIdField_71007c8028(const UnkStrIdField_71007c8028& other) : data(other.data) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    UnkStrIdField_71007c8028(UnkStrIdField_71007c8028&& other) : data(other.data) {
        other.data = &g_string_pool->empty;
    }
};

// The class as these two functions copy it: its members, but for the id, which is moved too
// (base::global::CStrId has no move constructor), and the two offsets, which are copied one component at a time
// (base::math::Vector3), where the reflected type base::math::CVector3D is copied as one block.
struct DropProbabilitiesCopied {
    s32 iMinNumOfDroppedItems;                // 0x0
    s32 iMaxNumOfDroppedItems;                // 0x4
    s32 iMaxItemTypeMin;                      // 0x8
    s32 iMaxItemTypeMax;                      // 0xc
    f32 fNothingProbability;                  // 0x10
    f32 fLifeProbability;                     // 0x14
    f32 fLifeBigProbability;                  // 0x18
    f32 fMissileProbability;                  // 0x1c
    f32 fMissileBigProbability;               // 0x20
    f32 fPowerBombProbability;                // 0x24
    f32 fPowerBombBigProbability;             // 0x28
    s32 iXCellsToDrop;                        // 0x2c
    s32 iNumOfItemsToDropWithXCells;          // 0x30
    f32 fXParasiteYellowTypeProbability;      // 0x34
    f32 fXParasiteGreenTypeProbability;       // 0x38
    f32 fXParasiteRedTypeProbability;         // 0x3c
    f32 fXParasiteOrangeTypeProbability;      // 0x40
    f32 fXParasiteMiniNothingProbability;     // 0x44
    f32 fXParasiteMiniYellowTypeProbability;  // 0x48
    f32 fXParasiteMiniGreenTypeProbability;   // 0x4c
    f32 fMinDistance;                         // 0x50
    f32 fMaxDistance;                         // 0x54
    f32 fMaxZDisp;                            // 0x58
    UnkStrIdField_71007c8028 sNodeToDrop;     // 0x60
    base::math::Vector3 vNodeOffset;          // 0x68
    base::math::Vector3 vRawOffset;           // 0x74
    SDropProbabilities::SDir eDirToDrop;      // 0x80
    SDropProbabilities::SType eType;          // 0x84
    bool bStrictDir;                          // 0x88
    bool bForceAttract;                       // 0x89
    bool bAutomaticGrab;                      // 0x8a
};
static_assert(sizeof(DropProbabilitiesCopied) == sizeof(SDropProbabilities), "DropProbabilitiesCopied size");

void fn_71007c8028(DropProbabilitiesCopied* self, const DropProbabilitiesCopied* other) {
    new (self) DropProbabilitiesCopied(*other);
}

void fn_71007c80d0(DropProbabilitiesCopied* self, DropProbabilitiesCopied* other) {
    new (self) DropProbabilitiesCopied(std::move(*other));
}
