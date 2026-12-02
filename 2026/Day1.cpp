#include <iostream>
#include <fstream>
#include <sstream>
#include <ranges>
#include <iterator>
#include <algorithm>
#include <vector>
#include <string_view>
#include <tuple>
#include <set>
#include <map>
#include <numeric>

using namespace std::string_literals;

int main()
{
   std::cout << "Part 1: " <<
      std::ranges::fold_left(
         std::ranges::fold_left(
            std::ranges::fold_left(
               std::forward<std::ostringstream>( (std::ostringstream() << std::ifstream( "input.txt" ).rdbuf()) ).str()
               | std::views::split( "\n"s )
               | std::views::transform( []( auto&& range ) {return std::string_view( range ); } )
               | std::views::filter( []( auto const& str ) { return !str.empty(); } )
               | std::views::transform( []( auto const& s ) { return std::stoi( std::string( s ) ); } ),
               std::map< int32_t, int64_t >(), []( auto m, int32_t const num ) { m[num]++; return m; } )
            | std::ranges::to<std::vector>(),
            std::vector < std::pair<int32_t, int64_t > >(), []( auto v, auto const p )
            { v.insert( std::lower_bound( v.begin(), v.end(), p, []( auto  const l, auto const r ) { return l.second > r.second; } ), p ); return v; } )
         | std::views::take( 3 ),
         1, []( auto l, auto r ) { return l * r.first;  } ) << std::endl;

   std::cout << "Part 2: " <<
      std::ranges::fold_left(
         std::ranges::fold_left(
            std::ranges::fold_left(
               std::forward<std::ostringstream>( (std::ostringstream() << std::ifstream( "input.txt" ).rdbuf()) ).str()
               | std::views::split( "\n"s )
               | std::views::transform( []( auto&& range ) {return std::string_view( range ); } )
               | std::views::filter( []( auto const& str ) { return !str.empty(); } )
               | std::views::transform( []( auto const& s ) { return std::stoi( std::string( s ) ); } ),
               std::map< int32_t, int64_t >(), []( auto m, int32_t const num ) { m[num]++; return m; } )
            | std::ranges::to<std::vector>(),
            std::vector < std::pair<int32_t, int64_t > >(), []( auto v, auto const p )
            { v.insert( std::lower_bound( v.begin(), v.end(), p, []( auto  const l, auto const r ) { return l.second < r.second; } ), p ); return v; } )
         | std::views::take( 3 ),
         1, []( auto l, auto r ) { return l * r.first;  } ) << std::endl;
}
