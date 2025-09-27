#include <array>
#include <cassert>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <optional>
#include <utility>
#include <vector>

#define HAS_UNCAUGHT_EXCEPTIONS 1

#include "ifc.h"
#include "fn.hpp"

/* Reference Material
[        D ](https://wiki.dlang.org/Component_programming_with_ranges)
[     Rust ](https://gist.github.com/DanielKeep/7c87e697d5810803d069)
[ range-v3 ](https://github.com/ericniebler/range-v3/blob/master/example/calendar.cpp)
[  Haskell ](https://github.com/BartoszMilewski/Calendar/blob/master/Main.hs)
*/

namespace greg = std::chrono; // The C++ standard calendar is the Gregorian calendar.

// Select between compiling the IFC or the Gregorian version.
#if 0
std::string version = "Gregorian";
namespace cal   = greg;
#else
std::string version = "IFC";
namespace cal   = ifc;
#endif

using date_t    = cal::sys_days;
using dates_t   = std::vector< date_t >;

// Forward Declarations.

void DateCompare( const uint16_t );

static void MakeCalendar( const uint16_t year_, 
                          const  uint8_t num_months_horizontally_, 
                          std::ostream &ostr_ );

std::optional< greg::year_month_day > ConvertToGreg( const std::string date_ );
std::optional< ifc::year_month_day  > ConvertToIFC(  const std::string date_ );

std::optional< greg::year_month_day > ConvertDateToGreg( const std::string & );
std::optional< ifc::year_month_day  > ConvertDateToIFC(  const std::string & );

void tests( );

// Code

void usage( )
{
  std::cout << "Usage: ifc [ --test-only ] [ --date-compare ] < [ --greg | --ifc ] YYYY-MM-DD > | < YearNumber >" << std::endl;
  std::cout << "  where --greg converts the Gregorian date to an IFC date." << std::endl;
  std::cout << "        --ifc  converts the IFC date to a Gregorian date." << std::endl;
  std::cout << "        --date-compare prints out a year of Gregorian and IFC dates and compares each day between them." << std::endl;
  std::cout << "        --test-only only runs tests and nothing else." << std::endl;
  exit( 1 );
}

int main( int argc_, char **argv_ )
{
  // std::cout << "Version: " << version << std::endl;

  if ( argc_ < 2 )
  {
    usage( );
  }

  bool testOnly = false;
  bool dateCompare = false;
  bool dateSet = false;
  uint16_t year = 0;

  for ( int i = 1; i < argc_; ++i )
  {
    std::string parm = argv_[ i ];

    if ( parm == "--date-compare" )
    {
      dateCompare = true;
      continue;
    }
    else if ( parm == "--ifc" )
    {
      if ( ( i + 1 ) < argc_ )
      {
        std::string param1 = argv_[ i + 1 ];
        std::optional< greg::year_month_day > gDate = ConvertDateToGreg( param1 );
        if ( gDate.has_value( ) )
        {
          std::cout << gDate.value( ) << " IFC" << std::endl;
          return 0;
        }
        else
        {
          std::cerr << param1 << " is not a valid IFC date." << std::endl;
          return 1;
        }
      }

      std::cerr << "Error: Missing parameter for --ifc" << std::endl;
      usage( );
    }
    else if ( parm == "--greg" )
    {
      if ( ( i + 1 ) < argc_ )
      {
        std::string param1 = argv_[ i + 1 ];
        std::optional< ifc::year_month_day > iDate = ConvertDateToIFC( param1 );
        if ( iDate.has_value( ) )
        {
          std::cout << iDate.value( ) << " IFC" << std::endl;
          return 0;
        }
        else
        {
          std::cerr << param1 << " is not a valid Gregorian date." << std::endl;
          return 1;
        }
      }

      std::cerr << "Error: Missing parameter for --greg" << std::endl;
      usage( );
    }
    else if ( parm == "--test-only" )
    {
      testOnly = true;
      continue;
    }

    if ( !dateSet )
    {
      dateSet = true;
      std::string yString = argv_[ i ];
      for ( unsigned idx = 0; idx < yString.size( ); ++idx )
      {
        if ( yString[ idx ] < '0' || yString[ idx ] > '9' )
        {
          std::cerr << "Error: Numeric parse error. The year should have digits 0-9." << std::endl;
          usage( );
        }
      }

      year = static_cast< uint16_t >( atoi( parm.c_str( ) ) );
      continue;
    }

    std::cerr << "Error: Unknown parameter: " << parm << std::endl;
    usage( );
  }

  if ( version == "IFC" )
  {
    if ( testOnly )
    {
      std::cout << "Starting tests." << std::endl;
    }
    tests( ); // Run the tests.
    if ( testOnly )
    {
      std::cout << "Successfully finished tests." << std::endl;
      return 0;
    }
  }

  if ( dateCompare )
  {
    DateCompare( year );
  }
  else
  {
    MakeCalendar( year, 3, std::cout );
  }

  return 0;
}

