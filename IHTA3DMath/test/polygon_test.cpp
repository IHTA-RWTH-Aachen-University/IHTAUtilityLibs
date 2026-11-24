#include <IHTA/3DMath/polygon.h>
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

using namespace IHTA::N3DMath;

TEST_CASE( "Polygon stores points and calculates its up vector", "[IHTA3DMath][polygon]" )
{
	IhtaVector first( 0, 0, 0 ), second( 2, 0, 0 ), third( 0, 3, 0 );
	std::vector<IhtaVector*> input { &first, &second, &third };
	IhtaPolygon polygon;
	polygon.SetPolyPoints( input );

	std::vector<IhtaVector*> output;
	polygon.GetPolyPoints( output );
	REQUIRE( output.size( ) == 3 );
	REQUIRE( *output[0] == first );
	REQUIRE( *output[1] == second );
	REQUIRE( *output[2] == third );
	REQUIRE( output[0] != &first );
	REQUIRE_THAT( polygon.GetUpVector( )[0], Catch::Matchers::WithinAbs( 0.0f, 2.0e-5f ) );
	REQUIRE_THAT( polygon.GetUpVector( )[1], Catch::Matchers::WithinAbs( 0.0f, 2.0e-5f ) );
	REQUIRE_THAT( polygon.GetUpVector( )[2], Catch::Matchers::WithinAbs( 1.0f, 2.0e-5f ) );
}

TEST_CASE( "Polygon copies points and handles degenerate input", "[IHTA3DMath][polygon]" )
{
	IhtaVector point( 1, 2, 3 );
	std::vector<IhtaVector*> input { &point };
	IhtaPolygon polygon;
	polygon.SetPolyPoints( input );
	point[0] = 9;

	std::vector<IhtaVector*> output;
	polygon.GetPolyPoints( output );
	REQUIRE( output.size( ) == 1 );
	REQUIRE( *output[0] == IhtaVector( 1, 2, 3 ) );
	REQUIRE( polygon.GetUpVector( ) == IhtaVector( 0, 0, 1 ) );

	polygon.SetPolyPoints( std::vector<IhtaVector*> {} );
	polygon.GetPolyPoints( output );
	REQUIRE( output.empty( ) );
}