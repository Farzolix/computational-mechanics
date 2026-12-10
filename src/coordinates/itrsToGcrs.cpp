#include "coordinates/itrsToGcrs.hpp"

Transformation itrsToGcrs(const Time<Scale::UTC>& utc, const EopProvider& provider) {
    return gcrsToItrs(utc, provider).inverse();
}