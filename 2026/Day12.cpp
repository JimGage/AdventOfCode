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

// up, down, left, right
SVec2 const directions[4] = { SVec2{ 0, -1 }, SVec2{ 0, 1 }, SVec2{ -1, 0 }, SVec2{ 1, 0 } };
enum EDir { Up, Down, Left, Right };
EDir oppositeDir[4] = { Down, Up, Right, Left };

struct ExitDistance
{
   EDir dir = Up;
   uint64_t distance = 0;
};

struct ExitDistances
{
   std::vector< ExitDistance > distances[4] = {};
};

struct Room
{
   int32_t width = 0;
   int32_t height = 0;
   char recursive_map[21][21] = {};
   char mundane_map[21][21] = {};

   std::vector< ExitDistances > exitDistances;
};

using RoomMap = std::map< char, Room >;

void solve_mundane_room( Room& room )
{
   SVec2 const exits[] = 
   { 
      SVec2{room.width / 2, 0}, 
      SVec2{room.width / 2, room.height - 1}, 
      SVec2{0, room.height / 2}, 
      SVec2{room.width - 1,room.height / 2} 
   };

   std::vector< SVec2 > stack;

   ExitDistances exitDistances;

   for (int32_t i = 0; i < 4; ++i)
   {
      int32_t distanceGrid[21][21] = { 0 };

      stack.push_back( exits[i] );
      distanceGrid[exits[i].x][exits[i].y] = 1;

      while (!stack.empty())
      {
         SVec2 const currentPosition = stack.back();
         stack.pop_back();

         int32_t const offset = distanceGrid[currentPosition.x][currentPosition.y];

         for (int32_t j = 0; j < 4; ++j)
         {
            SVec2 const newPosition = currentPosition + directions[j];

            if (newPosition.x < 0 || newPosition.y < 0 || newPosition.x >= room.width || newPosition.y >= room.height)
            {
               // just stepped out of the room, record the distance
               if (offset != 1)
               {
                  for (int32_t k = 0; k < 4; ++k)
                  {
                     if (currentPosition == exits[k])
                     {
                        exitDistances.distances[i].push_back( ExitDistance{ EDir(k), uint64_t(offset) } );
                     }
                  }
               }
            }
            else
            {
               if (room.mundane_map[newPosition.x][newPosition.y] != '#' && distanceGrid[newPosition.x][newPosition.y] == 0)
               {
                  distanceGrid[newPosition.x][newPosition.y] = offset + 1;
                  stack.push_back( newPosition );
               }
            }
         }
      }
   }
   room.exitDistances.push_back( exitDistances );
}

struct SCell
{
   EDir entrance;
   SVec2 position;
};

void solve_recursive_room( RoomMap & roomMap, Room& room, int32_t const depth )
{
   SVec2 const exits[] = 
   { 
      SVec2{room.width / 2, 0}, 
      SVec2{room.width / 2, room.height - 1}, 
      SVec2{0, room.height / 2}, 
      SVec2{room.width - 1,room.height / 2} 
   };

   std::vector< SCell > stack;
   ExitDistances finalExitDistances;

   constexpr uint64_t kPlaceHolderValue = 1;

   for (int32_t i = 0; i < 4; ++i)
   {
      uint64_t distanceGrid[21][21] = { 0 };

      stack.push_back( SCell{ EDir( i ), exits[i] } );
      distanceGrid[exits[i].x][exits[i].y] = kPlaceHolderValue;

      while (!stack.empty())
      {
         SCell const currentPosition = stack.back();
         stack.pop_back();

         char const roomCharacter = room.recursive_map[currentPosition.position.x][currentPosition.position.y];
         
         Room const& subRoom = roomMap[roomCharacter];

         std::vector<ExitDistance > const & exitDistances = subRoom.exitDistances[depth - 1].distances[currentPosition.entrance];

         uint64_t const currentDistance = distanceGrid[currentPosition.position.x][currentPosition.position.y];

         for (ExitDistance const& exitDistance : exitDistances)
         {
            SVec2 const newPosition = currentPosition.position + directions[exitDistance.dir];

            if (newPosition.x < 0 || newPosition.y < 0 || newPosition.x >= room.width || newPosition.y >= room.height)
            {
               // just stepped out of the room, record the distance
               if (currentDistance != kPlaceHolderValue)
               {
                  for (int32_t k = 0; k < 4; ++k)
                  {
                     if (currentPosition.position == exits[k])
                     {
                        
                        finalExitDistances.distances[i].push_back( ExitDistance{ EDir( k ), currentDistance + exitDistance.distance - kPlaceHolderValue } );
                     }
                  }
               }
            }
            else
            {
               if (distanceGrid[newPosition.x][newPosition.y] == 0)
               {
                  distanceGrid[newPosition.x][newPosition.y] = currentDistance + exitDistance.distance;
                  stack.push_back( SCell{ oppositeDir[exitDistance.dir], newPosition } );
               }
            }
         }
      }
   }

   room.exitDistances.push_back( finalExitDistances );
}

