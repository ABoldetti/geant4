#Setup project

cmake_minimum_required(VERSION 3.16...3.27 FATAL_ERROR)
project(LaBr3)

# Find Geant4 packages and activating UI and Vis Driver by default STRING IS MANDATORY CAN'T CHANGE
option(WITH_GEANT4_UIVIS "Build project with Geant4 UI and Vis drivers" ON)
option(G4ANALYSIS_USE "use ROOT" ON)

if(WITH_GEANT4_UIVIS)
    find_package(Geant4 REQUIRED ui_all vis_all)
else()
    find_package(Geant4 REQUIRED)
endif()

set(G4NEUTRONHP_USE_ONLY_PHOTONEVAPORATION ON)

#Setup Geant4 include directories and compile definitions 
#Setup include directory for the project

include(${Geant4_USE_FILE})
# this instruction tells the compiler to take from genat all files and flags

#Find ROOT
find_package(ROOT REQUIRED)

#Define where to find the headers
include_directories(${PROJECT_SOURCE_DIR}/include
                    ${Geant4_INCLUDE_DIR}
                    ${ROOT_INCLUDE_DIR}) 

# Locate Sources and headers for the project whatever the version or the IDE we're using
file(GLOB sources ${PROJECT_SOURCE_DIR}/src/*.cc)
file(GLOB headers ${PROJECT_SOURCE_DIR}/include/*.hh)
#GLOB: global notation for regroup different files ex: *.cc/*.hh

# will create in the MAKE file $(CXX) LaBr3.cc sources -o exampleLaBr3 -i headers 
add_executable(exampleLaBr3 LaBr3.cc ${sources} ${headers})
target_link_libraries(exampleLaBr3 ${Geant4_LIBRARIES} ${ROOT_LIBRARIES})

# Copy any other file to the build directory
set(EXAMPLELABR3_SCRIPTS vis.mac run.mac )
    #Vis = visualization, run = run, mac = macro

foreach( _script ${EXAMPLELABR3_SCRIPTS})
  configure_file(
    ${PROJECT_SOURCE_DIR}/${_script}
    COPYONLY
    )
endforeach()

# Install the executable to 'bin' directory under CMAKE_INSTALL_PREFIX
install(TARGETS exampleLaBr3 DESTINATION bin)