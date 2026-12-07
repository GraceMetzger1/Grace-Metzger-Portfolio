cmake_minimum_required(VERSION 3.16)
project(linked_lists_lab2)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Turn this ON to have the compiler check for memory errors (out-of-range access,
# and so on). A great tool for this activity.
option(USE_SANITIZERS "Build with AddressSanitizer and UBSan" OFF)
if (USE_SANITIZERS)
    add_compile_options(-fsanitize=address,undefined -g)
    add_link_options(-fsanitize=address,undefined)
endif ()

# Rebuild automatically when you create or change a header file (.h) in this folder.
file(GLOB LAB_HEADERS CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/*.h)

# 1. Your own program (Task E).
add_executable(deques main.cpp
        DoublyLinkedList.h
        LinkedDeque.h
        ArrayDeque.h
        DequeTools.h
        predict.cpp
)
set_source_files_properties(main.cpp PROPERTIES OBJECT_DEPENDS "${LAB_HEADERS}")

# 2. The provided tests.
add_executable(deques_tests tests.cpp
        DoublyLinkedList.h
        LinkedDeque.h
        ArrayDeque.h
        DequeTools.h
        predict.cpp
)
set_source_files_properties(tests.cpp PROPERTIES OBJECT_DEPENDS "${LAB_HEADERS}")

# 3. Task F: a scratch program for the "Predict, Then Check" questions.
#    Create predict.cpp, then choose Tools > CMake > Reload CMake Project.
if (EXISTS ${CMAKE_SOURCE_DIR}/predict.cpp)
    add_executable(predict predict.cpp
            DoublyLinkedList.h
            LinkedDeque.h
            ArrayDeque.h
            DequeTools.h
            predict.cpp
    )
    set_source_files_properties(predict.cpp PROPERTIES OBJECT_DEPENDS "${LAB_HEADERS}")
endif ()
