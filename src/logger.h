#pragma once

class Logger
{
    private:
        std::shared_ptr<spdlog::logger> console_logger;

    public:
        enum LogLevel
        {
            LEVEL_DEBUG,
            LEVEL_INFO,
            LEVEL_WARN,
            LEVEL_ERROR,
            LEVEL_CRITICAL
        };

        static Logger &getInstance()
        {
            static Logger instance;
            return instance;
        }

        void flush();

        void debug( const std::string &msg );
        void info( const std::string &msg );
        void warn( const std::string &msg );
        void error( const std::string &msg );
        void critical( const std::string &msg );

        void setLogLevel( const LogLevel &level );

    private:
        Logger() :
            console_logger( spdlog::stdout_color_mt( "console" ) )
        { };

        Logger( Logger const & );
        void operator=( Logger const & );
};
