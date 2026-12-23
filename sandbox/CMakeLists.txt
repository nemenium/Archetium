add_executable(sandbox main.cpp
        Components.h)

target_link_libraries(sandbox PRIVATE Archetium)

set_target_properties(sandbox PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)