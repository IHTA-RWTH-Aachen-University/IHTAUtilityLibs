#include <IHTA/3DMath/vector.h>
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <type_traits>

using namespace IHTA::N3DMath;

namespace
{
	// GLM is the reference, not the subject under test
	void CheckScalar( float actual, float expected )
	{
		REQUIRE_THAT( actual, Catch::Matchers::WithinAbs( expected, 2.0e-5f ) );
	}
	void CheckVector( const IhtaVector& actual, const glm::vec3& expected, float w = 1.0f )
	{
		for( int i = 0; i < 3; ++i )
		{
			CAPTURE( i );
			CheckScalar( actual[i], expected[i] );
		}
		REQUIRE( actual[3] == w );
	}
} // namespace

TEST_CASE( "Vector construction and access", "[IHTA3DMath][vector][contract]" )
{
	const glm::vec3 expected( -2, 3, 7 );
	const float floats[]   = { -2, 3, 7 };
	const double doubles[] = { -2, 3, 7 };

	SECTION( "Constructors and type alias" )
	{
		STATIC_REQUIRE( std::is_same_v<IhtaVector, IhtaVector3D> );
		CheckVector( IhtaVector( ), glm::vec3( 0 ) );
		CheckVector( IhtaVector( -2, 3, 7, 9 ), expected, 9 );
		CheckVector( IhtaVector( expected, 9 ), expected, 9 );
		CheckVector( IhtaVector( glm::vec4( expected, 9 ) ), expected, 9 );
		CheckVector( IhtaVector( floats ), expected );
		CheckVector( IhtaVector( doubles ), expected );
	}

	SECTION( "Array and scalar setters and getters" )
	{
		IhtaVector value( 0, 0, 0, 9 );
		value.SetValues( floats );
		CheckVector( value, expected, 9 );
		value.SetValues( doubles );
		CheckVector( value, expected, 9 );
		float output[] = { 0, 0, 0, 99 };
		value.GetValues( output );
		for( int i = 0; i < 3; ++i )
			REQUIRE( output[i] == expected[i] );
		REQUIRE( output[3] == 99 ); // Array access writes xyz only.
		value.SetValues( 4.0, 5.0, 6.0, 8.0 );
		CheckVector( value, glm::vec3( 4, 5, 6 ), 8 );
		value.SetValues( -2.0f, 3.0f, 7.0f );
		CheckVector( value, expected ); // Scalar setter defaults w to one.
	}

	SECTION( "Mutable indexing and GLM access" )
	{
		IhtaVector value( expected );
		value[1] = 11;
		REQUIRE( value.GetGLMVector( ).y == 11 );
		value.GetGLMVector( ).z = 13;
		REQUIRE( value[2] == 13 );
		const IhtaVector& constant = value;
		REQUIRE( constant.GetGLMVector( ) == glm::vec3( -2, 11, 13 ) );
		REQUIRE( static_cast<glm::vec3>( constant ) == constant.GetGLMVector( ) );
	}

	SECTION( "Out-of-range indices" )
	{
		IhtaVector value;
		const IhtaVector& constant = value;
		REQUIRE_THROWS_AS( value[4], std::out_of_range );
		REQUIRE_THROWS_AS( constant[4], std::out_of_range );
	}
}

TEST_CASE( "Vector arithmetic matches the corresponding GLM operators", "[IHTA3DMath][vector][glm]" )
{
	const glm::vec3 a( -2, 3, 7 ), b( 5, -4, 2 );
	const IhtaVector lhs( a, 9 ), rhs( b, 11 );

	SECTION( "Value-returning operators" )
	{
		CheckVector( lhs + rhs, a + b, 9 );
		CheckVector( lhs - rhs, a - b, 9 );
		CheckVector( -lhs, -a, 9 );
		CheckVector( lhs * 2.5f, a * 2.5f, 9 );
		CheckVector( 2.5f * lhs, 2.5f * a, 9 );
		CheckVector( lhs / 2.5f, a / 2.5f, 9 );
		CheckScalar( lhs * rhs, glm::dot( a, b ) );
	}

	SECTION( "Compound assignment operators" )
	{
		auto value = lhs;
		REQUIRE( &( value += rhs ) == &value );
		CheckVector( value, a + b, 9 );
		value = lhs;
		REQUIRE( &( value -= rhs ) == &value );
		CheckVector( value, a - b, 9 );
		value = lhs;
		REQUIRE( &( value *= 2.5f ) == &value );
		CheckVector( value, a * 2.5f, 9 );
		value = lhs;
		REQUIRE( &( value /= 2.5f ) == &value );
		CheckVector( value, a / 2.5f, 9 );
	}
}

