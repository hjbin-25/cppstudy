add_library(s7_ch2_scope_lib STATIC ch2/scope.cpp)
target_compile_definitions(s7_ch2_scope_lib
        PRIVATE DEF_PRIVATE
        PUBLIC DEF_PUBLIC
        INTERFACE DEF_INTERFACE)
add_executable(s7_ch2_scope ch2/scope_main.cpp)
target_link_libraries(s7_ch2_scope PRIVATE s7_ch2_scope_lib)

add_library(s7_ch2_player STATIC ch2/player.cpp)
target_compile_definitions(s7_ch2_player PUBLIC WITH_NAME)
add_executable(s7_ch2_layout ch2/layout_main.cpp)
target_link_libraries(s7_ch2_layout PRIVATE s7_ch2_player)