cmake_minimum_required(VERSION 3.10)
project(StudentuPazymiai CXX)
 
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
 
set(SALTINIAI
    main.cpp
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
