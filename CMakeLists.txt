cmake_minimum_required(VERSION 3.28)

project(AdaptiveCourierSystem
        VERSION 0.1.0
        LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_SANITIZERS "Enable ASan and UBSan" OFF)

add_executable(adaptive_courier_system
        app/main.cpp
)

target_include_directories(adaptive_courier_system PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)

target_compile_options(adaptive_courier_system PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)

if(ENABLE_SANITIZERS)
    target_compile_options(adaptive_courier_system PRIVATE
            -fsanitize=address,undefined
            -fno-omit-frame-pointer
            -fno-sanitize-recover=all
    )

    target_link_options(adaptive_courier_system PRIVATE
            -fsanitize=address,undefined
    )
endif()

include(CTest)

function(acs_add_test target name source)
    add_executable(${target} ${source})

    target_include_directories(${target} PRIVATE
            ${PROJECT_SOURCE_DIR}/include
    )

    target_compile_options(${target} PRIVATE
            -Wall
            -Wextra
            -Wpedantic
    )

    if(ENABLE_SANITIZERS)
        target_compile_options(${target} PRIVATE
                -fsanitize=address,undefined
                -fno-omit-frame-pointer
                -fno-sanitize-recover=all
        )

        target_link_options(${target} PRIVATE
                -fsanitize=address,undefined
        )
    endif()

    add_test(NAME ${name} COMMAND ${target})
endfunction()

if(BUILD_TESTING)
    acs_add_test(domain_tests DomainTests tests/domain/DomainTests.cpp)
    acs_add_test(dynamic_array_tests DynamicArrayTests tests/containers/DynamicArrayTests.cpp)
    acs_add_test(adjacency_tests AdjacencyTests tests/domain/AdjacencyTests.cpp)
endif()