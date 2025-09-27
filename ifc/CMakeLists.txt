# Set standard C++ 23
set( CMAKE_CXX_STANDARD          23  )
set( CMAKE_CXX_STANDARD_REQUIRED ON  )
set( CMAKE_CXX_EXTENSIONS        OFF )

# Turn on all warnings/errors.
if ( MSVC )
  add_compile_options( /W4 /WX )
else( )
  add_compile_options( -Wall -Wextra -Wpedantic -Werror )
endif( )

if ( APPLE )

  set( CMAKE_OSX_ARCHITECTURES "arm64;x86_64" CACHE STRING "" FORCE )

  set( CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -mmacosx-version-min=13.3" )

endif( )

set( INCLUDE_FILES
     ifc.h
     fn.hpp
   )

add_executable( ifc
                ifc.cpp
                ${INCLUDE_FILES}
              )

# Treat all warnings as errors.
set_property( TARGET ifc PROPERTY COMPILE_WARNING_AS_ERROR ON )
