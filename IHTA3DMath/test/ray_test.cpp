#include <IHTA/3DMath/ray.h>
#include <catch2/catch_test_macros.hpp>

using namespace IHTA::N3DMath;

TEST_CASE( "Ray stores and returns origin and direction", "[IHTA3DMath][ray]" )
{
	const IhtaVector origin( 1, 2, 3, 7 );
	const IhtaVector direction( -4, 5, -6, 9 );
	const IhtaRay ray( origin, direction );

	REQUIRE( ray.GetOrigin( ) == origin );
	REQUIRE( ray.GetDir( ) == direction );
}