#include "PutOption.h"
#include <algorithm>

double PutOption::payoff(double z) const
{
    return std::max(0.0, getStrike() - z);
}
