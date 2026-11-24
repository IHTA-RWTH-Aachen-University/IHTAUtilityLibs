#include <IHTA/3DMath/quaternion.h>
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <cmath>
#include <glm/gtc/quaternion.hpp>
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
	void CheckQuaternion( const IhtaQuaternion& actual, const glm::quat& expected )
	{
		// GLM's constructor is wxyz; the wrapper's public indexing is xyzw. (because we migrated from VistaQuaternion, which is xyzw. This was kept for compatibility
		// with existing code.)
		CheckScalar( actual[0], expected.x );
		CheckScalar( actual[1], expected.y );
		CheckScalar( actual[2], expected.z );
		CheckScalar( actual[3], expected.w );
	}
} // namespace

TEST_CASE( "Quaternion construction and access translate xyzw to GLM wxyz", "[IHTA3DMath][quaternion][contract]" )
{
	const glm::quat expected( 4, 1, -2, 3 );
	const float floats[]   = { 1, -2, 3, 4 };
	const double doubles[] = { 1, -2, 3, 4 };

	SECTION( "Constructors preserve xyzw ordering" )
	{
		CheckQuaternion( IhtaQuaternion( ), glm::quat( 1, 0, 0, 0 ) );
		CheckQuaternion( IhtaQuaternion( 1, -2, 3, 4 ), expected );
		CheckQuaternion( IhtaQuaternion( expected ), expected );
		CheckQuaternion( IhtaQuaternion( floats ), expected );
		CheckQuaternion( IhtaQuaternion( doubles ), expected );
	}

	SECTION( "Array and scalar setters and getters" )
	{
		IhtaQuaternion value;
		value.SetValues( floats );
		CheckQuaternion( value, expected );
		value.SetValues( doubles );
		CheckQuaternion( value, expected );
		value.SetValues( 5, 6, 7, 8 );
		double output[4];
		value.GetValues( output );
		for( int i = 0; i < 4; ++i )
			REQUIRE( output[i] == i + 5 );
	}

	SECTION( "Mutable indexing and GLM access" )
	{
		IhtaQuaternion value( 5, 6, 7, 8 );
		value[0] = -3;
		REQUIRE( value.GetGLMQuat( ).x == -3 );
		value.GetGLMQuat( ).w = 11;
		REQUIRE( value[3] == 11 );
		const IhtaQuaternion& constant = value;
		REQUIRE( constant.GetGLMQuat( ) == glm::quat( 11, -3, 6, 7 ) );
		REQUIRE( static_cast<glm::quat>( constant ) == constant.GetGLMQuat( ) );
	}

	SECTION( "Out-of-range indices" )
	{
		IhtaQuaternion value;
		const IhtaQuaternion& constant = value;
		REQUIRE_THROWS_AS( value[4], std::out_of_range );
		REQUIRE_THROWS_AS( constant[4], std::out_of_range );
	}

	SECTION( "Reset to identity" )
	{
		IhtaQuaternion value( 5, 6, 7, 8 );
		value.SetToNeutralQuaternion( );
		CheckQuaternion( value, glm::quat( 1, 0, 0, 0 ) );
	}
}

