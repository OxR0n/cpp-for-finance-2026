#include "CallOption.h"
#include <algorithm>

double CallOption::payoff(double z) const
{
    return std::max(0.0, z - getStrike());
}
