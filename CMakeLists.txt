# CMakeList.txt: проект CMake для OSLABA1; включите исходный код и определения,
# укажите здесь логику для конкретного проекта.
#
cmake_minimum_required (VERSION 3.8)

# Включение горячей перезагрузки для компиляторов MSVC, если поддерживается.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("OSLABA1")

# Добавьте источник в исполняемый файл этого проекта.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
add_library(employee STATIC src/employee.cpp "src/employee.h")
target_include_directories(employee PUBLIC ${CMAKE_SOURCE_DIR}/src)

add_executable (OSLABA1 "OSLABA1.cpp")
target_link_libraries(OSLABA1 PRIVATE employee)


add_executable (Creator "Creator/Creator.cpp")
target_link_libraries(Creator PRIVATE employee)
add_executable (Reporter "Reporter/Reporter.cpp")
target_link_libraries(Reporter PRIVATE employee)

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET OSLABA1 PROPERTY CXX_STANDARD 20)
endif()

enable_testing()


include(FetchContent)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
)

set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)



add_executable(tests tests/test.cpp)
target_link_libraries(tests PRIVATE employee GTest::gtest_main)



include(GoogleTest)
gtest_discover_tests(tests)




# TODO: Добавьте тесты и целевые объекты, если это необходимо.