TEST_CASE( "Quaternion construction delegates angle direction and matrix conversions to GLM", "[IHTA3DMath][quaternion][glm]" )
{
	const glm::vec3 axis( 1, -2, 3 );
	const IhtaAxisAndAngle axisAngle( IhtaVector( axis ), 0.73f );
	const glm::quat expected = glm::angleAxis( 0.73f, glm::normalize( axis ) );
	const IhtaQuaternion rotation( axisAngle );

	SECTION( "Axis-angle construction" )
	{
		CheckVector( axisAngle.m_v3Axis, glm::normalize( axis ) );
		REQUIRE( axisAngle.m_fAngle == 0.73f );
		CheckQuaternion( rotation, expected );
	}

	SECTION( "Matrix and Euler-angle construction" )
	{
		CheckQuaternion( IhtaQuaternion( glm::mat3_cast( expected ) ), glm::quat_cast( glm::mat3_cast( expected ) ) );
		CheckQuaternion( IhtaQuaternion( glm::mat4_cast( expected ) ), glm::quat_cast( glm::mat4_cast( expected ) ) );
		const glm::vec3 angles( 0.3f, -0.4f, 0.7f );
		CheckQuaternion( IhtaQuaternion( IhtaEulerAngles( angles.x, angles.y, angles.z ) ), glm::quat( angles ) );
	}

	SECTION( "Recover axis-angle and Euler angles" )
	{
		const auto recovered = rotation.GetAxisAndAngle( );
		CheckVector( recovered.m_v3Axis, glm::axis( expected ) );
		CheckScalar( recovered.m_fAngle, glm::angle( expected ) );
		const glm::vec3 euler = glm::eulerAngles( expected );
		const auto actual     = rotation.GetAngles( );
		CheckScalar( actual.a, euler.x );
		CheckScalar( actual.b, euler.y );
		CheckScalar( actual.c, euler.z );
		float roll, pitch, yaw;
		rotation.GetAngles( roll, pitch, yaw );
		CheckScalar( roll, euler.x );
		CheckScalar( pitch, euler.y );
		CheckScalar( yaw, euler.z );
	}

	SECTION( "Rotation between directions, including zero directions" )
	{
		const glm::vec3 from( 2, -1, 3 );
		for( const glm::vec3 to: { glm::vec3( -4, 2, 7 ), -from, from * 3.0f } )
			CheckQuaternion( IhtaQuaternion( IhtaVector( from ), IhtaVector( to ) ), glm::quat( glm::normalize( from ), glm::normalize( to ) ) );
		CheckQuaternion( IhtaQuaternion( IhtaVector( ), IhtaVector( from ) ), glm::quat( 1, 0, 0, 0 ) );
		CheckQuaternion( IhtaQuaternion( IhtaVector( from ), IhtaVector( ) ), glm::quat( 1, 0, 0, 0 ) );
	}

	SECTION( "Identity axis-angle convention" )
	{
		const auto neutralAxis = IhtaQuaternion( ).GetAxisAndAngle( );
		CheckVector( neutralAxis.m_v3Axis, glm::vec3( 0, 0, 1 ) );
		REQUIRE( neutralAxis.m_fAngle == 0 );
	}
}

TEST_CASE( "Quaternion arithmetic preserves GLM operand order", "[IHTA3DMath][quaternion][glm]" )
{
	const glm::quat a( 4, 1, -2, 3 ), b( -1, 5, 2, -3 );
	const IhtaQuaternion lhs( a ), rhs( b );

	SECTION( "Value-returning operators" )
	{
		CheckQuaternion( lhs + rhs, a + b );
		CheckQuaternion( lhs - rhs, a - b );
		CheckQuaternion( lhs * rhs, a * b );
		CheckQuaternion( rhs * lhs, b * a );
		CheckQuaternion( lhs * 2.5f, a * 2.5f );
		CheckQuaternion( 2.5f * lhs, 2.5f * a );
		CheckQuaternion( lhs / 2.5f, a / 2.5f );
	}

	SECTION( "Compound assignment operators" )
	{
		auto value = lhs;
		REQUIRE( &( value += rhs ) == &value );
		CheckQuaternion( value, a + b );
		value = lhs;
		REQUIRE( &( value -= rhs ) == &value );
		CheckQuaternion( value, a - b );
		value = lhs;
		REQUIRE( &( value *= rhs ) == &value );
		CheckQuaternion( value, a * b );
		value = lhs;
		REQUIRE( &( value *= 2.5f ) == &value );
		CheckQuaternion( value, a * 2.5f );
		value = lhs;
		REQUIRE( &( value /= 2.5f ) == &value );
		CheckQuaternion( value, a / 2.5f );
	}
}

