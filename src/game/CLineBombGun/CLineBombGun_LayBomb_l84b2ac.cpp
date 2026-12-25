// CLineBombGun's unit (tools/tu_map.py unit 1307): lays a line bomb (game/UnkBombLaying.h). Without a tweak
// track the bomb is the one the game's id table names at +0x1638.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflStatics.h"
#include "game/UnkBombLaying.h"
#include "game/UnkGameManagerIdTable.h"
#include "reflected/CCharClassTweakLineBombCharClassTrack.h"
#include "types.h"

struct UnkRefl_fn_710084b690;
template <>
base::reflection::ReflectedObject* base::reflection::refl_FindTyped<UnkRefl_fn_710084b690>(void*);

extern const u64 g_unk_710164acf8;

struct UnkLineBomb_l84b2ac {
    using Track = CCharClassTweakLineBombCharClassTrack;
    static const base::reflection::CClass* TrackClass() { return Track::refl_GetClass(); }
    static base::global::CStrId& DefaultId() {
        return reinterpret_cast<base::global::CStrId&>(GameManagerIdTable().pad_0x0[0x1638]);
    }
    static base::reflection::ReflectedObject* FindMovement(void* entity) {
        return base::reflection::refl_FindTyped<UnkRefl_fn_710084b690>(entity);
    }
    static const u64& Key() { return g_unk_710164acf8; }
};

bool fn_710084b2ac(UnkBombLayingGun* self) {
    return LayBomb<UnkLineBomb_l84b2ac>(self);
}
