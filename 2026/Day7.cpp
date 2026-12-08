#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <set>
#include <map>
#include <assert.h>
#include <deque>
#include <numeric>
#include <cmath>

//--------------------------------------------------------------------------------------------------------------
// Reusable Bits

using namespace std::string_literals;

using uint8 = uint8_t;
using int8 = int8_t;
using uint32 = uint32_t;
using int32 = int32_t;
using uint64 = uint64_t;
using int64 = int64_t;

struct SVec2
{
   SVec2 operator+( SVec2 const& rhs ) const { return SVec2{ x + rhs.x,y + rhs.y }; }
   SVec2 operator-( SVec2 const& rhs ) const { return SVec2{ x - rhs.x,y - rhs.y }; }
   bool operator<( SVec2 const& rhs ) const
   {
      if (x == rhs.x) return y < rhs.y;
      return x < rhs.x;
   }
   bool operator==( SVec2 const& rhs ) const
   {
      return x == rhs.x && y == rhs.y;
   }

   bool operator!=( SVec2 const& rhs ) const
   {
      return x != rhs.x || y != rhs.y;
   }

   int32_t x; int32_t y;
};

struct SVec3
{
   SVec3 operator+( SVec3 const& rhs ) const { return SVec3{ x + rhs.x, y + rhs.y, z + rhs.z }; }
   SVec3 operator-( SVec3 const& rhs ) const { return SVec3{ x - rhs.x, y - rhs.y, z - rhs.z }; }
   bool operator<( SVec3 const& rhs ) const
   {
      if (x == rhs.x && y == rhs.y) return z < rhs.z;
      if (x == rhs.x) return y < rhs.y;
      return x < rhs.x;
   }
   bool operator==( SVec3 const& rhs ) const
   {
      return x == rhs.x && y == rhs.y && z == rhs.z;
   }

   bool operator!=( SVec3 const& rhs ) const
   {
      return x != rhs.x && y != rhs.y && z != rhs.z;
   }

   int32_t x; int32_t y; int32_t z;
};

struct SVec2f
{
   SVec2f operator+( SVec2f const& rhs ) const { return SVec2f{ x + rhs.x,y + rhs.y }; }
   SVec2f operator-( SVec2f const& rhs ) const { return SVec2f{ x - rhs.x,y - rhs.y }; }
   SVec2f operator*( float const rhs ) const { return SVec2f{ x * rhs, y * rhs }; }
   SVec2f operator/( float const rhs ) const { return SVec2f{ x / rhs, y / rhs }; }

   float x; float y;
};


std::vector<std::string> read_file( char const* const fileName )
{
   std::vector<std::string> result;
   std::ifstream inFile( fileName );

   while (inFile)
   {
      std::string str;
      std::getline( inFile, str );
      result.push_back( str );
   }
   return result;
}

std::vector<std::string> split_strings( std::vector< std::string > const& inStrings, std::string const& token )
{
   std::vector<std::string> result;
   for (std::string const& inString : inStrings)
   {
      std::string remainingString = inString;

      while (!remainingString.empty())
      {
         size_t const tokenPos = remainingString.find( token );

         if (tokenPos == std::string::npos)
         {
            break;
         }

         result.push_back( remainingString.substr( 0, tokenPos ) );
         remainingString = remainingString.substr( tokenPos + token.size() );
      }

      if (!remainingString.empty())
      {
         result.push_back( remainingString );
      }
   }

   return result;
}

// strips out everything except integers
std::vector<int64_t> parse_int64( std::string const& str )
{
   std::vector< int64_t > result;

   std::string currentBuffer;

   for (auto c : str)
   {
      if (c >= '0' && c <= '9' || c == '-')
      {
         currentBuffer += c;
      }
      else if (!currentBuffer.empty())
      {
         result.push_back( std::stoll( currentBuffer ) );
         currentBuffer.clear();
      }
   }

   if (!currentBuffer.empty())
   {
      result.push_back( std::stoll( currentBuffer ) );
   }

   return result;
}