TEST_CASE( "Quaternion methods distinguish normalization inverse and conjugate", "[IHTA3DMath][quaternion][glm]" )
{
	// Nonunit input distinguishes inverse from conjugate and exposes missing normalization.
	const glm::quat a( 4, 1, -2, 3 ), b( -1, 5, 2, -3 );
	const IhtaQuaternion original( a );

	SECTION( "Lengths and dot product" )
	{
		CheckScalar( original.GetLength( ), glm::length( a ) );
		CheckScalar( original.GetLengthSquared( ), glm::dot( a, a ) );
		CheckScalar( original.Dot( IhtaQuaternion( b ) ), glm::dot( a, b ) );
	}

	SECTION( "Copy-returning normalization, inverse and conjugate" )
	{
		CheckQuaternion( original.GetNormalized( ), glm::normalize( a ) );
		CheckQuaternion( original.Normalized( ), glm::normalize( a ) );
		CheckQuaternion( original.GetInverted( ), glm::inverse( a ) );
		CheckQuaternion( original.GetComplexConjugated( ), glm::conjugate( a ) );
		CheckQuaternion( -original, glm::inverse( a ) ); // Vista's unary-minus convention.
		CheckQuaternion( original, a );
	}

	SECTION( "In-place normalization, inverse and conjugate" )
	{
		auto value = original;
		value.Normalize( );
		CheckQuaternion( value, glm::normalize( a ) );
		value = original;
		value.Invert( );
		CheckQuaternion( value, glm::inverse( a ) );
		value = original;
		value.ComplexConjugate( );
		CheckQuaternion( value, glm::conjugate( a ) );
	}
}

TEST_CASE( "Quaternion rotation and vector multiplication use different GLM operations", "[IHTA3DMath][quaternion][glm]" )
{
	const glm::quat unit = glm::normalize( glm::quat( 4, 1, -2, 3 ) );
	const glm::vec3 vector( 5, -6, 7 );
	const IhtaVector input( vector, 99 );
	const glm::quat nonunit = 2.0f * unit;
	const IhtaQuaternion rotation( nonunit );
	const glm::quat pure( 0.0f, vector );

	SECTION( "Unit quaternion rotates a spatial vector" )
	{
		CheckVector( IhtaQuaternion( unit ).Rotate( input ), unit * vector );
	}

	SECTION( "Multiplication returns a Hamilton product" )
	{
		STATIC_REQUIRE( std::is_same_v<decltype( rotation * input ), IhtaQuaternion> );
		STATIC_REQUIRE( std::is_same_v<decltype( input * rotation ), IhtaQuaternion> );
		CheckQuaternion( rotation * input, nonunit * pure );
		CheckQuaternion( input * rotation, pure * nonunit );
	}

	SECTION( "Nonunit rotation uses the conjugate" )
	{
		// Vista Rotate uses q*v*conjugate(q), even for nonunit q; the vector's w is ignored.
		const glm::quat rotated = nonunit * pure * glm::conjugate( nonunit );
		CheckVector( rotation.Rotate( input ), glm::vec3( rotated.x, rotated.y, rotated.z ) );
	}
}

TEST_CASE( "Quaternion interpolation and camera helpers adapt GLM", "[IHTA3DMath][quaternion][glm]" )
{
	const glm::quat start = glm::normalize( glm::quat( 4, 1, -2, 3 ) );
	const glm::quat end   = glm::normalize( glm::quat( -1, 5, 2, -3 ) );
	const IhtaQuaternion rotation( start );

	SECTION( "Spherical interpolation at endpoints and between" )
	{
		for( float fraction: { 0.0f, 0.23f, 1.0f } )
			CheckQuaternion( rotation.Slerp( IhtaQuaternion( end ), fraction ), glm::slerp( start, end, fraction ) );
	}

	SECTION( "View and up directions" )
	{
		CheckVector( rotation.GetViewDir( ), start * glm::vec3( 0, 0, -1 ) );
		CheckVector( rotation.GetUpDir( ), start * glm::vec3( 0, 1, 0 ) );
	}

	SECTION( "Camera orientation from view and up" )
	{
		const glm::vec3 view = start * glm::vec3( 0, 0, -1 ), up = start * glm::vec3( 0, 1, 0 );
		IhtaQuaternion camera;
		camera.SetFromViewAndUpDir( IhtaVector( view ), IhtaVector( up ) );
		// quatLookAtRH expresses the intended camera convention independently of
		// the wrapper's manual basis assembly followed by quat_cast.
		CheckQuaternion( camera, glm::quatLookAtRH( view, up ) );
	}
}

