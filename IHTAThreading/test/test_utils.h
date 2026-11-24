#ifndef INCLUDE_WATCHER_IHTA_UNIT_TEST_UTILS
#define INCLUDE_WATCHER_IHTA_UNIT_TEST_UTILS

#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_translate_exception.hpp>
#include <catch2/generators/catch_generators_all.hpp>
#include <catch2/matchers/catch_matchers_all.hpp>
#include <fakeit.hpp>
#include <limits>

static constexpr int MAX_REPS = 5;

#define GENERATE_RANDOM( type, reps ) GENERATE_COPY( take( reps, random( std::numeric_limits<type>::min( ), std::numeric_limits<type>::max( ) ) ) )

#define GENERATE_RANDOM_STRING( length ) \
	GENERATE( map( []( const std::vector<int>& i ) { return std::string( i.begin( ), i.end( ) ); }, chunk( length, take( length, random( 32, 122 ) ) ) ) )

#define GENERATE_RANDOM_VECTOR( type, length ) GENERATE( chunk( length, take( length, random( std::numeric_limits<type>::min( ), std::numeric_limits<type>::max( ) ) ) ) )

#endif