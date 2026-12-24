// CScorpiusMovingPoisonousGasAttack: its copy constructor (fn_7100688f90) and move constructor
// (fn_71006890f0), both the implicit copy. Inferred names, layouts and comments are unchecked unless marked.
#include "game/AnimationListenerCopy.h"
#include "reflected/CScorpiusMovingPoisonousGasAttack.h"

#include <new>

void fn_7100688f90(CScorpiusMovingPoisonousGasAttack* self, const CScorpiusMovingPoisonousGasAttack* other) {
    new (self) CScorpiusMovingPoisonousGasAttack(*other);
}

void fn_71006890f0(CScorpiusMovingPoisonousGasAttack* self, const CScorpiusMovingPoisonousGasAttack* other) {
    new (self) CScorpiusMovingPoisonousGasAttack(*other);
}
