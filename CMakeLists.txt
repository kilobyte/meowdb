cmake_minimum_required(VERSION 3.12...4.1)
project(meowdb CXX)

if(NOT CMAKE_BUILD_TYPE)
	set(CMAKE_BUILD_TYPE "RelWithDebInfo")
endif()

set(THREADS_PREFER_PTHREAD_FLAG ON)
include(FindThreads)
set(LIBS z ${CMAKE_THREAD_LIBS_INIT})

include(CheckCXXCompilerFlag)
macro(add_cxx_flag flag)
	string(REPLACE - _ flag2 ${flag})
	string(REPLACE " " _ flag2 ${flag2})
	string(REPLACE = "_" flag2 ${flag2})
	set(check_name "CXX_HAS_${flag2}")

	check_cxx_compiler_flag("${flag}" "${check_name}")

	if (${${check_name}})
		set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${flag}")
	endif()
endmacro()

add_cxx_flag(-Wall)
add_cxx_flag(-Wextra)
add_cxx_flag(-Wno-parentheses)
add_cxx_flag(-Wno-missing-field-initializers)

add_library(meowdb OBJECT
	${CMAKE_SOURCE_DIR}/meowdb.cc
	${CMAKE_SOURCE_DIR}/syscalls.cc
	${CMAKE_SOURCE_DIR}/errors.cc
	)
list(APPEND LIBS meowdb)

add_executable(meow meow.cc)
target_link_libraries(meow ${LIBS})

enable_testing()
add_subdirectory(tests)
