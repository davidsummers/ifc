#! /usr/bin/env python3
# Test the IFC module.

import sys

sys.path.append( "." )

from ifc import ifc

def test_basics( ):
#{
  # Testing that we can convert from dates to the expected number of days
  assert( ifc.ToDays( ifc.YearMonthDay( 1968, 1, 1 ) ) == -731 )
  assert( ifc.ToDays( ifc.YearMonthDay( 1969, 1, 1 ) ) == -365 )
  assert( ifc.ToDays( ifc.YearMonthDay( 1970, 1, 1 ) ) ==    0 )
  assert( ifc.ToDays( ifc.YearMonthDay( 1971, 1, 1 ) ) ==  365 )
  assert( ifc.ToDays( ifc.YearMonthDay( 1972, 1, 1 ) ) ==  730 )
  assert( ifc.ToDays( ifc.YearMonthDay( 1973, 1, 1 ) ) == 1096 )
#}

#####
if ( __name__ == "__main__" ):
#{
  test_basics( )
#}