/*
Output for: Gregorian 1970

                                     1970

         Jan                      Feb                      Mar
 Su Mo Tu We Th Fr Sa     Su Mo Tu We Th Fr Sa     Su Mo Tu We Th Fr Sa Ho
           1  2  3  4                        1                        1
  5  6  7  8  9 10 11      2  3  4  5  6  7  8      2  3  4  5  6  7  8
 12 13 14 15 16 17 18      9 10 11 12 13 14 15      9 10 11 12 13 14 15
 19 20 21 22 23 24 25     16 17 18 19 20 21 22     16 17 18 19 20 21 22
 26 27 28 29 30 31        23 24 25 26 27 28        23 24 25 26 27 28 29
                                                   30 31
         Apr                      May                      Jun
 Su Mo Tu We Th Fr Sa     Su Mo Tu We Th Fr Sa     Su Mo Tu We Th Fr Sa Ho
        1  2  3  4  5                  1  2  3      1  2  3  4  5  6  7
  6  7  8  9 10 11 12      4  5  6  7  8  9 10      8  9 10 11 12 13 14
 13 14 15 16 17 18 19     11 12 13 14 15 16 17     15 16 17 18 19 20 21
 20 21 22 23 24 25 26     18 19 20 21 22 23 24     22 23 24 25 26 27 28
 27 28 29 30              25 26 27 28 29 30 31     29 30

         Jul                      Aug                      Sep
 Su Mo Tu We Th Fr Sa     Su Mo Tu We Th Fr Sa     Su Mo Tu We Th Fr Sa Ho
        1  2  3  4  5                     1  2         1  2  3  4  5  6
  6  7  8  9 10 11 12      3  4  5  6  7  8  9      7  8  9 10 11 12 13
 13 14 15 16 17 18 19     10 11 12 13 14 15 16     14 15 16 17 18 19 20
 20 21 22 23 24 25 26     17 18 19 20 21 22 23     21 22 23 24 25 26 27
 27 28 29 30 31           24 25 26 27 28 29 30     28 29 30
                          31
         Oct                      Nov                      Dec
 Su Mo Tu We Th Fr Sa     Su Mo Tu We Th Fr Sa     Su Mo Tu We Th Fr Sa Ho
           1  2  3  4                        1         1  2  3  4  5  6
  5  6  7  8  9 10 11      2  3  4  5  6  7  8      7  8  9 10 11 12 13
 12 13 14 15 16 17 18      9 10 11 12 13 14 15     14 15 16 17 18 19 20
 19 20 21 22 23 24 25     16 17 18 19 20 21 22     21 22 23 24 25 26 27
 26 27 28 29 30 31        23 24 25 26 27 28 29     28 29 30 31
                          30
*/

