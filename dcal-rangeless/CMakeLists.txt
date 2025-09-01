cmake_minimum_required( VERSION 4.0 )
project( DCalRangeless )

# Set standard C++ 23
set( CMAKE_CXX_STANDARD          23  )
set( CMAKE_CXX_STANDARD_REQUIRED ON  )
set( CMAKE_CXX_EXTENSIONS        OFF )

if ( APPLE )

   set( CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -mmacosx-version-min=13.3" )

endif( )

set( INCLUDE_FILES
     fn.hpp
   )

add_executable( dcal-rangless
                dcal.cpp
                ${INCLUDE_FILES}
              )

