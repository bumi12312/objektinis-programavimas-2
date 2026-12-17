cmake_minimum_required(VERSION 3.10)
project(StudentuPazymiai VERSION 1.5 LANGUAGES CXX)
 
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
