#include <IHTA/3DMath/line_segment.h>
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

using namespace IHTA::N3DMath;

TEST_CASE( "Line segment calculates length and parameterized points", "[IHTA3DMath][line_segment]" )
{
	const IhtaLineSegment segment( IhtaVector( 1, 2, 3 ), IhtaVector( 5, 5, 3 ) );

	REQUIRE_THAT( segment.GetLength( ), Catch::Matchers::WithinAbs( 5.0f, 2.0e-5f ) );
	REQUIRE( segment.GetPointByParameter( 0.0f ) == IhtaVector( 1, 2, 3 ) );
	REQUIRE( segment.GetPointByParameter( 1.0f ) == IhtaVector( 5, 5, 3 ) );
	REQUIRE( segment.GetPointByParameter( 0.5f ) == IhtaVector( 3, 3.5f, 3 ) );
}

TEST_CASE( "Line segment intersects triangles", "[IHTA3DMath][line_segment]" )
{
	const IhtaVector a( 0, 0, 0 ), b( 2, 0, 0 ), c( 0, 2, 0 );
	IhtaVector contact;

	REQUIRE( IhtaLineSegment( IhtaVector( 0.5f, 0.5f, 1 ), IhtaVector( 0.5f, 0.5f, -1 ) )
	             .IntersectionTriangle( a, b, c, contact ) );
	REQUIRE( contact == IhtaVector( 0.5f, 0.5f, 0 ) );
	REQUIRE_FALSE( IhtaLineSegment( IhtaVector( 2, 2, 1 ), IhtaVector( 2, 2, -1 ) )
	                  .IntersectionTriangle( a, b, c, contact ) );
	REQUIRE_FALSE( IhtaLineSegment( IhtaVector( 0, 0, 1 ), IhtaVector( 0, 0, 1 ) )
	                  .IntersectionTriangle( a, b, c, contact ) );
}