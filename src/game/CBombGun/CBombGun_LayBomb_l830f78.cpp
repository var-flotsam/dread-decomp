// CBombGun's unit (tools/tu_map.py unit 1299): lays a bomb (game/UnkBombLaying.h). Without a tweak track the
// bomb is the one the game's id table names at +0x980.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflStatics.h"
#include "game/UnkBombLaying.h"
#include "game/UnkGameManagerIdTable.h"
#include "reflected/CCharClassTweakBombCharClassTrack.h"
#include "types.h"

struct UnkRefl_fn_7100831358;
template <>
base::reflection::ReflectedObject* base::reflection::refl_FindTyped<UnkRefl_fn_7100831358>(void*);

extern const u64 g_unk_710164ac50;

struct UnkBomb_l830f78 {
    using Track = CCharClassTweakBombCharClassTrack;
    static const base::reflection::CClass* TrackClass() { return fn_7100d2d1d8(); }
    static base::global::CStrId& DefaultId() { return GameManagerIdTable().field_0x980; }
    static base::reflection::ReflectedObject* FindMovement(void* entity) {
        return base::reflection::refl_FindTyped<UnkRefl_fn_7100831358>(entity);
    }
    static const u64& Key() { return g_unk_710164ac50; }
};

bool fn_7100830f78(UnkBombLayingGun* self) {
    return LayBomb<UnkBomb_l830f78>(self);
}
