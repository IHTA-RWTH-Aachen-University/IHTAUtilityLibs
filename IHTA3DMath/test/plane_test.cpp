#include <IHTA/3DMath/plane.h>
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

using namespace IHTA::N3DMath;

namespace
{
	void CheckVector( const IhtaVector& actual, const IhtaVector& expected )
	{
		for( int i = 0; i < 3; ++i )
			REQUIRE_THAT( actual[i], Catch::Matchers::WithinAbs( expected[i], 2.0e-5f ) );
	}
} // namespace

TEST_CASE( "Plane stores its origin and normalized normal", "[IHTA3DMath][plane]" )
{
	IhtaPlane plane;
	const IhtaVector origin( 1, 2, 3 );
	plane.SetOrigin( origin );
	plane.SetNormVector( IhtaVector( 0, 0, 2 ) );

	CheckVector( plane.GetOrigin( ), origin );
	CheckVector( plane.GetNormVector( ), IhtaVector( 0, 0, 1 ) );
}

TEST_CASE( "Plane calculates signed distances and nearest points", "[IHTA3DMath][plane]" )
{
	IhtaPlane plane;
	plane.SetOrigin( IhtaVector( 1, 2, 3 ) );
	plane.SetNormVector( IhtaVector( 0, 0, 1 ) );

	REQUIRE_THAT( plane.CalcDistance( IhtaVector( 4, 5, 8 ) ), Catch::Matchers::WithinAbs( 5.0f, 2.0e-5f ) );
	CheckVector( plane.CalcNearestPointOnPlane( IhtaVector( 4, 5, 8 ) ), IhtaVector( 4, 5, 3 ) );
}

TEST_CASE( "Plane intersects rays and line segments", "[IHTA3DMath][plane]" )
{
	IhtaPlane plane;
	plane.SetOrigin( IhtaVector( 0, 0, 2 ) );
	plane.SetNormVector( IhtaVector( 0, 0, 1 ) );

	const IhtaRay ray( IhtaVector( 1, 2, 0 ), IhtaVector( 0, 0, 2 ) );
	float lambda = 0.0f;
	REQUIRE( plane.CalcIntersection( ray, lambda ) );
	REQUIRE_THAT( lambda, Catch::Matchers::WithinAbs( 1.0f, 2.0e-5f ) );

	IhtaVector intersection;
	REQUIRE( plane.CalcIntersectionPoint( ray, intersection ) );
	CheckVector( intersection, IhtaVector( 1, 2, 2 ) );

	const IhtaLineSegment segment( IhtaVector( 0, 0, 0 ), IhtaVector( 0, 0, 4 ) );
	REQUIRE( plane.CalcIntersection( segment, lambda ) );
	REQUIRE_THAT( lambda, Catch::Matchers::WithinAbs( 0.5f, 2.0e-5f ) );
}

TEST_CASE( "Plane rejects parallel rays and segments", "[IHTA3DMath][plane]" )
{
	IhtaPlane plane;
	plane.SetOrigin( IhtaVector( 0, 0, 1 ) );
	plane.SetNormVector( IhtaVector( 0, 0, 1 ) );
	float lambda = 0.0f;

	REQUIRE_FALSE( plane.CalcIntersection( IhtaRay( IhtaVector( 0, 0, 0 ), IhtaVector( 1, 0, 0 ) ), lambda ) );
	REQUIRE_FALSE( plane.CalcIntersection( IhtaLineSegment( IhtaVector( 0, 0, 0 ), IhtaVector( 1, 0, 0 ) ), lambda ) );
}