/*
Output for: IFC 2025

                                     2025

        January                  February                 March
 Su Mo Tu We Th Fr Sa Ho  Su Mo Tu We Th Fr Sa Ho  Su Mo Tu We Th Fr Sa Ho
  1  2  3  4  5  6  7      1  2  3  4  5  6  7      1  2  3  4  5  6  7
  8  9 10 11 12 13 14      8  9 10 11 12 13 14      8  9 10 11 12 13 14
 15 16 17 18 19 20 21     15 16 17 18 19 20 21     15 16 17 18 19 20 21
 22 23 24 25 26 27 28     22 23 24 25 26 27 28     22 23 24 25 26 27 28


        April                    May                      June
 Su Mo Tu We Th Fr Sa Ho  Su Mo Tu We Th Fr Sa Ho  Su Mo Tu We Th Fr Sa Ho
  1  2  3  4  5  6  7      1  2  3  4  5  6  7      1  2  3  4  5  6  7
  8  9 10 11 12 13 14      8  9 10 11 12 13 14      8  9 10 11 12 13 14
 15 16 17 18 19 20 21     15 16 17 18 19 20 21     15 16 17 18 19 20 21
 22 23 24 25 26 27 28     22 23 24 25 26 27 28     22 23 24 25 26 27 28


        Sol                      July                     August
 Su Mo Tu We Th Fr Sa Ho  Su Mo Tu We Th Fr Sa Ho  Su Mo Tu We Th Fr Sa Ho
  1  2  3  4  5  6  7      1  2  3  4  5  6  7      1  2  3  4  5  6  7
  8  9 10 11 12 13 14      8  9 10 11 12 13 14      8  9 10 11 12 13 14
 15 16 17 18 19 20 21     15 16 17 18 19 20 21     15 16 17 18 19 20 21
 22 23 24 25 26 27 28     22 23 24 25 26 27 28     22 23 24 25 26 27 28


        September                October                  November
 Su Mo Tu We Th Fr Sa Ho  Su Mo Tu We Th Fr Sa Ho  Su Mo Tu We Th Fr Sa Ho
  1  2  3  4  5  6  7      1  2  3  4  5  6  7      1  2  3  4  5  6  7
  8  9 10 11 12 13 14      8  9 10 11 12 13 14      8  9 10 11 12 13 14
 15 16 17 18 19 20 21     15 16 17 18 19 20 21     15 16 17 18 19 20 21
 22 23 24 25 26 27 28     22 23 24 25 26 27 28     22 23 24 25 26 27 28


        December
 Su Mo Tu We Th Fr Sa Ho
  1  2  3  4  5  6  7
  8  9 10 11 12 13 14
 15 16 17 18 19 20 21
 22 23 24 25 26 27 28 29
*/


static void MakeCalendar( const uint16_t year_, 
                          const  uint8_t num_months_horizontally_, 
                          std::ostream &ostr_ )
{
  namespace fn = rangeless::fn;
  using fn::operators::operator%;

  const bool debug = false;
  const int lineLength = 78;
  const int yearLength = 4;

  std::cout << std::string( (lineLength - yearLength ) / 2, ' ' ) << year_ << std::endl;
  std::cout << std::endl;
  
  fn::seq( [ year_, myDate = cal::sys_days{ cal::year{ year_ } / cal::January / 1 } ] ( ) mutable
  {
    auto dt = cal::year_month_day{ myDate };
    LOG( "Date: " << dt << ", Epoch: " << myDate.time_since_epoch( ) << std::endl );
    auto ret = myDate;
    myDate = myDate + cal::days{ 1 };
    // std::cout << "Gen: " << cal::format( "%y-%m-%d", ret ) << std::endl;
    return dt.year( ) == cal::year{ year_ } ? ret : fn::end_seq();
  })

  % fn::group_adjacent_by( [ ] ( const date_t &d_ )
  {
    cal::year_month_day gregLastSunday{ ( cal::year_month_day{ d_ }.year( ) - cal::years( 1 ) ) / cal::December / cal::Sunday[ cal::last ] };
    cal::year_month_day ifcLastSunday{  ( cal::year_month_day{ d_ }.year( ) - cal::years( 0 ) ) / cal::January  / 1                        };
    cal::year_month_day date1 = version == "IFC" ? ifcLastSunday : gregLastSunday;

    cal::year_month_day date2 { d_ };
    auto d1 = cal::local_days( date1 );
    auto d2 = cal::local_days( date2 );
    int wn = greg::duration_cast< cal::weeks >( d2 - d1 ).count( );
    if ( version == "IFC" )
    {
      // If it is the last day of year or year is leap year and day of year is greather than leap day then keep it in the same week
      // by reducing the week number.
      // FIXME: I think a better way is to use the last month and/or last day and compare with that
      // but I will do that in the future.
      unsigned dayNum = static_cast< unsigned >( date2.day( ) );
      if ( ( dayNum == 29 ) ||
          ( ( dayNum == 7 || dayNum == 14 || dayNum == 21 || dayNum == 28 ) && static_cast< unsigned >( date2.month( ) ) > ifc::LeapMonth && date2.year( ).is_leap( ) ) )
      {
        --wn;
      }
    }
    // std::cout << "Date: " << date2 << " Week: " << wn << std::endl; 
    return std::make_pair( date2.month( ), wn );
  })

    // format a line for a week, e.g. "       1  2  3  4  5"
  % fn::transform( [ & ] ( dates_t wk_dates ) -> std::pair< cal::month, std::string >
  {
    auto first = wk_dates.front( );
    auto firstDate = cal::year_month_day{ first };
    auto weekDay = cal::weekday{ firstDate };
    auto index = weekDay.c_encoding( );
    const auto left_pad_amt = size_t( 3 * index );
#if 0
    std::cout << "WeekDateFront: " << firstDate <<
      ", Size: " << wk_dates.size( ) <<
      ", WeekDay: " << index <<
      ", LeftPad: " << left_pad_amt <<
      std::endl;
#endif
    std::string weekStr = wk_dates % fn::foldl( std::string( left_pad_amt, ' ' ),
    [ ]( std::string retWk_, const date_t &d_ )
    {
      auto date = cal::year_month_day{ d_ };
      unsigned day = static_cast< unsigned >( date.day( ) );
      return std::move( retWk_ )
        + " " + std::format( "{:2}", day );
    } );

    return { cal::year_month_day{ first }.month( ), weekStr };
    })

  % fn::group_adjacent_by( fn::by::first{ } ) // by month

  % fn::in_groups_of( num_months_horizontally_ )

  % fn::for_each( [ & ] ( const auto &group ) // group: vec< vec< (month, formatted-week-string) > >
  {
    for ( int row = -2; row < 6; row++ )
    { // month-name + weekdays-header + up to 6 week-lines
      for ( const auto &mo : group )
      {
        ostr_ << std::setiosflags( std::ios::left ) 
              << std::setw( 25 )
              << (   row == -2          ?  "        " + std::format( "{}", mo.front( ).first )
           :         row == -1          ?  " Su Mo Tu We Th Fr Sa Ho"
           : size_t( row ) < mo.size( ) ?  mo[ row ].second // formatted week
           :                               "                     " );
      }

      ostr_ << "\n";
    }
  });
}


