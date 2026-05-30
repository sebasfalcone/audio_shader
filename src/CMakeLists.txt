add_library(src_library 
                audio.cpp
                common.cpp
                plasma.cpp
            )

add_executable(music_shader main.cpp)

target_include_directories(src_library PUBLIC ../include)
target_link_libraries(music_shader src_library)
