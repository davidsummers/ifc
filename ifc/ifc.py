#! /usr/bin/env python3
# Test out calendar code in python.

# Imports
import sys

# Constants
DaysPerLeapCycle = 1461
DaysPerMonth = 28
DaysPerWeek = 7
DaysPerYear = 365
DaysToEpoch_1970_01_01 = 719527 - 365 - 112
EpochPrevLeapYear = 1968
EpochYear = 1970
LeapMonth = 6
MonthsPerYear = 13
YearsPerLeapCycle = 4

# Days:
sun = 0
mon = 1
tue = 2
wed = 3
thu = 4
fri = 5
sat = 6
hol = 7

Sunday = 0
Monday = 1
Tuesday = 2
Wednesday = 3
Thursday = 4
Friday = 5
Saturday = 6
Holday = 7

jan = 1
feb = 2
mar = 3
apr = 4
may = 5
jun = 6
sol = 7
jul = 8
aug = 9
sep = 10
oct = 11
nov = 12
dec = 13

January = 1
February = 2
March = 3
April = 4
May = 5
June = 6
Sol = 7
July = 8
August = 9
September = 10
October = 11
November = 12
December = 13

# Code

#####
class YearMonthDay( ):
#{
  #####
  def __init__( self, year_, month_ = 1, day_ = 1 ):
  #{
    if ( isinstance( year_, str ) ):
    #{
      yearStr = year_
      year_  = int( yearStr[ 0 :  4 ] )
      month_ = int( yearStr[ 5 :  7 ] )
      day_   = int( yearStr[ 8 : 10 ] )
    #}

    assert( day_   >= 1 and day_   <= ( DaysPerMonth + 1 ) )
    assert( month_ >= 1 and month_ <= MonthsPerYear )

    self.m_year  = year_
    self.m_month = month_
    self.m_day   = day_
  #}

  #####
  def __eq__( self, other_ ):
  #{
    return self.m_year  == other_.m_year  and \
           self.m_month == other_.m_month and \
           self.m_day   == other_.m_day
  #}

  #####
  def __str__( self ):
  #{
    return f"{self.m_year:04d}-{self.m_month:02d}-{self.m_day:02d}"
  #}

  #####
  def __rep__( self ):
  #{
    return __str__( self )
  #}

  #####
  def year( self ):
  #{
    return self.m_year
  #}

  #####
  def month( self ):
  #{
    return self.m_month
  #}

  #####
  def day( self ):
  #{
    return self.m_day
  #}
#}

#####
class SysDays( ):
#{
  #####
  def __init__( self, days_ ):
  #{
    self.m_days = days_
  #}
#}

#####
def IsLeapYear( year_ ):
#{
  return ( year_ % 4 == 0 and year_ % 100 != 0 ) or ( year_ % 400 == 0 )
#}

#####
def ToDays( ymd_ ):
#{
  year = ymd_.year( )
  month = ymd_.month( )
  day = ymd_.day( )

  tp0 = ( year - EpochYear ) * DaysPerYear
  leapsToEpochStart = CountLeaps( EpochYear - 1 )
  leapsToYear = CountLeaps( year - 1 )
  numLeapYears = leapsToYear - leapsToEpochStart

  if ( month > LeapMonth and IsLeapYear( year ) ):
  #{
    numLeapYears += 1
  #}

  tpOut = tp0 + numLeapYears + ( month - 1 ) * DaysPerMonth + ( day - 1 )

  return tpOut
#}

#####
def CalculateDoyYear( days_since_epoch_ ):
#{
  year = EpochYear
  remaining_days = days_since_epoch_

  # Step 1: Determine the correct year by adding or subtracting days for each year.
  if ( remaining_days < 0 ):
  #{
    while ( remaining_days < 0 ):
    #{
      year -= 1
      days_in_year = ( DaysPerYear + 1 ) if IsLeapYear( year ) else DaysPerYear
      remaining_days += days_in_year
    #}
  #}
  else:
  #{
    while True:
    #{
      days_in_current_year = ( DaysPerYear + 1 ) if IsLeapYear( year ) else DaysPerYear

      if ( remaining_days < days_in_current_year ):
      #{
        break
      #}
      
      remaining_days -= days_in_current_year
      year += 1
    #}
  #}

  return remaining_days, year
#}

#####
def WeekDayFromDays( days_ ):
#{
  doy, year = CalculateDoyYear( days_ )

  leapYear = IsLeapYear( year )

  specialDay = False

  leapDay = ( LeapMonth * DaysPerMonth ) # 0-based

  # Check for special days based on the year type.
  if ( leapYear ):
  #{
    if ( doy == leapDay ):  # LeapDay in a leap year.
    #{
      specialDay = True
    #}
    elif ( doy == ( DaysPerYear ) ): # The last day of a leap year.
    #{
      specialDay = True
    #}
  #}
  else: # Not a leap year
  #{
    if ( doy == ( DaysPerYear - 1 ) ): # The last day of a normal year.
    #{
      specialDay = True
    #}
  #}

  # If it's a normal day, calculate the day of the week.
  # In a leap year, one day (the 60th) is removed from the normal 7-day cycle.
  # We adjust for this by subtracting 1 for any day after the leap day.
  effective_day = doy
  if ( leapYear and doy > leapDay ):
  #{
    effective_day -= 1
  #}

  # Calculate the index for the week_days list.
  wd = hol if ( specialDay ) else ( effective_day % DaysPerWeek )
  
  return wd
#}

#####
def FromDays( days_since_epoch_ ):
#{
  # Step 1: Determine the correct year by adding or subtracting days for each year.
  remaining_days, year = CalculateDoyYear( days_since_epoch_ )

  # Step 2: Define month lengths for the determined year.
  # Base of MonthsPerYear months normally with DaysPerMonth days each month except for last month with one more.
  month_lengths = [ DaysPerMonth ] * MonthsPerYear
  month_lengths[ MonthsPerYear - 1 ] = DaysPerMonth + 1

  # The Leap Month month ( 0-based ) has one extra day in a common year ( to make DaysPerMonth + 1 ).
  if IsLeapYear( year ):
  #{
      month_lengths[ ( LeapMonth - 1 ) ] = DaysPerMonth + 1
  #}

  # Step 3: Determine the month and day from the remaining days.
  month = 1
  for days_in_month in month_lengths:
  #{
    if remaining_days >= days_in_month:
    #{
      remaining_days -= days_in_month
      month += 1
    #}
    else:
    #{
      break
    #}
  #}

  # The day is the remainder plus one (since days are 1-based).
  day = remaining_days + 1
  
  return YearMonthDay( year, month, day )
#}

#####
def CountLeaps( year_ ):
#{
  return ( year_ // 4 ) - ( year_ // 100 ) + ( year_ // 400 )
#}