std::vector<int32_t> parse_int32( std::string const& str )
{
   std::vector< int32_t > result;

   std::string currentBuffer;

   for (auto c : str)
   {
      if (c >= '0' && c <= '9' || c == '-')
      {
         currentBuffer += c;
      }
      else if (!currentBuffer.empty())
      {
         result.push_back( std::stoi( currentBuffer ) );
         currentBuffer.clear();
      }
   }

   if (!currentBuffer.empty())
   {
      result.push_back( std::stoi( currentBuffer ) );
   }

   return result;
}

std::vector<std::string> split_string( std::string const& inString, std::string const& token )
{
   return split_strings( { inString }, token );
}

std::vector<int64_t> to_int64( std::vector<std::string> const& strings )
{
   std::vector< int64_t > result;
   for (std::string const& str : strings)
   {
      result.push_back( std::stoll( str ) );
   }
   return result;
}

std::vector<int32_t> to_int32( std::vector<std::string> const& strings )
{
   std::vector< int32_t > result;
   for (std::string const& str : strings)
   {
      result.push_back( std::stoi( str ) );
   }
   return result;
}

std::vector<uint8_t> to_uint8( std::vector<std::string> const& strings )
{
   std::vector< uint8_t > result;
   for (std::string const& str : strings)
   {
      result.push_back( std::stoi( str ) );
   }
   return result;
}

// End Reusable Bits
//--------------------------------------------------------------------------------------------------------------

struct LocationInstruction
{
   SVec2 location;
   bool between{ false };
   bool relative{ false };
   bool known{ false };

   std::string firstLocation;
   std::string secondLocation;
};

void solve_part1( std::vector<std::string> const& values )
{
   std::map< std::string, LocationInstruction > locations;

   for (std::string const& value : values)
   {
      if (value.empty()) continue;

      std::vector< std::string > splitValues = split_string( value, " " );

      if (splitValues[2] == "at")
      {
         auto pos  = to_int32( split_string( splitValues[3], ","));
         locations[splitValues[0]] = LocationInstruction{ .location { pos[0], pos[1]}, .known = true };
      }
      else if (splitValues[2] == "between")
      {
         locations[splitValues[0]] = LocationInstruction{ .between = true, .firstLocation = splitValues[3], .secondLocation = splitValues[5]};
      }
      else
      {
         auto pos = to_int32( split_string( splitValues[2], "," ) );
         locations[splitValues[0]] = LocationInstruction{ .location { pos[0], pos[1]}, .relative = true, .firstLocation = splitValues[4] };
      }
   }

   while (!locations["SHOVEL"].known)
   {
      for (auto & loc : locations)
      {
         if (!loc.second.known)
         {
            if (loc.second.between)
            {
               auto f = locations[loc.second.firstLocation];
               auto s = locations[loc.second.secondLocation];

               if (f.known && s.known)
               {
                  loc.second.known = true;
                  loc.second.location.x = (f.location.x + s.location.x) / 2;
                  loc.second.location.y = (f.location.y + s.location.y) / 2;
               }
            }
            else if (loc.second.relative)
            {
               auto f = locations[loc.second.firstLocation];

               if (f.known)
               {
                  loc.second.known = true;
                  loc.second.location = loc.second.location + f.location;
               }
            }
         }
      }
   }

   auto answer = locations["SHOVEL"];

   std::cout << "Part 1: " << answer.location.x << "," << answer.location.y << std::endl;
}

struct row
{
   std::vector< float > rowData;
   SVec2f result{ 0.f, 0.f };
};

bool is_small( float const f )
{
   return std::abs( f ) < 0.00001f;
}

