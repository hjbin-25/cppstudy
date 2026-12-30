# 2장
add_library(s7_ch2_scope_lib STATIC ch2/scope.cpp)
target_compile_definitions(s7_ch2_scope_lib
        PRIVATE DEF_PRIVATE
        PUBLIC DEF_PUBLIC
        INTERFACE DEF_INTERFACE
)
add_executable(s7_ch2_scope ch2/scope_main.cpp)
target_link_libraries(s7_ch2_scope PRIVATE s7_ch2_scope_lib)

add_library(s7_ch2_player STATIC ch2/player.cpp)
target_compile_definitions(s7_ch2_player PUBLIC WITH_NAME)
add_executable(s7_ch2_layout ch2/layout_main.cpp)
target_link_libraries(s7_ch2_layout PRIVATE s7_ch2_player)

add_library(s7_ch2_ex1_wire INTERFACE)
target_include_directories(s7_ch2_ex1_wire INTERFACE ch2/ex2_1/wire/include)

add_library(s7_ch2_ex1_text STATIC ch2/ex2_1/text/print.cpp)
target_include_directories(s7_ch2_ex1_text PUBLIC ch2/ex2_1/text/include)

add_library(s7_ch2_ex1_game STATIC ch2/ex2_1/game/src/world.cpp
        ch4/assert_release.cpp
        ch4/assert_side_effect.cpp
        ch4/bench.cpp
        ch4/ex4_1_len_check.cpp)
target_include_directories(s7_ch2_ex1_game
        PUBLIC ch2/ex2_1/game/include
        PRIVATE ch2/ex2_1/game/internal
)
target_link_libraries(s7_ch2_ex1_game
        PUBLIC s7_ch2_ex1_wire
        PRIVATE s7_ch2_ex1_text
)
target_compile_options(s7_ch2_ex1_game PRIVATE -Wshadow)

add_executable(s7_ch2_ex1_server ch2/ex2_1/server/main.cpp)
target_link_libraries(s7_ch2_ex1_server PRIVATE s7_ch2_ex1_game)

# 3장
add_library(s7_ch3_hex STATIC ch3/hex/hex.cpp)
target_include_directories(s7_ch3_hex PUBLIC ch3/hex/include)
add_executable(s7_ch3_wire_dump ch3/wire_dump.cpp)
target_link_libraries(s7_ch3_wire_dump PRIVATE s7_ch3_hex proto)

add_executable(s7_ch3_ex3_2_chat_dump ch3/ex3_2_chat_dump.cpp)
target_link_libraries(s7_ch3_ex3_2_chat_dump PRIVATE s7_ch3_hex proto)

# 4장
add_executable(s7_ch4_assert_release ch4/assert_release.cpp)
target_link_libraries(s7_ch4_assert_release PRIVATE proto)
add_executable(s7_ch4_assert_side_effect ch4/assert_side_effect.cpp)
target_link_libraries(s7_ch4_assert_side_effect PRIVATE proto)
add_executable(s7_ch4_bench ch4/bench.cpp)
target_link_libraries(s7_ch4_bench PRIVATE proto)
add_executable(s7_ch4_ex1_len_check ch4/ex4_1_len_check.cpp)
target_link_libraries(s7_ch4_ex1_len_check PRIVATE proto)