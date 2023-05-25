#include "stress_calculator.h"
#include "logger.h"

double StressCalculator::calculateMaxVonMises( const std::string &ccx_dat_filepath )
{
    Logger::getInstance().info( "Method \'calculateMaxVonMises\' has been started..." );
    std::ifstream dat( ccx_dat_filepath );

    Logger::getInstance().info( "Opening file... --- File: " + ccx_dat_filepath );

    if ( !dat.is_open() )
        throw std::runtime_error( "Cannot open file " + ccx_dat_filepath );

    std::string line;
    std::getline( dat, line );

    int elem = 0,
        integ_pnt = 0;

    double Sxx = 0,
           Syy = 0,
           Szz = 0,
           Sxy = 0,
           Sxz = 0,
           Syz = 0;

    double von_mises_max = 0,
           von_mises = 0;

    bool isFirstIter = true;

    Logger::getInstance().info( "Reading file and calculating max Von Mises value..." );

    while ( std::getline( dat, line ) )
    {
        if ( sscanf_s( line.c_str(), "%d %d %lf %lf %lf %lf %lf %lf", &elem, &integ_pnt, &Sxx, &Syy, &Szz, &Sxy, &Sxz,
                       &Syz ) == 8 )
        {
            von_mises = 0.5 * ( ::pow( Sxx - Syy, 2.0 ) + ::pow( Syy - Szz, 2.0 ) + ::pow( Szz - Sxx, 2.0 ) );
            von_mises += 3.0 * ( Sxy * Sxy + Sxz * Sxz + Syz * Syz );
            von_mises = ::sqrt( von_mises );

            if ( isFirstIter )
            {
                von_mises_max = von_mises;
                isFirstIter = false;
            }
            else
            {
                if ( von_mises > von_mises_max )
                    von_mises_max = von_mises;
            }
        }
    }

    Logger::getInstance().info( "Closing file... --- File: " + ccx_dat_filepath );
    dat.close();

    Logger::getInstance().info( "Returning max Von Mises... --- Value: " + std::to_string( von_mises_max ) );
    return von_mises_max;
}
