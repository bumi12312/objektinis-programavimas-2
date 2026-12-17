cmake_minimum_required(VERSION 3.14)
project(StudentuPazymiai VERSION 2.0 LANGUAGES CXX)
 
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
 
set(SALTINIAI
    main.cpp
    zmogus.cpp
    studentas.cpp
    ivestis.cpp
    isvestis.cpp
    generavimas.cpp
    kategorijos.cpp
    analize.cpp
    testas.cpp
    strategijos_testas.cpp
)

add_executable(studentai ${SALTINIAI})
if(MSVC)
    target_compile_options(studentai PRIVATE /O2)
else()
    target_compile_options(studentai PRIVATE -O3 -Wall)
endif()
 
foreach(LYGIS 1 2 3)
    add_executable(studentai_O${LYGIS} ${SALTINIAI})
    if(MSVC)
        if(LYGIS EQUAL 1)
            target_compile_options(studentai_O${LYGIS} PRIVATE /O1)
        elseif(LYGIS EQUAL 2)
            target_compile_options(studentai_O${LYGIS} PRIVATE /O2)
        else()
            target_compile_options(studentai_O${LYGIS} PRIVATE /Ox)
        endif()
    else()
        target_compile_options(studentai_O${LYGIS} PRIVATE -O${LYGIS} -Wall)
    endif()
endforeach()

# struct (v1.0) ir class spartos palyginimo programa (palyginimas_O1/O2/O3)
set(PALYGINIMO_SALTINIAI ${SALTINIAI})
list(REMOVE_ITEM PALYGINIMO_SALTINIAI main.cpp)
foreach(LYGIS 1 2 3)
    add_executable(palyginimas_O${LYGIS} ${PALYGINIMO_SALTINIAI} palyginimas.cpp)
    target_compile_definitions(palyginimas_O${LYGIS} PRIVATE OPT_LYGIS="${LYGIS}")
    if(MSVC)
        if(LYGIS EQUAL 1)
            target_compile_options(palyginimas_O${LYGIS} PRIVATE /O1)
        elseif(LYGIS EQUAL 2)
            target_compile_options(palyginimas_O${LYGIS} PRIVATE /O2)
        else()
            target_compile_options(palyginimas_O${LYGIS} PRIVATE /Ox)
        endif()
    else()
        target_compile_options(palyginimas_O${LYGIS} PRIVATE -O${LYGIS} -Wall)
    endif()
endforeach()

option(BUILD_TESTS "Kompiliuoti unit testus" ON)
if(BUILD_TESTS)
    include(FetchContent)
    if(POLICY CMP0135)
        cmake_policy(SET CMP0135 NEW)
    endif()
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    enable_testing()
    add_executable(unit_testai unit_testai.cpp zmogus.cpp studentas.cpp)
    target_link_libraries(unit_testai PRIVATE GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(unit_testai)
endif()