int64_t solve_part1( std::vector<std::string> const& values )
{
   RoomMap rooms;

   enum class EMode { ParseDone, ParseRecursive, ParseMundane };
   EMode mode = EMode::ParseDone;
   int32_t roomWidth = 0;
   int32_t roomHeight = 0;

   char currentRoomName;
   Room currentRoom;

   // parse
   for (std::string const& value : values)
   {
      if ( mode == EMode::ParseDone && value[0] == 'R')
      {
         currentRoomName = value[6];
         mode = EMode::ParseRecursive;
         roomHeight = 0;
      }
      else if (mode == EMode::ParseRecursive)
      {
         if (roomHeight > 0 && value.empty())
         {
            roomHeight = 0;
            mode = EMode::ParseMundane;
         }
         else
         if (!value.empty())
         {
            roomWidth = 0;
            for (char c : value)
            {
               currentRoom.recursive_map[roomWidth++][roomHeight] = c;
            }
            roomHeight++;
         }
      }
      else if (mode == EMode::ParseMundane)
      {
         if (roomHeight > 0 && value.empty())
         {
            mode = EMode::ParseDone;
            currentRoom.height = roomHeight;
            currentRoom.width = roomWidth;
            rooms[currentRoomName] = currentRoom;
         }
         else if (!value.empty())
         {
            roomWidth = 0;
            for (char c : value)
            {
               currentRoom.mundane_map[roomWidth++][roomHeight] = c;
            }

            roomHeight++;
         }
      }
   }

   // solve for the first room
   for (auto& room : rooms)
   {
      solve_mundane_room( room.second );
   }
   
   // do the recursion
   for (int32_t i = 1; i <= 9; ++i)
   {
      for (auto& room : rooms)
      {
         solve_recursive_room( rooms, room.second, i );
      }
   }

   Room const& finalRoom = rooms['T'];
   return finalRoom.exitDistances.back().distances[Left].back().distance - 1;
}

void test()
{
   std::vector< std::string > testdata(
      {
         "Room \"T\":",
         "",
         "92tt9",
         "2929t",
         "TTt2T",
         "ttt29",
         "99t9t",
         "",
         "##.##",
         "##..#",
         "..#..",
         "#...#",
         "##.##",
         "",
         "",
         "Room \"t\":",
         "",
         "t9tt9",
         "9t2tt",
         "t9t9t",
         "tt22t",
         "9tt29",
         "",
         "##.##",
         "##..#",
         "..#..",
         "#..##",
         "##.##",
         "",
         "",
         "Room \"9\":",
         "",
         "92229",
         "ttt9t",
         "t2ttt",
         "t9t29",
         "9tt9t",
         "",
         "##.##",
         "###.#",
         "..#..",
         "#.###",
         "##.##",
         "",
         "",
         "Room \"2\":",
         "",
         "92299",
         "222t2",
         "222t2",
         "9t222",
         "29229",
         "",
         "##.##",
         "#..##",
         "..#..",
         "##..#",
         "##.##",
         "",
      }
      );
   std::cout << "test 1: " << solve_part1( testdata ) << std::endl;
}

int main( int argc, char* argv[] )
{
   test();

   if (argc != 2)
   {
      return -1;
   }

   std::vector<std::string> const contents = read_file( argv[1] );

   int64_t const result1 = solve_part1( contents );
   std::cout << "Part 1: " << result1 << std::endl;

   return 0;
}
