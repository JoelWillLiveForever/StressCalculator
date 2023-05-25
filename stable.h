#pragma once

#ifdef __cplusplus
    #include <locale>
    #include <filesystem>
    #include <iostream>
    #include <fstream>
    #include <iomanip>
    #include <sstream>
    #include <random>
    #include <thread>
    #include <vector>
    #include <cfloat>
    #include <cmath>
    #include <stdlib.h>
    #include <chrono>
    #include <random>
    #include <climits>
    #include <limits>
    #include <string>
    #include <algorithm>
    #include <stdexcept>
    #include <iterator>

    #include <boost/program_options.hpp>
    #include <boost/program_options/errors.hpp>
    // #include <boost/filesystem.hpp>

    #ifdef __GNUC__
        #pragma GCC diagnostic push
        #pragma GCC diagnostic ignored "-Wdeprecated-declarations"
    #endif
    #include <strstream>
    #ifdef __GNUC__
        #pragma GCC diagnostic pop
    #endif
#endif

#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

#include <malloc.h>

#ifdef _WIN32
    #ifdef __cplusplus
        #include <WinSock2.h>
    #else
        #include <windows.h>
    #endif
    #include <sysinfoapi.h>
#else
    #include <sys/time.h>
    #include <unistd.h>
#endif

#include <time.h>
#include <math.h>
#include <limits.h>

#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <float.h>

#include <stdint.h>
#include <errno.h>

// spdlog
#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>
