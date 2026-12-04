#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <ranges>
#include <sstream>
#include <string_view>
#include <vector>

using namespace std::string_literals;

int main()
{
   std::cout << "Part 1: " <<
      std::invoke( []( std::set< std::pair<int64_t, int64_t> > const& trees ) -> int32_t {
         return std::ranges::fold_left( trees
                                        | std::views::transform( [&trees]( auto tree ) {
                                           return std::ranges::fold_left(
                                              trees
                                              | std::views::filter( [&tree]( auto nextTree ) { return nextTree.first > tree.first && nextTree.second == tree.second; } )
                                              | std::views::filter( [&tree, &trees]( auto nextTree ) { return trees.find( std::pair{ tree.first, tree.second + (nextTree.first - tree.first) } ) != trees.end() &&
                                                                                                              trees.find( std::pair{ tree.first + (nextTree.first - tree.first), tree.second + (nextTree.first - tree.first) } ) != trees.end(); } )
                                              | std::views::transform( []( auto ) { return 1; } ), 0, std::plus() ); } ), 0, std::plus() ); },
                   std::forward<std::ostringstream>( (std::ostringstream() << std::ifstream( "input.txt" ).rdbuf()) ).str()
                   | std::views::split( "\n"s )
                   | std::views::transform( []( auto&& range ) { return std::string( std::string_view( range ) ); } )
                   | std::views::filter( []( auto const& str ) { return !str.empty(); } )
                   | std::views::enumerate
                   | std::views::transform( []( auto p ) {
                      return std::pair<int64_t, std::vector<int64_t> >
                      { std::get<0>( p ),
                         std::get<1>( p )
                         | std::views::enumerate
                         | std::views::filter( []( auto c ) { return std::get<1>( c ) == '#'; } )
                         | std::views::transform( []( auto c ) { return std::get<0>( c ); } )
                         | std::ranges::to<std::vector>()
                      }; } )
                   | std::views::transform( []( auto p ) { return std::ranges::fold_left( p.second, std::vector < std::pair< int64_t, int64_t > >(), [p]( std::vector < std::pair< int64_t, int64_t > >v, int64_t const k ) { return std::vector( { v, std::vector( 1, std::pair{ p.first, k } ) } ) | std::views::join | std::ranges::to< std::vector >(); } ); } )
                   | std::views::join
                   | std::ranges::to<std::set>() ) << std::endl;

   std::cout << "Part 2: " <<
      std::invoke( []( std::set< std::pair<int64_t, int64_t> > const& trees ) -> int32_t {
         return std::ranges::fold_left( trees
                                        | std::views::transform( [&trees]( auto tree ) {
                                           return std::ranges::fold_left(
                                              trees
                                              | std::views::filter( [&tree]( auto nextTree ) { return nextTree.first > tree.first && nextTree.second >= tree.second; } )
                                              | std::views::filter( [&tree, &trees]( auto nextTree ) { return trees.find( std::pair{ tree.first - (nextTree.second - tree.second), tree.second + (nextTree.first - tree.first) } ) != trees.end() &&
                                                                                                              trees.find( std::pair{ nextTree.first - (nextTree.second - tree.second), nextTree.second + (nextTree.first - tree.first) } ) != trees.end(); } )
                                              | std::views::transform( []( auto ) { return 1; } ), 0, std::plus() ); } ), 0, std::plus() ); },
                   std::forward<std::ostringstream>( (std::ostringstream() << std::ifstream( "input.txt" ).rdbuf()) ).str()
                   | std::views::split( "\n"s )
                   | std::views::transform( []( auto&& range ) { return std::string( std::string_view( range ) ); } )
                   | std::views::filter( []( auto const& str ) { return !str.empty(); } )
                   | std::views::enumerate
                   | std::views::transform( []( auto p ) {
                      return std::pair<int64_t, std::vector<int64_t> >
                      { std::get<0>( p ),
                         std::get<1>( p )
                         | std::views::enumerate
                         | std::views::filter( []( auto c ) { return std::get<1>( c ) == '#'; } )
                         | std::views::transform( []( auto c ) { return std::get<0>( c ); } )
                         | std::ranges::to<std::vector>()
                      }; } )
                   | std::views::transform( []( auto p ) {return std::ranges::fold_left( p.second, std::vector < std::pair< int64_t, int64_t > >(), [p]( std::vector < std::pair< int64_t, int64_t > >v, int64_t const k ) { return std::vector({ v, std::vector( 1, std::pair{ p.first, k } ) }) | std::views::join | std::ranges::to< std::vector >(); } ); } )
                   | std::views::join
                   | std::ranges::to<std::set>() ) << std::endl;
}
}
