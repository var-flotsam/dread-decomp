// CCharClassCollisionComponent (unit 1205): looks a collision material up by string id in the component's table, with a
// default material when the id is missing.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkCharClassCollision_ovb0107.h"
#include "types.h"

using base::global::CStrId;
using game::logic::collision::EColMat;

static inline bool Has(const base::global::CRntSmallDictionary<CStrId, EColMat>& table, const CStrId& key) {
    return table.Find(key) != table.End();
}

u32 fn_710079a8b8(UnkCharClassCollision_ovb0107* self, void* key) {
    const CStrId& id = *static_cast<const CStrId*>(key);
    return static_cast<u32>(Has(self->mExplicitCollisionMaterials, id) ? *self->mExplicitCollisionMaterials.Find(id)
                                                                      : self->eDefaultCollisionMaterial);
}
