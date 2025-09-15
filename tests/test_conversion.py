#! /usr/bin/env python3
# Test the IFC module.

import sys

sys.path.append( "." )

from ifc import ifc

def test_basics( ):
#{
  # Testing that we can convert from dates to the expected number of days
  testDates = \
  [
    [ "1968-01-01", -731 ],
    [ "1969-01-01", -365 ],
    [ "1970-01-01",    0 ],
    [ "1971-01-01",  365 ],
    [ "1972-01-01",  730 ],
    [ "1973-01-01", 1096 ]
  ]

  for item in testDates:
  #{
    ymdStr      = item[ 0 ]
    expectedDoy = item[ 1 ]

    ymd         = ifc.YearMonthDay( ymdStr )
    doy = ifc.ToDays( ymd )

    assert( doy == expectedDoy )

    newYmd = ifc.FromDays( doy )

    if ( newYmd != ymd ):
    #{
      print( f"Error: {ymd} != {newYmd}" )
      assert( newYmd == ymd )
    #}
  #}
#}

#####
if ( __name__ == "__main__" ):
#{
  test_basics( )
#}
