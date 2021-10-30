#ifndef CICHLID_MAP_FUNC_HPP
#define CICHLID_MAP_FUNC_HPP

#include <cmath>
#include <cstdlib>
#include <vector>
#include <cichlid/utils/defs.hpp>
#include <cichlid/utils/exception.hpp>
#include <cichlid/utils/utils.hpp>

namespace CIC {

    double Haldane_rate(double dist);
    double Haldane_distance(double rate);
    
    double Kosambi_rate(double dist);
    double Kosambi_distance(double rate);

    double Felsenstein_rate(double dist, double param);
    double Felsenstein_distance(double rate, double param);

    double Rao_distance(double rate, double p);

    double Carter_distance(double rate);

    double Sturt_rate(double dist, double len);

}

#endif