TEST_CASE( "Vector methods select the intended GLM operation and arguments", "[IHTA3DMath][vector][glm]" )
{
	const glm::vec3 a( -2, 3, 7 ), b( 5, -4, 2 );
	const IhtaVector lhs( a, -9 ), rhs( b, 11 );

	SECTION( "Lengths, products and interpolation" )
	{
		CheckScalar( lhs.GetLength( ), glm::length( a ) );
		CheckScalar( lhs.GetLengthSquared( ), glm::dot( a, a ) );
		CheckScalar( lhs.Dot( rhs ), glm::dot( a, b ) );
		CheckVector( lhs.Cross( rhs ), glm::cross( a, b ) );
		CheckVector( lhs.ComponentWiseProduct( rhs ), a * b );
		CheckVector( lhs.Interpolate( rhs, 0.23f ), glm::mix( a, b, 0.23f ) );
		CheckVector( lhs.GetAbsolute( ), glm::abs( a ), 9 );
	}

	SECTION( "Normalization preserves homogeneous component" )
	{
		CheckVector( lhs.GetNormalized( ), glm::normalize( a ), -9 );
		CheckVector( lhs.Normalized( ), glm::normalize( a ), -9 );
		CheckVector( lhs, a, -9 ); // Copy-returning methods leave the input alone.
		auto normalized = lhs;
		normalized.Normalize( );
		CheckVector( normalized, glm::normalize( a ), -9 );
	}

	SECTION( "Component-wise clamping" )
	{
		const glm::vec3 low( -1, -2, 1 ), high( 4, 6, 5 );
		CheckVector( lhs.GetComponentWiseClamp( IhtaVector( low ), IhtaVector( high ) ), glm::clamp( a, low, high ), -9 );
		auto clamped = lhs;
		clamped.ComponentWiseClamp( IhtaVector( low ), IhtaVector( high ) );
		CheckVector( clamped, glm::clamp( a, low, high ), -9 );
	}
}

TEST_CASE( "Vector zero and homogeneous policies are owned by the wrapper", "[IHTA3DMath][vector][contract]" )
{
	SECTION( "Zero-vector detection and normalization" )
	{
		IhtaVector zero( 0, 0, 0, 7 );
		REQUIRE( zero.GetIsZeroVector( ) );
		REQUIRE_FALSE( IhtaVector( 0, 1, 0 ).GetIsZeroVector( ) );
		CheckVector( zero.GetNormalized( ), glm::vec3( 0 ) );
		zero.Normalize( ); // Do not call GLM normalize on a zero vector.
		CheckVector( zero, glm::vec3( 0 ), 7 );
	}

	SECTION( "Positive homogeneous coordinate" )
	{
		IhtaVector value( 2, 4, 6, 2 );
		CheckVector( value.GetHomogenized( ), glm::vec3( 2, 4, 6 ) / 2.0f );
		REQUIRE( value[3] == 2 );
		value.Homogenize( );
		CheckVector( value, glm::vec3( 1, 2, 3 ) );
	}

	SECTION( "Zero and negative homogeneous coordinates" )
	{
		for( float w: { 0.0f, -2.0f } )
		{
			IhtaVector direction( 2, 4, 6, w );
			CheckVector( direction.GetHomogenized( ), glm::vec3( 2, 4, 6 ), w );
			direction.Homogenize( );
			CheckVector( direction, glm::vec3( 2, 4, 6 ), 0 );
		}
	}

	SECTION( "Reset to zero" )
	{
		IhtaVector value( 1, 2, 3, 4 );
		value.SetToZeroVector( );
		CheckVector( value, glm::vec3( 0 ) );
	}
}

TEST_CASE( "Vector equality, comparison and validity", "[IHTA3DMath][vector][contract]" )
{
	const IhtaVector vector( 1, 2, 3, 4 );

	SECTION( "Equality and component differences" )
	{
		REQUIRE( vector == vector );
		for( int i = 0; i < 4; ++i )
		{
			CAPTURE( i );
			auto changedVector = vector;
			changedVector[i]   = std::nextafter( vector[i], 10.0f );
			REQUIRE_FALSE( changedVector == vector );
			REQUIRE( changedVector != vector );
		}
	}

	SECTION( "Finite values, infinity and NaN" )
	{
		REQUIRE( vector.CheckForValidity( ) );
		for( int i = 0; i < 4; ++i )
		{
			CAPTURE( i );
			for( float invalid: { std::numeric_limits<float>::infinity( ), std::numeric_limits<float>::quiet_NaN( ) } )
			{
				auto changedVector = vector;
				changedVector[i]   = invalid;
				REQUIRE_FALSE( changedVector.CheckForValidity( ) );
			}
		}
	}
}
