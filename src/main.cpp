#include "logger.h"
#include "version.h"
#include "stress_calculator.h"

namespace po = boost::program_options;

enum TimeUnit
{
    OFF,
    SECONDS,
    MILLISECONDS,
    MICROSECONDS,
    NANOSECONDS
};

inline std::ostream &operator<<( std::ostream &out, const TimeUnit &unit )
{
    std::string value;

    switch ( unit )
    {
        case TimeUnit::SECONDS:
            value = "seconds";
            break;

        case TimeUnit::MILLISECONDS:
            value = "milliseconds";
            break;

        case TimeUnit::MICROSECONDS:
            value = "microseconds";
            break;

        case TimeUnit::NANOSECONDS:
            value = "nanoseconds";
            break;

        default:
            value = "off";
            break;
    }

    out << value;
    return out;
}

int main( int argc, char **argv )
{
    // Общие опции
    po::options_description options( "Options" );
    options.add_options()
    ( "help,h", "Get help message" )
    ( "version,V", "Get program version" )
    ( "verbose,v", "Enable output for all log messages" )
    ( "time-unit,u", po::value<std::string>()->default_value( "off" ),
      "Set units for measuring execution time \nTime units: \noff\nseconds | ss\nmilliseconds | ms\nmicroseconds | us\nnanoseconds | ns" )
    ( "calculix-dat-filepath,d", po::value<std::string>()->default_value( "abaqus.ccx.dat" ),
      "Set CalculiX .dat filepath" )
    ;

    po::options_description desc;
    desc.add( options );

    try
    {
        po::variables_map vm;
        po::store( po::command_line_parser( argc, argv ).options( desc ).allow_unregistered().run(), vm );
        po::notify( vm );

        if ( vm.count( "verbose" ) )
        {
            Logger::getInstance().setLogLevel( Logger::LogLevel::LEVEL_INFO );
            Logger::getInstance().info( "Parameter 'verbose' received" );
        }
        else
            Logger::getInstance().setLogLevel( Logger::LogLevel::LEVEL_WARN );

        // Вывод help
        if ( vm.count( "help" ) )
        {
            std::cout << desc << '\n';

            Logger::getInstance().info( "Parameter 'help' received" );
            return EXIT_SUCCESS;
        }

        // Вывод версии
        if ( vm.count( "version" ) )
        {
            std::string version = "?";
            #if defined(__VERSION_H__)
            version = std::to_string( VERSION_MAJOR ) + "."
                      + std::to_string( VERSION_MINOR ) + "."
                      + std::to_string( VERSION_PATCH ) + "."
                      + std::to_string( VERSION_TWEAK ) + "-"
                      + BUILD_DATE;

            #if defined(__GIT_VERSION_H__)
            version += " (" + std::string( GIT_COMMIT_HASH ) + ")";
            #endif

            #endif
            std::cout << version << std::endl;

            Logger::getInstance().info( "Parameter 'version' received" );
            return EXIT_SUCCESS;
        }

        // Запись полученных аргументов в соответствующие переменные
        std::string time_unit_str = vm["time-unit"].as<std::string>();
        Logger::getInstance().info( "Parameter 'time-unit' received --- Value: " + time_unit_str );

        TimeUnit time_unit = TimeUnit::OFF;

        if ( time_unit_str == "off" )
            time_unit = TimeUnit::OFF;
        else if ( time_unit_str == "seconds" || time_unit_str == "ss" )
            time_unit = TimeUnit::SECONDS;
        else if ( time_unit_str == "milliseconds" || time_unit_str == "ms" )
            time_unit = TimeUnit::MILLISECONDS;
        else if ( time_unit_str == "microseconds" || time_unit_str == "us" )
            time_unit = TimeUnit::MICROSECONDS;
        else if ( time_unit_str == "nanoseconds" || time_unit_str == "ns" )
            time_unit = TimeUnit::NANOSECONDS;
        else
            throw std::runtime_error( ( "Cannot convert \'" + time_unit_str + "\' to \'TimeUnit\' type" ).c_str() );

        std::string calculix_dat_file = vm["calculix-dat-filepath"].as<std::string>();
        Logger::getInstance().info( "Parameter 'calculix-dat-filepath' received --- Value: " + calculix_dat_file );

        // Create class object
        StressCalculator calculator;
        double result = 0;

        if ( time_unit != TimeUnit::OFF )
        {
            std::chrono::steady_clock::time_point start, stop;

            start = std::chrono::high_resolution_clock::now();
            result = calculator.calculateMaxVonMises( calculix_dat_file );
            stop = std::chrono::high_resolution_clock::now();

            std::ostringstream out;

            switch ( time_unit )
            {
                case OFF:
                    break;

                case SECONDS:
                {
                    auto duration = std::chrono::duration_cast<std::chrono::seconds>( stop - start );
                    out << "Elapsed time: " << duration.count() << " sec" << std::endl;
                    break;
                }

                case MILLISECONDS:
                {
                    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>( stop - start );
                    out << "Elapsed time: " << duration.count() << " ms" << std::endl;
                    break;
                }

                case MICROSECONDS:
                {
                    auto duration = std::chrono::duration_cast<std::chrono::microseconds>( stop - start );
                    out << "Elapsed time: " << duration.count() << " us" << std::endl;
                    break;
                }

                case NANOSECONDS:
                {
                    auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>( stop - start );
                    out << "Elapsed time: " << duration.count() << " ns" << std::endl;
                    break;
                }
            }

            Logger::getInstance().info( out.str() );
            std::cout << out.str();
        }
        else
            result = calculator.calculateMaxVonMises( calculix_dat_file );

        Logger::getInstance().info( "Max Von Mises: " + std::to_string( result ) );
        std::cout << result;

        return EXIT_SUCCESS;
    }
    catch ( const std::runtime_error &ex )
    {
        Logger::getInstance().error( ex.what() );
        std::cerr << ex.what() << std::endl;
        return EXIT_FAILURE;
    }
    catch ( const std::exception &ex )
    {
        Logger::getInstance().error( ex.what() );
        std::cerr << ex.what() << std::endl;
        return EXIT_FAILURE;
    }
}
