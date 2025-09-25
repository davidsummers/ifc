#! /usr/bin/env python3
# Test the IFC module.

import sys

sys.path.append( "." )

from ifc import ifc

def TestDate( ymdStr_, expectedDoe_, expectedWeekDay_ ):
#{
  ymd = ifc.YearMonthDay( ymdStr_ )
  doe = ifc.ToDays( ymd )

  newYmd = ifc.FromDays( doe )

  weekDay = ifc.WeekDayFromDays( doe )

  # print( f"Checking Expected {ymd} == Actual {newYmd} and Expected DOE {expectedDoe_} == Actual DOE {doe} and Expected WeekDay {expectedWeekDay_} == WeekDay {weekDay}" )

  if ( newYmd != ymd or doe != expectedDoe_ or weekDay != expectedWeekDay_ ):
  #{
    print( f"Error: Expected {ymd} != Actual {newYmd} or Expected DOE {expectedDoe_} != Actual DOE {doe} or Expected WeekDay {expectedWeekDay_} != WeekDay {weekDay}" )
    assert( doe == expectedDoe_ )
    assert( newYmd == ymd )
    assert( weekDay == expectedWeekDay_ )
  #}
#}

def DateLoop( startYmd_, count_ = 1500, delta_ = 1 ):
#{
  startDoy = ifc.ToDays( ifc.YearMonthDay( startYmd_ ) )

  for doe in range( startDoy, startDoy + delta_ * count_, delta_ ):
  #{
    ymd = ifc.FromDays( doe )
    ymdStr = str( ymd )
    weekDay = ifc.WeekDayFromDays( doe )
    TestDate( ymdStr, doe, weekDay )
  #}
#}

def test_basics( ):
#{
  # Testing that we can convert from dates to the expected number of days
  testDates = \
  [
    [ "1967-13-29", -732, ifc.hol ],
    [ "1968-01-01", -731, ifc.sun ],
    [ "1968-06-29", -563, ifc.hol ], # Leap Year Leap Day
    [ "1968-13-29", -366, ifc.hol ], # Leap Year End of year
    [ "1969-01-01", -365, ifc.sun ],
    [ "1970-01-01",    0, ifc.sun ],
    [ "1970-13-29",  364, ifc.hol ], # End of Year
    [ "1971-01-01",  365, ifc.sun ],
    [ "1972-01-01",  730, ifc.sun ],
    [ "1973-01-01", 1096, ifc.sun ],
  ]

  for item in testDates:
  #{
    ymdStr          = item[ 0 ]
    expectedDoy     = item[ 1 ]
    expectedWeekDay = item[ 2 ]

    TestDate( ymdStr, expectedDoy, expectedWeekDay )
  #}
#}


def test_loops( ):
#{
  DateLoop( "1970-01-01", 1500,  1 )
  DateLoop( "1970-01-01", 1500, -1 )
#}

#####
if ( __name__ == "__main__" ):
#{
  test_basics( )
  test_loops( )
#}