void GaussJordan( std::vector< row >& matrix )
{
   for ( size_t i = 0, pivotColumn = 0; i < matrix.size(); ++i, ++pivotColumn )
   {
      for (;;)
      {
         if (pivotColumn >= matrix[i].rowData.size())
         {
            return;
         }

         // find the next pivot
         if (is_small( matrix[i].rowData[pivotColumn] ))
         {
            for (size_t j = i + 1; j < matrix.size(); ++j)
            {
               if (!is_small( matrix[j].rowData[pivotColumn] ))
               {
                  std::swap( matrix[i], matrix[j] );
                  break;
               }
            }
         }

         // not all columns contribute to the solution
         if (is_small( matrix[i].rowData[pivotColumn] ))
         {
            pivotColumn++;
         }
         else
         {
            break;
         }
      }

      // do the reduction

      // normalize the selected row
      float const divisor = 1.f / matrix[i].rowData[pivotColumn];

      for (size_t j = 0; j < matrix[i].rowData.size(); ++j)
      {
         matrix[i].rowData[j] *= divisor;
      }
      matrix[i].result = matrix[i].result * divisor;

      // subtract from the rest of the matrix
      for (size_t j = 0; j < matrix.size(); ++j)
      {
         if (i == j) continue;
         float const multiplier = matrix[j].rowData[pivotColumn];
         for (size_t k = 0; k < matrix[j].rowData.size(); ++k)
         {
            matrix[j].rowData[k] -= matrix[i].rowData[k] * multiplier;
         }
         matrix[j].result = matrix[j].result - matrix[i].result * multiplier;
      }
   }
}

void solve_part2( std::vector<std::string> const& values )
{
   std::map< std::string, std::vector< LocationInstruction > > locations;

   std::set< std::string > names;
   for (std::string const& value : values)
   {
      if (value.empty()) continue;

      std::vector< std::string > splitValues = split_string( value, " " );

      names.insert( splitValues[0] );

      if (splitValues[2] == "at")
      {
         auto pos = to_int32( split_string( splitValues[3], "," ) );
         locations[splitValues[0]].push_back( LocationInstruction{ .location { pos[0], pos[1]}, .known = true } );
      }
      else if (splitValues[2] == "between")
      {
         locations[splitValues[0]].push_back( LocationInstruction{ .between = true, .firstLocation = splitValues[3], .secondLocation = splitValues[5] } );
         names.insert( splitValues[3] );
         names.insert( splitValues[5] );
      }
      else
      {
         auto pos = to_int32( split_string( splitValues[2], "," ) );
         locations[splitValues[0]].push_back( LocationInstruction{ .location { pos[0], pos[1]}, .relative = true, .firstLocation = splitValues[4] } );
         names.insert( splitValues[4] );
      }
   }

   std::map< std::string, int32_t > offsets;

   int32_t i = 0;
   for (auto& name : names)
   {
      offsets[name] = i++;
   }

   // My first solution was to do something similar to part 1, but when I wasn't
   // getting an answer that converged after multiple rewrites I noticed that there 
   // were circular relationships between some of the instructions and I had to 
   // rework my approach. This is simlar to the joltages solution from last year.
   std::vector< row > matrix;
   for (auto& location : locations)
   {
      for (auto const& current : location.second)
      {
         row data{ .rowData = std::vector<float>( i, 0 ) };
         if (current.known)
         {
            // A = location
            data.rowData[offsets[location.first]] = 1.f;
            data.result = SVec2f{ float( current.location.x ), float( current.location.y ) };
         }
         else if (current.relative)
         {
            // A - B = delta
            data.rowData[offsets[location.first]] = 1.f;
            data.rowData[offsets[current.firstLocation]] = -1.f;
            data.result = SVec2f{ float( current.location.x ), float( current.location.y ) };
         }
         else if ( current.between )
         {
            // A =0.5( B + C ) -> A = 0.5B + 0.5C  ->  A - 0.5 B - 0.5 C = 0
            data.rowData[offsets[location.first]] = 1.f;
            data.rowData[offsets[current.firstLocation]] = -0.5f;
            data.rowData[offsets[current.secondLocation]] = -0.5f;
         }

         matrix.push_back( data );
      }
   }

   GaussJordan( matrix );

   std::cout << "Part 2: " << matrix.back().result.x << "," << matrix.back().result.y << std::endl;
}

void test()
{
   std::vector< std::string > testdata(
      {
         "A is at 10606,13707",
         "B is +17,-161 from A",
         "C is -91,+60 from D",
         "E is at 10379,13888",
         "G is +0,-0 from H",
         "SHOVEL is between F and C",
         "F is at 9960,13817",
         "D is between E and B",
      }
      );
   solve_part1( testdata );
}

int main( int argc, char* argv[] )
{
   test();

   if (argc != 2)
   {
      return -1;
   }

   std::vector<std::string> const contents = read_file( argv[1] );

   solve_part1( contents );
   solve_part2( contents );

   return 0;
}
