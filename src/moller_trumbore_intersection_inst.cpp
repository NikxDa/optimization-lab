#include "moller_trumbore_intersection.h"
#include "moller_trumbore_intersection.cpp"

namespace geom {

// Explicit template instantiations for float and dimensions 2, 3
template class MollerTrumboreIntersection<float, 2>;
template class MollerTrumboreIntersection<float, 3>;

}
