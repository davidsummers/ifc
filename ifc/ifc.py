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
EpochPrevLearpYear = 1968
EpochYear = 1970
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
class YearMonthDay( ):
#{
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

  def __eq__( self, other_ ):
  #{
    return self.m_year  == other_.m_year  and \
           self.m_month == other_.m_month and \
           self.m_day   == other_.m_day
  #}

  def __str__( self ):
  #{
    return f"{self.m_year:04d}-{self.m_month:02d}-{self.m_day:02d}"
  #}

  def __rep__( self ):
  #{
    return __str__( self )
  #}

  def year( self ):
  #{
    return self.m_year
  #}

  def month( self ):
  #{
    return self.m_month
  #}

  def day( self ):
  #{
    return self.m_day
  #}
#}

class SysDays( ):
#{
  def __init__( self, days_ ):
  #{
    self.m_days = days_
  #}
#}

def IsLeapYear( year_ ):
#{
  return ( year_ % 4 == 0 and year_ % 100 != 0 ) or ( year_ % 400 == 0 )
#}

def ToDays( ymd_ ):
#{
  year = ymd_.year( )
  month = ymd_.month( )
  day = ymd_.day( )

  tp0 = ( year - EpochYear ) * DaysPerYear
  leapsToEpochStart = CountLeaps( EpochYear - 1 )
  leapsToYear = CountLeaps( year - 1 )
  numLeapYears = leapsToYear - leapsToEpochStart

  tpOut = tp0 + numLeapYears + ( month - 1 ) * DaysPerMonth + ( day - 1 )

  return tpOut
#}

def FromDays( days_since_1970_ ):
#{
  """
  Converts a number of days since Jan 1, 1970, to a year, month, and day
  in a custom calendar without using loops.

  Calendar specifications:
  - 365 days per normal year, 366 days in a leap year.
  - 13 months per year.
  - Months 1-5 and 7-13 have 28 days each.
  - Month 6 normally has 28 days but has 29 days in a leap year.
    
  Args:
    days_since_1970 (int): Number of days since Jan 1, 1970.

  Returns:
    tuple: ( year, month, day )
  """

  start_year = EpochYear
    
  # Calculate the number of full 4-year cycles (1461 days)
  cycles = days_since_1970_ // DaysPerLeapCycle
  remaining_days = days_since_1970_ % DaysPerLeapCycle
    
  # Calculate the year based on the cycles
  year = start_year + (cycles * 4)
    
  # Handle the years within the current cycle
  # Note: 365*3 is 1095, 365*2 is 730, 365*1 is 365
  if remaining_days >= ( DaysPerYear * 3 ):
  #{
    year += 3
    remaining_days -= ( DaysPerYear * 3 )
  #}
  elif remaining_days >= ( DaysPerYear * 2 ):
  #{
    year += 2
    remaining_days -= ( DaysPerYear * 2 )
  #}
  elif remaining_days >= DaysPerYear:
  #{
    year += 1
    remaining_days -= DaysPerYear
  #}

  # Correct calculation by handling the initial partial cycle (1970-1971)
  # 1970 is not a leap year (365 days)
  # 1971 is not a leap year (365 days)
  initial_offset_days = 365 + 365
    
  if days_since_1970_ < initial_offset_days:
  #{
    # Date is in 1970 or 1971
    year = start_year + ( days_since_1970_ // DaysPerYear )
    remaining_days = days_since_1970_ % DaysPerYear
  #}
  else:
  #{
    # Account for the initial two normal years
    days_since_1970_ -= initial_offset_days
        
    # Calculate the number of full 4-year cycles (1461 days) starting from 1972
    cycles = days_since_1970_ // DaysPerLeapCycle
    remaining_days = days_since_1970_ % DaysPerLeapCycle
        
    # Calculate the year based on the cycles, starting from 1972
    year = 1972 + (cycles * 4)
        
    # Handle the years within the current cycle (post 1972)
    # Note: 1972 is a leap year (366 days). The next cycle starts with a leap year.
    if remaining_days >= ( DaysPerYear + 1 ) + DaysPerYear + DaysPerYear:
    #{
      year += 3
      remaining_days -= ( ( DaysPerYear + 1 ) + DaysPerYear + DaysPerYear )
    #}
    elif remaining_days >= ( ( DaysPerYear + 1 ) + DaysPerYear ):
    #{
      year += 2
      remaining_days -= ( ( DaysPerYear + 1 ) + DaysPerYear )
    #}
    elif remaining_days >= ( DaysPerYear + 1 ):
    #{
      year += 1
      remaining_days -= ( DaysPerYear + 1 )
    #}
  #}

  # Check if the calculated year is a leap year
  is_leap_year = IsLeapYear( year )

  # Days in the first 5 months (always 5 * 28 = 140)
  days_in_first_5_months = 5 * DaysPerMonth

  # The day of the year (0-indexed)
  day_of_year = remaining_days
    
  # Determine the month and day based on the day of the year
  if day_of_year < days_in_first_5_months:
  #{
    # Date is in months 1-5
    month = day_of_year // DaysPerMonth + 1
    day = day_of_year % DaysPerMonth + 1
  #}
  elif day_of_year < days_in_first_5_months + ( DaysPerMonth if not is_leap_year else ( DaysPerMonth + 1 ) ):
  #{
    # Date is in month 6
    month = 6
    day = (day_of_year - days_in_first_5_months) + 1
  #}
  else:
  #{
    # Date is in months 7-13
    # Subtract the days of the first 6 months (5*28 + 29 in a leap year)
    days_after_month_6 = day_of_year - (days_in_first_5_months + ( ( DaysPerMonth + 1 ) if is_leap_year else DaysPerMonth ) )
    month = days_after_month_6 // DaysPerMonth + DaysPerWeek
    day = days_after_month_6 % DaysPerMonth + 1
  #}

  if ( month > MonthsPerYear ):
  #{
    year = year + 1
    month = month - MonthsPerYear
  #}

  return YearMonthDay( year, month, day )
#}

#####
def CountLeaps( year_ ):
#{
  return ( year_ // 4 ) - ( year_ // 100 ) + ( year_ // 400 )
#}