void DateCompare( const uint16_t year_ )
{
  // Exercise the conversion to and from YMD <-> DAYS_SINCE_EPOCH.
  for ( greg::sys_days doe = greg::year_month_day{ greg::year( year_ ) / 1 / 1 };
        greg::year_month_day( doe ).year( ) == greg::year( year_ );
        doe = doe + greg::days( 1 ) )
  {
    greg::year_month_day gYmd = doe;
    ifc::year_month_day  iYmd = ifc::sys_days( doe );

    std::cout
      << "Gregorian: "
      << gYmd
      << " ( "
      << greg::weekday( doe )
      << " "
      << year_ 
      << " "
      << gYmd.month( )
      << " "
      << gYmd.day( )
      << " ) = IFC "
      << iYmd
      << " ( "
      << ifc::weekday( doe )
      << " "
      << year_
      << " "
      << iYmd.month( )
      << " "
      << iYmd.day( )
      << " )"
      << std::endl; 
  }
}


std::optional< greg::year_month_day > ConvertToGregorian( const std::string date_ )
{
  int y = std::stoi( date_.substr( 0, 4 ) );
  int m = std::stoi( date_.substr( 5, 2 ) );
  int d = std::stoi( date_.substr( 8, 2 ) );

  auto gTimePoint = greg::year_month_day( greg::year( y ) / m / d );

  if ( !gTimePoint.ok( ) )
  {
    return { };
  }

  return gTimePoint;
}

std::optional< ifc::year_month_day > ConvertToIFC( const std::string date_ )
{
  int y = std::stoi( date_.substr( 0, 4 ) );
  int m = std::stoi( date_.substr( 5, 2 ) );
  int d = std::stoi( date_.substr( 8, 2 ) );

  auto iTimePoint = ifc::year_month_day( ifc::year(  y ) / m / d );

  if ( !iTimePoint.ok( ) )
  {
    return { };
  }

  return iTimePoint;
}

