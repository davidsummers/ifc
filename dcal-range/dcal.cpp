//
// Simple program to exercise the "dcal" calendar.
//

#include <iomanip>
#include <iostream>

#include "dcal.h"

template < class D >
void limit( const std::string &msg )
{
  using namespace std::chrono;
  using dsecs = sys_time< duration< double > >;

  constexpr auto ymin = sys_days{ year::min( )/January/1 };
  constexpr auto ymax = sys_days{ year::max( )/12/last   };
  constexpr auto dmin = sys_time< D >::min( );
  constexpr auto dmax = sys_time< D >::max( );

  std::cout << std::left << std::setw( 24 ) << msg << " : [";

  if ( ymin > dsecs{ dmin } )
  {
    std::cout << ymin;
  }
  else
  {
    std::cout << dmin;
  }

  std::cout << ", ";

  if ( ymax < dsecs{ dmax } )
  {
    std::cout << ymax;
  }
  else
  {
    std::cout << dmax;
  }

  std::cout << "]" << std::endl;
}

void limits( )
{
  using namespace std::chrono;
  using namespace std;
  using picoseconds = duration< int64_t, pico> ;
  using fs = duration<int64_t, ratio_multiply< ratio< 100 >, nano > >;

  limit< picoseconds  >( "picoseconds range is"     );
  limit< nanoseconds  >( "nanoseconds range is"     );
  limit< fs           >( "FS system_clock range is" );
  limit< microseconds >( "microseconds range is"    );
  limit< milliseconds >( "milliseconds range is"    );
  limit< seconds      >( "seconds range is"         );
  limit< minutes      >( "minutes range is"         );
  limit< hours        >( "hours range is"           );

  std::cout << std::endl;
}


int main()
{
  std::cout << "Hello Time World!" << std::endl;
  std::cout << std::endl;

  // Show limits of dates and times.
  limits( );

  // Show "now" in DCAL calendar.
  auto timePoint = std::chrono::system_clock::now( );

  std::chrono::year_month_day nRightNow{ std::chrono::floor< std::chrono::days >( timePoint ) };
  std::cout << "Rignt now in norm calendar is: " << nRightNow << std::endl;

  dcal::year_month_day dRightNow{ std::chrono::floor< std::chrono::days >( timePoint ) };
  std::cout << "Right now in DCAL calendar is: " << dRightNow << std::endl;
  std::cout << std::endl;

  // Exercise calendars

  int year = 30000;

  std::chrono::year_month_day gDate1 { std::chrono::year(-year)/1/1 };
  std::chrono::sys_days myDays = gDate1;
  dcal::year_month_day dDate1 { myDays };

  std::cout << "Start gDate date is " << gDate1 << std::endl;
  std::cout << "Start dDate date is " << dDate1 << std::endl;

  myDays = dDate1;
  gDate1 = myDays;

  std::cout << "RTT gDate date is " << gDate1 << std::endl;

  bool found = false;

  for ( ; ( (int) gDate1.year( ) ) < year; )
  {
    gDate1 = std::chrono::year_month_day( std::chrono::local_days( gDate1 ) + std::chrono::days( 1 ) );
    dDate1 = dcal::year_month_day( dcal::local_days( dDate1 ) + dcal::days( 1 ) );

    if ( (int) gDate1.year( ) % 1000 == 0 && (unsigned) gDate1.month( ) == 1 && (unsigned) gDate1.day( ) == 1 )
    {
      std::cout << "My gDate date is " << gDate1 << std::endl;
      std::cout << "My dDate date is " << dDate1 << std::endl;
      std::cout << std::endl;
      int debug = 1;
    }

    if ( (unsigned) gDate1.month( ) == (unsigned) dDate1.month( ) &&
         (unsigned) gDate1.day( )   == (unsigned) dDate1.day( )   )
    {
      if ( found == false )
      {
        found = true;

        std::cout << "My gDate date is " << gDate1 << std::endl;
        std::cout << "My dDate date is " << dDate1 << std::endl;
        std::cout << std::endl;
      }
    }
    else
    {
      found = false;
    }
  }

  return 0;
}
