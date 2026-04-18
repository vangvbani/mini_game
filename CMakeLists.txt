cmake_minimum_required(VERSION 3.20)
project(mini_game)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -static-libgcc -static-libstdc++")

set(MINGW_DIR		"D:/programming/term/MSYS2/mingw64/")
set(SKIA_INCLUDE_DIR	"${MINGW_DIR}/include/skia")
set(SKIA_LIB_DIR	"${MINGW_DIR}/lib")
set(GLFW_DIR 		"D:/programming/Plugins/Libs/glfw3.4win64")
set(HEADS_DIR		"D:/programming/Plugins/Heads/")

add_executable(mini_game
	main.cpp

	./src/Scene/LevelScene/LevelScene.cpp
	./src/Scene/LevelScene/Room/Room.cpp

	./src/Utils/Logger/Logger.cpp

)

target_include_directories(mini_game PRIVATE
	${SKIA_INCLUDE_DIR}
	${GLFW_DIR}/include/skia
	${HEADS_DIR}
	${_SOURCE_DIR}
)


target_link_libraries(mini_game PRIVATE
	${GLFW_DIR}/lib-mingw-w64/libglfw3.a
	${SKIA_LIB_DIR}/libskia.dll.a
	opengl32
	gdi32
	user32
	shell32
)







