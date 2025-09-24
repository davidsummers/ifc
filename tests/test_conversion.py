#! /usr/bin/env python3
# Test the IFC module.

import sys

sys.path.append( "." )

from ifc import ifc

def TestDate( ymdStr_, expectedDoe_ ):
#{
  ymd = ifc.YearMonthDay( ymdStr_ )
  doe = ifc.ToDays( ymd )

  newYmd = ifc.FromDays( doe )

  # print( f"Checking Expected {ymd} == Actual {newYmd} and Expected DOE {expectedDoe_} == Actual DOE {doe}" )

  if ( newYmd != ymd or doe != expectedDoe_ ):
  #{
    print( f"Error: Expected {ymd} != Actual {newYmd} or Expected DOE {expectedDoe_} != Actual DOE {doe}" )
    assert( doe == expectedDoe_ )
    assert( newYmd == ymd )
  #}
#}

def DateLoop( startYmd_, count_ = 1500, delta_ = 1 ):
#{
  startDoy = ifc.ToDays( ifc.YearMonthDay( startYmd_ ) )

  for doe in range( startDoy, startDoy + delta_ * count_, delta_ ):
  #{
    ymd = ifc.FromDays( doe )
    ymdStr = str( ymd )
    TestDate( ymdStr, doe )
  #}
#}

def test_basics( ):
#{
  # Testing that we can convert from dates to the expected number of days
  testDates = \
  [
    [ "1968-01-01", -731 ],
    [ "1969-01-01", -365 ],
    [ "1970-01-01",    0 ],
    [ "1970-13-29",  364 ],
    [ "1971-01-01",  365 ],
    [ "1972-01-01",  730 ],
    [ "1973-01-01", 1096 ]
  ]

  for item in testDates:
  #{
    ymdStr      = item[ 0 ]
    expectedDoy = item[ 1 ]

    TestDate( ymdStr, expectedDoy )
  #}
#}


def test_loops( ):
#{
  DateLoop( "1970-01-01", 1500,  1 )
  # DateLoop( "1970-01-01", 1500, -1 )
#}

#####
if ( __name__ == "__main__" ):
#{
  test_basics( )
  test_loops( )
#}
