cmake_minimum_required(VERSION 3.20)
project(HammerSpecs VERSION 0.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(HAMMER_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)

function(hammer_set_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 $<$<BOOL:${HAMMER_WARNINGS_AS_ERRORS}>:/WX>)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic
            $<$<BOOL:${HAMMER_WARNINGS_AS_ERRORS}>:-Werror>)
    endif()
endfunction()

add_library(hammer_core src/weapon_core.cpp)
target_include_directories(hammer_core PUBLIC include)
hammer_set_warnings(hammer_core)

add_executable(hammer_tests tests/test_hammer_slice.cpp)
target_link_libraries(hammer_tests PRIVATE hammer_core)
hammer_set_warnings(hammer_tests)

add_executable(hammer_export_contracts tools/export_contracts.cpp)
target_link_libraries(hammer_export_contracts PRIVATE hammer_core)
hammer_set_warnings(hammer_export_contracts)

enable_testing()
add_test(NAME hammer_slice COMMAND hammer_tests)

# When Hammer lives inside the BlackoutStreet monorepo, make sure the committed
# contracts file still matches what the headers say.
set(HAMMER_CONTRACTS_FILE "${CMAKE_CURRENT_SOURCE_DIR}/../contracts/blackout_contracts.json")
if(EXISTS "${HAMMER_CONTRACTS_FILE}")
    add_test(NAME contracts_in_sync
        COMMAND ${CMAKE_COMMAND}
            -DEXPORTER=$<TARGET_FILE:hammer_export_contracts>
            -DCOMMITTED=${HAMMER_CONTRACTS_FILE}
            -DGENERATED=${CMAKE_CURRENT_BINARY_DIR}/blackout_contracts.generated.json
            -P ${CMAKE_CURRENT_SOURCE_DIR}/cmake/CheckContracts.cmake)
endif()

add_custom_target(run_tests
    COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure
    DEPENDS hammer_tests hammer_export_contracts
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
)