void TestDate( const std::string &sDate_, const unsigned expectedWeekDay_ )
{
  const bool debug = false;

  LOG( std::endl );
  LOG( "*** TEST DATE: " << sDate_ << std::endl );

  int y = std::stoi( sDate_.substr( 0, 4 ) );
  int m = std::stoi( sDate_.substr( 5, 2 ) );
  int d = std::stoi( sDate_.substr( 8, 2 ) );

  cal::year_month_day ymd{ cal::year( y ) / m / d };
  cal::sys_days doe = ymd;

#if 1
  auto weekday = cal::weekday( doe );
  // Calculate the week number of the month
  unsigned dayNumber = static_cast< unsigned >( ymd.day( ) );
  int weekNumber = static_cast< int >( dayNumber - 1 ) / 7 + 1;
  cal::sys_days toDay = cal::sys_days( ymd );
  cal::year_month_day fromDay = cal::year_month_day( toDay );
  LOG( "DOE: " << doe.time_since_epoch( )
        << ", Wk: " << weekNumber
        << ", EWday: " << expectedWeekDay_
        << ", Wkday: " << weekday
        << ", Day: " << ymd
        << ", FromDay: " << fromDay 
        << ", ToDay: " << toDay.time_since_epoch( ).count( )
        << std::endl );
  std::stringstream ss1;
  ss1 << ymd;
  std::stringstream ss2;
  ss2 << toDay;
  assert( doe == fromDay );
  assert( ymd == toDay );

  // Verify weekdays.
  if ( weekday == cal::Sunday ) // Sunday
  {
    assert( ymd.day( ) == cal::day( 1 ) || ymd.day( ) == cal::day(  8 ) || ymd.day( ) == cal::day( 15 ) || ymd.day( ) == cal::day( 22 ) );
  }
  else if ( weekday == cal::Monday ) // Monday
  {
    assert( ymd.day( ) == cal::day( 2 ) || ymd.day( ) == cal::day(  9 ) || ymd.day( ) == cal::day( 16 ) || ymd.day( ) == cal::day( 23 ) );
  }
  else if ( weekday == cal::Tuesday ) // Tuesday
  {
    assert( ymd.day( ) == cal::day( 3 ) || ymd.day( ) == cal::day( 10 ) || ymd.day( ) == cal::day( 17 ) || ymd.day( ) == cal::day( 24 ) );
  }
  else if ( weekday == cal::Wednesday ) // Wednesday
  {
    assert( ymd.day( ) == cal::day( 4 ) || ymd.day( ) == cal::day( 11 ) || ymd.day( ) == cal::day( 18 ) || ymd.day( ) == cal::day( 25 ) );
  }
  else if ( weekday == cal::Thursday ) // Thursday
  {
    assert( ymd.day( ) == cal::day( 5 ) || ymd.day( ) == cal::day( 12 ) || ymd.day( ) == cal::day( 19 ) || ymd.day( ) == cal::day( 26 ) );
  }
  else if ( weekday == cal::Friday ) // Friday
  {
    assert( ymd.day( ) == cal::day( 6 ) || ymd.day( ) == cal::day( 13 ) || ymd.day( ) == cal::day( 20 ) || ymd.day( ) == cal::day( 27 ) );
  }
  else if ( weekday == cal::Saturday ) // Saturday
  {
    assert( ymd.day( ) == cal::day( 7 ) || ymd.day( ) == cal::day( 14 ) || ymd.day( ) == cal::day( 21 ) || ymd.day( ) == cal::day( 28 ) );
  }
  else if ( weekday.c_encoding( ) == 7 ) // Hol
  {
    assert( ymd.day( ) == cal::day( 29 ) );
  }
  
  assert( expectedWeekDay_ == weekday.c_encoding( ) );
  #endif
}

