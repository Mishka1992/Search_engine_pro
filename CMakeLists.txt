cmake_minimum_required(VERSION 3.19)
project(search_engine_pro LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/bin)
find_package(Qt6 6.5 REQUIRED COMPONENTS Core)

qt_standard_project_setup()

qt_add_executable(search_engine_pro
    main.cpp
    include/ConverterJSON.h
    src/ConverterJSON.cpp
    include/ErrorOutput.h
    include/invertedindex.h
    src/invertedindex.cpp
    include/SearchServer.h
    src/SearchServer.cpp
)

include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)



target_link_libraries(search_engine_pro
    PRIVATE
        Qt::Core

)

install(TARGETS search_engine_pro
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

#Test==========================================================
project(Google_tests LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/bin)
find_package(Qt6 6.5 REQUIRED COMPONENTS Core)

include_directories(${gtest_SOURCE_DIR}/include${gtest_SOURCE_DIR})
enable_testing()
include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.17.0
)
include_directories(${gtest_SOURCE_DIR}/include${gtest_SOURCE_DIR})

set(gtest_disable_pthreads on)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

qt_add_executable(Google_tests

    GTest/TestInvertedIndex.cpp
    GTest/TestSearchServer.cpp
    include/invertedindex.h
    src/invertedindex.cpp

)

set_target_properties(${PROJECT_NAME} PROPERTIES
        CXX_STANDARD 17
        CXX_STANDARD_REQUIRED ON
        )
target_link_libraries(Google_tests PRIVATE Qt::Core GTest::gtest GTest::gtest_main)
include(GoogleTest)
install(TARGETS Google_tests
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
#gtest_discover_tests(Google_tests PROPERTIES DISCOVERY_TIMEOUT 600)

