#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <ranges>
#include <sstream>
#include <string_view>
#include <vector>

using namespace std::string_literals;

int main()
{
   std::cout << "Part 1: " <<
      std::ranges::fold_left(
         std::forward<std::ostringstream>( (std::ostringstream() << std::ifstream( "input.txt" ).rdbuf()) ).str()
         | std::views::filter( []( char c ) { return c > 'a' && c < 'z'; }),
         0l, []( int32_t n, char c ) { n++; while ("roygbv"[n % 6] != c) n++; return n; } ) << std::endl;

   std::cout << "Part 2: " <<
      std::ranges::fold_left(
         std::ranges::fold_left(
            std::forward<std::ostringstream>( (std::ostringstream() << std::ifstream( "input.txt" ).rdbuf()) ).str()
            | std::views::filter( []( char c ) { return c > 'a' && c < 'z'; } ),
            std::map< char, int64_t >(), []( auto m, char c ) { m[c]++; return m; } )
         | std::views::transform( []( auto counts ) { return counts.second ? ((counts.second * 6) - 1) : 0; } ),
         0, std::plus{} ) << std::endl;
}