void DateLoop( const std::string& startDate_, const int count_, const int delta_, const bool debug )
{
  LOG( std::endl );
  LOG( "DateLoop Delta: " << delta_ << std::endl );
  LOG( std::endl );

  int y = std::stoi( startDate_.substr( 0, 4 ) );
  int m = std::stoi( startDate_.substr( 5, 2 ) );
  int d = std::stoi( startDate_.substr( 8, 2 ) );

  std::optional< cal::sys_days > last;

  auto delta = cal::days( delta_ );

  cal::sys_days doe = cal::year_month_day{ cal::year( y ) / m / d };
  unsigned int nWeekDay = cal::weekday( doe ).c_encoding( );

  // Exercise the conversion to and from YMD <-> DAYS_SINCE_EPOCH.
  for ( ;
        abs( doe.time_since_epoch( ).count( ) ) != count_;
        doe = doe + cal::days( delta_ ) )
  {
    if ( last.has_value( ) )
    {
      auto diff = cal::days( doe - last.value( ) );
    
      delta_ > 0 ? assert( diff == delta ) : assert( diff == delta );
    }

    last = doe;
    cal::year_month_day ymd = doe;

    std::string ys = std::format( "{:04}", static_cast< int >(      ymd.year( )  ) );
    std::string ms = std::format( "{:02}", static_cast< unsigned >( ymd.month( ) ) );
    std::string ds = std::format( "{:02}", static_cast< unsigned >( ymd.day( )   ) );

    std::string sDoe = ys + "-" + ms + "-" + ds;

    if ( ymd.day( ) == cal::day( 29 ) && version == "IFC" )
    {
      TestDate( sDoe, 7 ); // Special "hol" day in between Saturday and Sunday.
      nWeekDay = delta_ > 0 ? 0 : 6; // After the special day then the next day is Sunday for delta_ > 0 else Saturday.
    }
    else
    {
      TestDate( sDoe, nWeekDay );
      int nd = delta_ > 0 ? 1 : 6; // Next day, either add 1 for +delta or 6 for -delta is the same as subtracting 1 in modulo aritmetic.
      nWeekDay = nWeekDay + nd;
      nWeekDay = nWeekDay % 7; 
    }
  }
}

std::optional< greg::year_month_day > ConvertDateToGreg( const std::string& ifcDate_ )
{
  auto iTimePoint = ConvertToIFC( ifcDate_ );

  if ( !iTimePoint.has_value( ))
  {
    return { };
  }

  ifc::sys_days iDoy = ifc::sys_days( iTimePoint.value( ) );
  greg::year_month_day gTimePoint = greg::year_month_day( iDoy );
  return gTimePoint;
}

std::optional< ifc::year_month_day > ConvertDateToIFC( const std::string& gregDate_ )
{
  auto gTimePoint = ConvertToGregorian( gregDate_ );

  if ( !gTimePoint.has_value( ) )
  {
    return { };
  }

  greg::sys_days gDoy = greg::sys_days( gTimePoint.value( ) );
  ifc::year_month_day iTimePoint = ifc::year_month_day( gDoy );
  return iTimePoint;
}

void tests( )
{
  bool debug = false;
#if 1
  LOG( "*** Tests Begin:" << std::endl );
  auto day0 = greg::year_month_day( greg::year( 1970 ), greg::month( 1 ), greg::day( 1 ) );
  LOG( "Day 0 = " << day0 << std::endl );
  auto convertDays = greg::sys_days( day0 );
  LOG( "Convert Days = " << convertDays << std::endl );
  LOG( "Convert Days(epoch) = " << convertDays.time_since_epoch( ) << std::endl );
  ifc::year_month_day ifcYmd = ifc::year_month_day( convertDays );
  LOG( "IFC YMD = " << ifcYmd << std::endl );
  cal::weekday weekday = cal::sys_days( ifcYmd ); 
  LOG( "Weekday = " << weekday << std::endl );
 
  LOG( std::endl );
  LOG( "*** Begin Loop Tests" << std::endl );
#endif

#if 1
  // Individual tests.

  // First test Epoch date 0.
  TestDate( "1970-01-01", 0 );
  TestDate( "1970-01-02", 1 );
  TestDate( "1970-13-28", 6 );
  TestDate( "1970-13-29", 7 );

  TestDate( "1971-01-01", 0 );

  // Now test Leap Year.

  // Beginning of year.
  TestDate( "1968-01-01", 0 );

  // Middle of year at Leap Day.
  TestDate( "1968-06-28", 6 );
  if constexpr ( ifc::LeapMonth == 2 )
  {
    TestDate( "1968-02-29", 7 );
  }
  else if constexpr ( ifc::LeapMonth == 6 )
  {
    TestDate( "1968-06-29", 7 );
  }
  TestDate( "1968-07-01", 0 );
  TestDate( "1968-07-02", 1 );

  // End of year.
  TestDate( "1968-13-27", 5 );
  TestDate( "1968-13-28", 6 );
  TestDate( "1968-13-29", 7 );
#endif

  DateLoop( "1968-01-01", 1500,  1, debug ); // Forward
  DateLoop( "1968-01-01", 1500, -1, debug ); // Backware

  DateLoop( "1970-01-01", 1500,  1, debug ); // Forward
  DateLoop( "1970-01-01", 1500, -1, debug ); // Backwards

  LOG( "*** Tests End:" << std::endl );
  LOG( std::endl );
}
