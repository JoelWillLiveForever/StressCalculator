#include "../stable.h"
#include "logger.h"

void Logger::flush()
{
    console_logger->flush();
}

void Logger::debug( const std::string &msg )
{
    console_logger->debug( msg );
}

void Logger::info( const std::string &msg )
{
    console_logger->info( msg );
}

void Logger::warn( const std::string &msg )
{
    console_logger->warn( msg );
}

void Logger::error( const std::string &msg )
{
    console_logger->error( msg );
}

void Logger::critical( const std::string &msg )
{
    console_logger->critical( msg );
}

void Logger::setLogLevel( const LogLevel &level )
{
    switch ( level )
    {
        case LogLevel::LEVEL_DEBUG:
            spdlog::set_level( spdlog::level::debug );
            break;

        case LogLevel::LEVEL_INFO:
            spdlog::set_level( spdlog::level::info );
            break;

        case LogLevel::LEVEL_WARN:
            spdlog::set_level( spdlog::level::warn );
            break;

        case LogLevel::LEVEL_ERROR:
            spdlog::set_level( spdlog::level::err );
            break;

        case LogLevel::LEVEL_CRITICAL:
            spdlog::set_level( spdlog::level::critical );
            break;
    }
}
