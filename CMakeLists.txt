cmake_minimum_required(VERSION 3.10)
project(PiCalculator VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Try to find GMP
find_path(GMP_INCLUDE_DIR NAMES gmp.h)
find_library(GMP_LIBRARY NAMES gmp)
find_library(GMPXX_LIBRARY NAMES gmpxx)

if(GMP_INCLUDE_DIR AND GMP_LIBRARY AND GMPXX_LIBRARY)
    message(STATUS "Found GMP: ${GMP_LIBRARY}")
else()
    message(WARNING "GMP not found. Please ensure GMP is installed.")
endif()

# Add executable
add_executable(pi_calc src/main.cpp)

# Include directories and link libraries
if(GMP_INCLUDE_DIR)
    target_include_directories(pi_calc PRIVATE ${GMP_INCLUDE_DIR})
endif()
if(GMP_LIBRARY AND GMPXX_LIBRARY)
    target_link_libraries(pi_calc PRIVATE ${GMPXX_LIBRARY} ${GMP_LIBRARY})
endif()