TEST_CASE( "Quaternion equality, comparison and validity", "[IHTA3DMath][quaternion][contract]" )
{
	const IhtaQuaternion quaternion( 1, 2, 3, 4 );

	SECTION( "Equality and component differences" )
	{
		REQUIRE( quaternion == quaternion );
		REQUIRE( quaternion.Compare( quaternion ) == 1 );
		REQUIRE( quaternion.Compare( IhtaQuaternion( -1, -2, -3, -4 ) ) == -1 );
		REQUIRE( quaternion.Compare( IhtaQuaternion( ) ) == 0 );
		REQUIRE( quaternion != IhtaQuaternion( -1, -2, -3, -4 ) );
		for( int i = 0; i < 4; ++i )
		{
			CAPTURE( i );
			auto changedQuaternion = quaternion;
			changedQuaternion[i]   = std::nextafter( quaternion[i], 10.0f );
			REQUIRE_FALSE( changedQuaternion == quaternion );
			REQUIRE( changedQuaternion != quaternion );
		}
	}

	SECTION( "Finite values, infinity and NaN" )
	{
		REQUIRE( quaternion.CheckForValidity( ) );
		for( int i = 0; i < 4; ++i )
		{
			CAPTURE( i );
			for( float invalid: { std::numeric_limits<float>::infinity( ), std::numeric_limits<float>::quiet_NaN( ) } )
			{
				auto changedQuaternion = quaternion;
				changedQuaternion[i]   = invalid;
				REQUIRE_FALSE( changedQuaternion.CheckForValidity( ) );
			}
		}
	}
}


TEST_CASE( "Quaternion from two directions rotates the source onto the target", "[IHTA3DMath][quaternion][directions]" )
{
	// Check the resulting rotation, rather than repeating the constructor's GLM call.
	const auto checkRotation = []( const IhtaVector& from, const IhtaVector& to )
	{
		const IhtaQuaternion rotation( from, to );
		REQUIRE( rotation.CheckForValidity( ) );
		CheckScalar( rotation.GetLength( ), 1.0f );
		CheckVector( rotation.Rotate( from.GetNormalized( ) ), to.GetNormalized( ).GetGLMVector( ) );
		CheckScalar( rotation.Rotate( from ).GetLength( ), from.GetLength( ) );
	};

	SECTION( "Positive X rotates onto positive Y with a positive 90-degree turn" )
	{
		const IhtaVector from( 1, 0, 0 ), to( 0, 1, 0 );
		checkRotation( from, to );
		const float halfSqrtTwo = std::sqrt( 0.5f );
		CheckQuaternion( IhtaQuaternion( from, to ), glm::quat( halfSqrtTwo, 0, 0, halfSqrtTwo ) );
	}
	SECTION( "Unequal lengths and homogeneous components do not affect direction" )
	{
		checkRotation( IhtaVector( 2, -1, 3, 9 ), IhtaVector( -4, 2, 7, -5 ) );
	}
	SECTION( "Aligned directions produce identity" )
	{
		const IhtaVector from( 2, -1, 3 );
		checkRotation( from, 3.0f * from );
		CheckQuaternion( IhtaQuaternion( from, 3.0f * from ), glm::quat( 1, 0, 0, 0 ) );
	}
	SECTION( "Opposite directions produce a valid half turn" )
	{
		for( const IhtaVector from: { IhtaVector( 1, 0, 0 ), IhtaVector( 0, 1, 0 ), IhtaVector( 0, 0, 1 ), IhtaVector( 2, -1, 3 ) } )
			checkRotation( from, -from );
	}
	SECTION( "A zero source or target produces identity" )
	{
		const IhtaVector direction( 2, -1, 3 ), zero;
		CheckQuaternion( IhtaQuaternion( zero, direction ), glm::quat( 1, 0, 0, 0 ) );
		CheckQuaternion( IhtaQuaternion( direction, zero ), glm::quat( 1, 0, 0, 0 ) );
		CheckQuaternion( IhtaQuaternion( zero, zero ), glm::quat( 1, 0, 0, 0 ) );
	}
}
