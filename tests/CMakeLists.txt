# تست‌های واحد. هر فایل تست main خودش را دارد و یک اجرایی جداست.
# هر تستی که اضافه می‌شود، اسمش را به لیست UNIT_TESTS اضافه کنید.

file(GLOB_RECURSE LIB_SOURCES CONFIGURE_DEPENDS "${PROJECT_SOURCE_DIR}/src/*.cpp")
list(FILTER LIB_SOURCES EXCLUDE REGEX ".*/src/main\\.cpp$")

set(UNIT_TESTS
    DoublyLinkedListTests
    FIFOPolicyTests
    LRUPolicyTests
    LFUPolicyTests
    CacheTests
    AdaptiveControllerTests
)

foreach(test_name ${UNIT_TESTS})
    add_executable(${test_name} unit/${test_name}.cpp ${LIB_SOURCES})
    target_include_directories(${test_name} PRIVATE
        ${PROJECT_SOURCE_DIR}/include
        ${CMAKE_CURRENT_SOURCE_DIR}
    )
    add_test(NAME ${test_name} COMMAND ${test_name})
endforeach()

add_executable(
    WorkloadTests
    integration/WorkloadTests.cpp
    ${LIB_SOURCES}
)

target_include_directories(WorkloadTests PRIVATE
    ${PROJECT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}
)

add_test(NAME WorkloadTests COMMAND WorkloadTests)
add_executable(
    CommandTests
    integration/CommandTests.cpp
    ${LIB_SOURCES}
)

target_include_directories(CommandTests PRIVATE
    ${PROJECT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}
)

add_test(NAME CommandTests COMMAND CommandTests)