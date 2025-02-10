#cmake_minimum_required(VERSION 3.21)
cmake_minimum_required(VERSION 3.19)

#Project name
project(TTGammaAnalysis VERSION 1.0)
#C++ Standard
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED True)


# This package uses ROOT
set(CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake" ${CMAKE_MODULE_PATH})
#set(nlohmann_json_DIR /afs/cern.ch/user/b/bmondal/work/json/build)
#find_package(nlohmann_json )
find_package(ROOT CONFIG REQUIRED)


#z-lib for decompression
find_library( z-lib z) 

#---Define useful ROOT functions and macros (e.g. ROOT_GENERATE_DICTIONARY)
include(${ROOT_USE_FILE})

# This is required for ROOT < 6.16
string(REPLACE "-L " "-L" ROOT_EXE_LINKER_FLAGS "${ROOT_EXE_LINKER_FLAGS}")

# This is required on if there is more than one flag 
separate_arguments(ROOT_EXE_LINKER_FLAGS)


root_generate_dictionary(G__Analysis 
	${CMAKE_CURRENT_SOURCE_DIR}/include/EventLoop.h 
	${CMAKE_CURRENT_SOURCE_DIR}/include/Algorithm.h
	${CMAKE_CURRENT_SOURCE_DIR}/include/Cut.h
	${CMAKE_CURRENT_SOURCE_DIR}/include/Data.h
	${CMAKE_CURRENT_SOURCE_DIR}/include/Log.h
	${CMAKE_CURRENT_SOURCE_DIR}/include/ParticleLevelTree.h
	LINKDEF ${CMAKE_CURRENT_SOURCE_DIR}/include/LinkDef.h)

add_library(Analysis SHARED 
	${CMAKE_CURRENT_SOURCE_DIR}/src/EventLoop.cxx
	${CMAKE_CURRENT_SOURCE_DIR}/src/Data.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/ParticleLevelTree.C
	${CMAKE_CURRENT_SOURCE_DIR}/src/Algorithm.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/Cut.cpp
	G__Analysis)

target_link_libraries(Analysis PUBLIC 
	${z-lib} ${ROOT_LIBRARIES} ${ROOT_EXE_LINKER_FLAGS} ROOT::Physics ROOT::Core stdc++fs )
#${z-lib} ${ROOT_LIBRARIES} ${ROOT_EXE_LINKER_FLAGS} ROOT::Physics ROOT::Core stdc++fs nlohmann_json::nlohmann_json)

target_include_directories(Analysis PUBLIC 
				"${CMAKE_CURRENT_SOURCE_DIR}" 
				"${CMAKE_CURRENT_SOURCE_DIR}/incllude" 
				"${CMAKE_CURRENT_SOURCE_DIR}/src" 
				)
