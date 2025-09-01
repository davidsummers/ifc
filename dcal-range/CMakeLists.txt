cmake_minimum_required( VERSION 4.0 )

project( dcal )

if ( APPLE )

   set( CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -mmacosx-version-min=13.3" )
   set( CMAKE_LD_FLAGS "${CMAKE_LD_FLAGS} -lc++" )

   # Standard library.
   add_definitions( -stdlib=libc++ )

   # C++23
   add_definitions( -std=c++23     )

   # Warnings as errors.
   add_definitions( -Werror        )

elseif ( MSVC )

  # Select C++23 compiler version.
  add_definitions( /std:c++23 /Zc:__cplusplus )

endif( )


include_directories( ../date/include/date )

# Add source to this project's executable.
add_executable( dcal
                "dcal.cpp"
                "dcal.h"
               )

# TODO: Add tests and install targets if needed.
